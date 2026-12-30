#pragma once
#include <memory>
#include <utility>
#include <vector>
#include "../geom/bvh.h"
#include "../geom/shapes.h"

// owns everything, the rest of the code only holds raw pointers into it
class Scene {
public:
    Color skyTop, skyBottom;
    bool stars = false;

    template <class T, class... A>
    const T* texture(A&&... args) {
        auto t = std::make_unique<T>(std::forward<A>(args)...);
        const T* raw = t.get();
        textures_.push_back(std::move(t));
        return raw;
    }

    const Material* matte(const Texture* t) { return material({Material::Kind::Matte, t}); }
    const Material* matte(Color c) { return matte(texture<Solid>(c)); }
    const Material* metal(Color c, double rough) { return material({Material::Kind::Metal, texture<Solid>(c), rough}); }
    const Material* gloss(Color c, double rough) { return material({Material::Kind::Gloss, texture<Solid>(c), rough}); }
    const Material* glass(double ior, Color tint = Color(1)) { return material({Material::Kind::Glass, texture<Solid>(tint), 0, ior}); }
    const Material* emit(const Texture* t) { return material({Material::Kind::Emit, t}); }
    const Material* emit(Color c) { return emit(texture<Solid>(c)); }
    const Material* fog(Color c) { return material({Material::Kind::Fog, texture<Solid>(c)}); }

    // made but not placed, ex: a shell for fog
    template <class T, class... A>
    const T* make(A&&... args) {
        auto p = std::make_unique<T>(std::forward<A>(args)...);
        const T* raw = p.get();
        prims_.push_back(std::move(p));
        return raw;
    }

    template <class T, class... A>
    const T* add(A&&... args) {
        const T* p = make<T>(std::forward<A>(args)...);
        visible_.push_back(p);
        return p;
    }

    // these also get sampled directly
    void light(Vec3 c, double r, const Material* m) { lights_.push_back(add<Sphere>(c, r, m)); }
    void panel(Vec3 corner, Vec3 a, Vec3 b, const Material* m) { lights_.push_back(add<Quad>(corner, a, b, m)); }

    void commit() { bvh_.build(visible_); }
    bool intersect(const Ray& r, double tMin, double tMax, Hit& h, Rng& rng) const { return bvh_.intersect(r, tMin, tMax, h, rng); }
    const std::vector<const Emitter*>& lights() const { return lights_; }
    Color sky(const Vec3& dir) const;

private:
    const Material* material(Material m) {
        materials_.push_back(std::make_unique<Material>(m));
        return materials_.back().get();
    }

    std::vector<std::unique_ptr<Texture>> textures_;
    std::vector<std::unique_ptr<Material>> materials_;
    std::vector<std::unique_ptr<Primitive>> prims_;
    std::vector<const Primitive*> visible_;
    std::vector<const Emitter*> lights_;
    Bvh bvh_;
};

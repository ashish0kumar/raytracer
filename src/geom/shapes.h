#pragma once
#include "primitive.h"

class Sphere : public Emitter {
public:
    Sphere(Vec3 c, double r, const Material* m, Vec3 drift = {}) : c_(c), drift_(drift), r_(r), mat_(m) {}
    bool intersect(const Ray& r, double tMin, double tMax, Hit& h, Rng& rng) const override;
    Aabb bounds() const override;
    double sample(const Vec3& from, Rng& rng, Vec3& dir) const override;
    double pdf(const Vec3& from, const Hit& h) const override;

private:
    Vec3 c_, drift_;   // drift = how far it moves over the shutter
    double r_;
    const Material* mat_;
};

class Quad : public Emitter {
public:
    Quad(Vec3 corner, Vec3 a, Vec3 b, const Material* m);
    bool intersect(const Ray& r, double tMin, double tMax, Hit& h, Rng& rng) const override;
    Aabb bounds() const override;
    double sample(const Vec3& from, Rng& rng, Vec3& dir) const override;
    double pdf(const Vec3& from, const Hit& h) const override;

private:
    Vec3 q_, a_, b_, n_, w_;
    double d_;
    const Material* mat_;
};

// one slab test instead of six quads. yaw spins it about its own centre
class Box : public Primitive {
public:
    Box(Vec3 centre, Vec3 size, const Material* m, double yawDeg = 0);
    bool intersect(const Ray& r, double tMin, double tMax, Hit& h, Rng& rng) const override;
    Aabb bounds() const override;

private:
    Vec3 toLocal(const Vec3& v) const { return {cos_ * v.x - sin_ * v.z, v.y, sin_ * v.x + cos_ * v.z}; }
    Vec3 toWorld(const Vec3& v) const { return {cos_ * v.x + sin_ * v.z, v.y, -sin_ * v.x + cos_ * v.z}; }

    Vec3 c_, half_;
    double sin_, cos_;
    const Material* mat_;
};

// upright, sits on its base
class Cone : public Primitive {
public:
    Cone(Vec3 base, double radius, double height, const Material* m) : base_(base), r_(radius), h_(height), mat_(m) {}
    bool intersect(const Ray& r, double tMin, double tMax, Hit& h, Rng& rng) const override;
    Aabb bounds() const override {
        return {base_ - Vec3(r_, kEps, r_), base_ + Vec3(r_, h_, r_)};
    }

private:
    Vec3 base_;
    double r_, h_;
    const Material* mat_;
};

// constant density fog inside any closed convex shape
class Fog : public Primitive {
public:
    Fog(const Primitive* shell, double density, const Material* m) : shell_(shell), density_(density), mat_(m) {}
    bool intersect(const Ray& r, double tMin, double tMax, Hit& h, Rng& rng) const override;
    Aabb bounds() const override { return shell_->bounds(); }

private:
    const Primitive* shell_;
    double density_;
    const Material* mat_;
};

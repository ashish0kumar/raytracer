#pragma once
#include "../core/math.h"
#include "../core/rng.h"
#include "../shade/material.h"

struct Primitive;

struct Hit {
    double t = 0, u = 0, v = 0;
    Vec3 p, n;
    bool front = true;
    const Material* mat = nullptr;
    const Primitive* shape = nullptr;

    void orient(const Ray& r, const Vec3& outward) {
        front = dot(r.d, outward) < 0;
        n = front ? outward : -outward;
    }
};

// rng is only there for participating media
struct Primitive {
    virtual ~Primitive() = default;
    virtual bool intersect(const Ray& r, double tMin, double tMax, Hit& h, Rng& rng) const = 0;
    virtual Aabb bounds() const = 0;
};

// a shape that can also be aimed at
struct Emitter : Primitive {
    virtual double sample(const Vec3& from, Rng& rng, Vec3& dir) const = 0;
    virtual double pdf(const Vec3& from, const Hit& h) const = 0;
};

#pragma once
#include "../core/math.h"
#include "../core/rng.h"
#include "../shade/material.h"

struct Hit {
    double t = 0, u = 0, v = 0;
    Vec3 p, n;
    bool front = true;
    const Material* mat = nullptr;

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

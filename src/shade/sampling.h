#pragma once
#include "material.h"
#include "../core/rng.h"

// density of a rough surface or fog scattering towards dir
inline double scatteringPdf(Material::Kind kind, const Vec3& n, const Vec3& dir) {
    if (kind == Material::Kind::Fog) return 1 / (4 * kPi);
    return std::max(0.0, dot(n, normalize(dir))) / kPi;
}

struct Scatter {
    Vec3 dir;
    double pdf;
};

inline Scatter sampleScatter(Material::Kind kind, const Vec3& n, Rng& rng) {
    Vec3 dir = rng.unitVector();
    if (kind == Material::Kind::Matte) {
        dir += n;   // gives a cosine weighted direction
        if (dot(dir, dir) < 1e-12) dir = n;
    }
    return {dir, scatteringPdf(kind, n, dir)};
}

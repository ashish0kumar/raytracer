#pragma once
#include "material.h"
#include "../core/rng.h"

struct Lobe {
    Color value;   // how much comes back along view, cosine included
    double pdf;    // chance sampleLobe() picks dir
};

inline double ggxAlpha(double roughness) { return std::max(roughness * roughness, 0.002); }

// shadowing from one side
inline double smith(double cosine, double a2) {
    return 2 * cosine / (cosine + std::sqrt(a2 + (1 - a2) * cosine * cosine));
}

inline Lobe evalLobe(const Material& m, const Color& albedo, const Vec3& n, const Vec3& view, const Vec3& dir) {
    Vec3 l = normalize(dir);
    if (m.kind == Material::Kind::Fog) {
        double p = 1 / (4 * kPi);
        return {albedo * p, p};
    }

    double cosL = dot(n, l);
    if (cosL <= 0) return {{}, 0};
    if (m.kind == Material::Kind::Matte) return {albedo * (cosL / kPi), cosL / kPi};

    double cosV = dot(n, view);
    if (cosV <= 0) return {{}, 0};

    Vec3 half = normalize(view + l);
    double cosH = dot(n, half);
    double vh = dot(view, half);
    if (vh <= 0) return {{}, 0};

    double a = ggxAlpha(m.roughness), a2 = a * a;
    double k = cosH * cosH * (a2 - 1) + 1;
    double D = a2 / (kPi * k * k);
    double G = smith(cosV, a2) * smith(cosL, a2);

    // schlick, tinted like a metal
    double edge = std::pow(1 - vh, 5);
    Color F = albedo + (Color(1) - albedo) * edge;

    return {F * (D * G / (4 * cosV)), D * cosH / (4 * vh)};
}

inline Vec3 sampleLobe(const Material& m, const Vec3& n, const Vec3& view, Rng& rng) {
    if (m.kind == Material::Kind::Fog) return rng.unitVector();

    if (m.kind == Material::Kind::Matte) {
        Vec3 dir = n + rng.unitVector();
        return dot(dir, dir) < 1e-12 ? n : dir;
    }

    // pick a microfacet normal, then mirror the view off it
    double a = ggxAlpha(m.roughness);
    double u = rng.uniform();
    double cosT = std::sqrt((1 - u) / (1 + (a * a - 1) * u));
    double sinT = std::sqrt(std::max(0.0, 1 - cosT * cosT));
    double phi = rng.uniform(0, 2 * kPi);

    Vec3 t, b;
    basis(n, t, b);
    Vec3 half = t * (std::cos(phi) * sinT) + b * (std::sin(phi) * sinT) + n * cosT;
    return reflect(-view, half);
}

#include "integrator.h"
#include "../shade/sampling.h"

namespace {

// power heuristic: trust whichever strategy was more likely to find this direction
double misWeight(double used, double other) {
    return used * used / (used * used + other * other);
}

// aim at one random light and see if we can reach it
Color directLight(const Scene& scene, const Hit& h, const Color& albedo, const Vec3& view, double time, Rng& rng) {
    const auto& lights = scene.lights();
    if (lights.empty()) return {};

    const Emitter* L = lights[rng.next() % lights.size()];
    Vec3 dir;
    double lightPdf = L->sample(h.p, rng, dir);
    if (lightPdf <= 0) return {};

    Lobe lobe = evalLobe(*h.mat, albedo, h.n, view, dir);
    if (lobe.pdf <= 0) return {};

    // shadow rays go straight through glass, loses caustics, saves lot of noise
    Ray shadow{h.p, dir, time};
    Color filter(1);
    bool glassed = false;
    Hit s;
    for (int pane = 0;; ++pane) {
        if (pane > 8 || !scene.intersect(shadow, kEps, kInf, s, rng)) return {};
        if (s.mat->kind != Material::Kind::Glass) break;
        if (s.front) filter *= s.mat->albedo->sample(s.u, s.v, s.p) * 0.92;
        shadow.o = s.p;
        glassed = true;
    }
    if (s.shape != L) return {};

    double pdf = lightPdf / lights.size();
    // bounce rays can't take this route through glass, so no sharing then
    double share = glassed ? 1 : misWeight(pdf, lobe.pdf);
    return filter * s.mat->albedo->sample(s.u, s.v, s.p) * lobe.value * (share / pdf);
}

// chance that directLight() would have aimed here. 0 if it's not one of the lights
double lightPdf(const Scene& scene, const Vec3& from, const Hit& h) {
    for (const Emitter* L : scene.lights())
        if (L == h.shape) return L->pdf(from, h) / scene.lights().size();
    return 0;
}

Vec3 glassBounce(const Ray& r, const Hit& h, double ior, Rng& rng) {
    double eta = h.front ? 1 / ior : ior;
    Vec3 d = normalize(r.d);
    double c = std::min(-dot(d, h.n), 1.0);
    double k = 1 - eta * eta * (1 - c * c);

    double r0 = (1 - eta) / (1 + eta);
    r0 *= r0;
    double m = 1 - c;
    double fresnel = r0 + (1 - r0) * m * m * m * m * m;

    if (k < 0 || rng.uniform() < fresnel) return reflect(d, h.n);
    return d * eta + h.n * (eta * c - std::sqrt(k));
}

}  // namespace

Color trace(const Scene& scene, Ray ray, int maxDepth, Rng& rng) {
    Color out, weight(1);
    double bouncePdf = 0;  // 0 = camera/mirror-like, nothing to share with
    Vec3 bounceFrom;
    bool viaGlass = false;
    bool bounced = false;  // past the first rough surface

    // indirect light gets capped harder, that's where fireflies come from
    auto gather = [&](Color c) {
        double peak = maxComponent(c);
        if (bounced && peak > 10) c *= 10 / peak;
        out += c;
    };

    for (int depth = 0; depth < maxDepth; ++depth) {
        Hit h;
        if (!scene.intersect(ray, kEps, kInf, h, rng)) {
            gather(weight * scene.sky(ray.d));
            break;
        }

        const Material& m = *h.mat;
        if (m.kind == Material::Kind::Emit) {
            double share = 1;
            if (bouncePdf > 0) {
                double other = lightPdf(scene, bounceFrom, h);
                // through glass the shadow ray already counted it
                if (other > 0) share = viaGlass ? 0 : misWeight(bouncePdf, other);
            }
            gather(weight * m.albedo->sample(h.u, h.v, h.p) * share);
            break;
        }

        Color albedo = m.albedo->sample(h.u, h.v, h.p);
        Vec3 next;

        switch (m.kind) {
            case Material::Kind::Matte:
            case Material::Kind::Fog:
            case Material::Kind::Gloss: {
                Vec3 view = -normalize(ray.d);
                gather(weight * directLight(scene, h, albedo, view, ray.time, rng));
                bounced = true;

                next = sampleLobe(m, h.n, view, rng);
                Lobe lobe = evalLobe(m, albedo, h.n, view, next);
                if (lobe.pdf <= 0) return out;
                weight *= lobe.value / lobe.pdf;
                albedo = Color(1);

                bouncePdf = lobe.pdf;
                bounceFrom = h.p;
                viaGlass = false;
                break;
            }
            case Material::Kind::Metal:
                bouncePdf = 0;
                next = normalize(reflect(ray.d, h.n)) + rng.unitVector() * m.roughness;
                if (dot(next, h.n) <= 0) return out;
                break;
            case Material::Kind::Glass:
                next = glassBounce(ray, h, m.ior, rng);
                viaGlass = true;
                break;
            case Material::Kind::Emit:
                break;
        }

        weight *= albedo;
        ray = {h.p, next, ray.time};

        // russian roulette, kills dim paths without biasing the result
        if (depth > 3) {
            double keep = std::min(0.95, maxComponent(weight));
            if (rng.uniform() >= keep) break;
            weight *= 1 / keep;
        }
    }
    return out;
}

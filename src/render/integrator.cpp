#include "integrator.h"
#include "../shade/sampling.h"

namespace {

// sample the cone each light sphere covers, as seen from p
Color directLight(const Scene& scene, const Hit& h, double time, Rng& rng) {
    const auto& lights = scene.lights();
    if (lights.empty()) return {};

    const Sphere* L = lights[rng.next() % lights.size()];
    Vec3 to = L->centre() - h.p;
    double dist2 = dot(to, to);
    double r2 = L->radius() * L->radius();
    if (dist2 <= r2) return {};

    double cosMax = std::sqrt(1 - r2 / dist2);
    double cosT = 1 - rng.uniform() * (1 - cosMax);
    double sinT = std::sqrt(std::max(0.0, 1 - cosT * cosT));
    double phi = rng.uniform(0, 2 * kPi);

    Vec3 w = to / std::sqrt(dist2), a, b;
    basis(w, a, b);
    Vec3 dir = a * (std::cos(phi) * sinT) + b * (std::sin(phi) * sinT) + w * cosT;

    bool fog = h.mat->kind == Material::Kind::Fog;
    double cosSurf = fog ? 1 : dot(h.n, dir);
    if (cosSurf <= 0) return {};

    // shadow rays go straight through glass, loses caustics, saves lot of noise
    Ray shadow{h.p, dir, time};
    Color filter(1);
    Hit s;
    for (int pane = 0;; ++pane) {
        if (pane > 8 || !scene.intersect(shadow, kEps, kInf, s, rng)) return {};
        if (s.mat->kind != Material::Kind::Glass) break;
        if (s.front) filter *= s.mat->albedo->sample(s.u, s.v, s.p) * 0.92;
        shadow.o = s.p;
    }
    if (s.mat != L->material()) return {};

    double pdf = 1.0 / (2 * kPi * (1 - cosMax) * lights.size());
    double phase = scatteringPdf(h.mat->kind, h.n, dir);
    return filter * s.mat->albedo->sample(s.u, s.v, s.p) * (phase / pdf);
}

bool isSampledLight(const Scene& scene, const Material* m) {
    for (const Sphere* L : scene.lights())
        if (L->material() == m) return true;
    return false;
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
    bool sampledLights = false;   // already counted the lights for this path segment or not
    bool bounced = false;         // past the first rough surface

    // indirect light gets capped harder, that's where fireflies come from
    auto gather = [&](Color c) {
        double peak = maxComponent(c);
        if (bounced && peak > 4) c *= 4 / peak;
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
            if (!sampledLights || !isSampledLight(scene, h.mat))
                gather(weight * m.albedo->sample(h.u, h.v, h.p));
            break;
        }

        Color albedo = m.albedo->sample(h.u, h.v, h.p);
        Vec3 next;

        switch (m.kind) {
            case Material::Kind::Matte:
            case Material::Kind::Fog: {
                gather(weight * albedo * directLight(scene, h, ray.time, rng));
                sampledLights = true;
                bounced = true;

                Scatter pick = sampleScatter(m.kind, h.n, rng);
                if (pick.pdf <= 0) return out;
                next = pick.dir;
                weight *= scatteringPdf(m.kind, h.n, next) / pick.pdf;
                break;
            }
            case Material::Kind::Metal:
                sampledLights = false;
                next = normalize(reflect(ray.d, h.n)) + rng.unitVector() * m.roughness;
                if (dot(next, h.n) <= 0) return out;
                break;
            case Material::Kind::Glass:
                next = glassBounce(ray, h, m.ior, rng);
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

#include "noise.h"
#include "../core/rng.h"

Noise::Noise(unsigned seed) {
    Rng rng(seed);
    for (int i = 0; i < 256; ++i) {
        grad_[i] = rng.unitVector();
        perm_[i] = i;
    }
    for (int i = 255; i > 0; --i)
        std::swap(perm_[i], perm_[rng.next() % (i + 1)]);
    for (int i = 0; i < 256; ++i) perm_[256 + i] = perm_[i];
}

double Noise::sample(const Vec3& p) const {
    int ix = int(std::floor(p.x)), iy = int(std::floor(p.y)), iz = int(std::floor(p.z));
    double fx = p.x - ix, fy = p.y - iy, fz = p.z - iz;

    auto fade = [](double t) { return t * t * (3 - 2 * t); };
    double sx = fade(fx), sy = fade(fy), sz = fade(fz);

    double sum = 0;
    for (int c = 0; c < 8; ++c) {
        int dx = c & 1, dy = (c >> 1) & 1, dz = c >> 2;
        int h = perm_[perm_[perm_[(ix + dx) & 255] + ((iy + dy) & 255)] + ((iz + dz) & 255)];
        double w = (dx ? sx : 1 - sx) * (dy ? sy : 1 - sy) * (dz ? sz : 1 - sz);
        sum += w * dot(grad_[h], Vec3(fx - dx, fy - dy, fz - dz));
    }
    return sum;
}

double Noise::turbulence(Vec3 p, int octaves) const {
    double sum = 0, amp = 1;
    for (int i = 0; i < octaves; ++i) {
        sum += amp * sample(p);
        amp *= 0.5;
        p *= 2;
    }
    return std::fabs(sum);
}

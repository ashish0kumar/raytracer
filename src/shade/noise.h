#pragma once
#include "../core/math.h"

class Noise {
public:
    explicit Noise(unsigned seed);
    double sample(const Vec3& p) const;
    double turbulence(Vec3 p, int octaves) const;

private:
    Vec3 grad_[256];
    int perm_[512];
};

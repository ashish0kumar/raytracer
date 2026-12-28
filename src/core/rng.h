#pragma once
#include <cstdint>
#include "math.h"

// pcg32. one per pixel, so no shared state and same image on any thread count
class Rng {
public:
    explicit Rng(uint64_t seed, uint64_t stream = 1) : state_(0), inc_((stream << 1) | 1) {
        next();
        state_ += seed;
        next();
    }

    uint32_t next() {
        uint64_t old = state_;
        state_ = old * 6364136223846793005ULL + inc_;
        uint32_t x = static_cast<uint32_t>(((old >> 18) ^ old) >> 27);
        uint32_t r = static_cast<uint32_t>(old >> 59);
        return (x >> r) | (x << ((32 - r) & 31));
    }

    double uniform() { return next() * 0x1p-32; }
    double uniform(double a, double b) { return a + (b - a) * uniform(); }

    Vec3 unitVector() {
        double z = uniform(-1, 1);
        double phi = uniform(0, 2 * kPi);
        double r = std::sqrt(1 - z * z);
        return {r * std::cos(phi), r * std::sin(phi), z};
    }

private:
    uint64_t state_, inc_;
};

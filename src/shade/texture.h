#pragma once
#include <string>
#include <vector>
#include "noise.h"

struct Texture {
    virtual ~Texture() = default;
    virtual Color sample(double u, double v, const Vec3& p) const = 0;
};

struct Solid : Texture {
    Color c;
    explicit Solid(Color c) : c(c) {}
    Color sample(double, double, const Vec3&) const override { return c; }
};

struct Planks : Texture {
    Color a, b;
    double width;
    Noise grain{11};
    Planks(Color a, Color b, double width) : a(a), b(b), width(width) {}
    Color sample(double u, double v, const Vec3& p) const override;
};

struct Marble : Texture {
    Color base, vein;
    double scale;
    Noise noise{5};
    Marble(Color base, Color vein, double scale) : base(base), vein(vein), scale(scale) {}
    Color sample(double u, double v, const Vec3& p) const override;
};

// two colours blended by noise. used for the moon and the globe
struct Mottled : Texture {
    Color a, b;
    double scale, lo, hi;
    Noise noise{23};
    Mottled(Color a, Color b, double scale, double lo, double hi) : a(a), b(b), scale(scale), lo(lo), hi(hi) {}
    Color sample(double u, double v, const Vec3& p) const override;
};

class ImageMap : public Texture {
public:
    explicit ImageMap(const std::string& path);
    bool loaded() const { return !pixels_.empty(); }
    Color sample(double u, double v, const Vec3& p) const override;

private:
    std::vector<float> pixels_;
    int w_ = 0, h_ = 0;
};

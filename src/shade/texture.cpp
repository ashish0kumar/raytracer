#include "texture.h"
#include "stb_image.h"

Color Planks::sample(double, double, const Vec3& p) const {
    int board = int(std::floor(p.x / width));
    double tone = 0.5 + 0.5 * std::sin(board * 12.9898);
    double g = grain.turbulence({p.x * 0.9, p.y, p.z * 0.08}, 4);
    Color c = lerp(a, b, std::clamp(0.6 * tone + g, 0.0, 1.0));
    double edge = p.x / width - board;
    return edge < 0.025 ? c * 0.35 : c;
}

Color Marble::sample(double, double, const Vec3& p) const {
    double t = 0.5 + 0.5 * std::sin(scale * (p.x + p.y) + 7 * noise.turbulence(p * scale, 6));
    return lerp(vein, base, std::pow(t, 0.35));
}

Color Mottled::sample(double, double, const Vec3& p) const {
    double n = noise.sample(p * scale) + 0.5 * noise.sample(p * scale * 2.3) + 0.25 * noise.sample(p * scale * 5.1);
    double t = std::clamp((n - lo) / (hi - lo), 0.0, 1.0);
    return lerp(a, b, t);
}

ImageMap::ImageMap(const std::string& path) {
    int n = 0;
    float* data = stbi_loadf(path.c_str(), &w_, &h_, &n, 3);
    if (!data) return;
    pixels_.assign(data, data + size_t(w_) * h_ * 3);
    stbi_image_free(data);
}

Color ImageMap::sample(double u, double v, const Vec3&) const {
    if (!loaded()) return {1, 0, 1};
    int i = std::clamp(int(u * w_), 0, w_ - 1);
    int j = std::clamp(int((1 - v) * h_), 0, h_ - 1);
    const float* px = &pixels_[(size_t(j) * w_ + i) * 3];
    return {px[0], px[1], px[2]};
}

#include "film.h"
#include <cstdint>
#include "stb_image_write.h"

namespace {
// filmic curve so the lamp doesn't clip to a flat white blob
double tonemap(double x) {
    x *= 1.35;
    x = (x * (2.51 * x + 0.03)) / (x * (2.43 * x + 0.59) + 0.14);
    x = std::clamp(x, 0.0, 1.0);
    return x <= 0.0031308 ? 12.92 * x : 1.055 * std::pow(x, 1 / 2.4) - 0.055;
}
}

bool Film::savePng(const std::string& path) const {
    std::vector<uint8_t> rgb;
    rgb.reserve(sum.size() * 3);
    double scale = 1.0 / std::max(1, samples);
    for (const Color& c : sum)
        for (int k = 0; k < 3; ++k)
            rgb.push_back(uint8_t(tonemap(c[k] * scale) * 255 + 0.5));
    return stbi_write_png(path.c_str(), width, height, 3, rgb.data(), width * 3) != 0;
}

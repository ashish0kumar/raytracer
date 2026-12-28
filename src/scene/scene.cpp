#include "scene.h"

Color Scene::sky(const Vec3& dir) const {
    Vec3 d = normalize(dir);
    Color c = lerp(skyBottom, skyTop, std::clamp(d.y * 2.0, 0.0, 1.0));
    if (stars && d.y > 0) {
        Vec3 cell(std::floor(d.x * 700), std::floor(d.y * 700), std::floor(d.z * 700));
        double h = std::sin(dot(cell, Vec3(12.9898, 78.233, 37.719))) * 43758.5453;
        if (h - std::floor(h) > 0.998) c += Color(0.7, 0.75, 0.9);
    }
    return c;
}

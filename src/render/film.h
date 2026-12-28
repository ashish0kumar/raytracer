#pragma once
#include <string>
#include <vector>
#include "../core/math.h"

// accumulates linear colour so passes can be added one after another
struct Film {
    int width, height, samples = 0;
    std::vector<Color> sum;

    Film(int w, int h) : width(w), height(h), sum(size_t(w) * h) {}
    void clear() { samples = 0; std::fill(sum.begin(), sum.end(), Color()); }
    bool savePng(const std::string& path) const;
};

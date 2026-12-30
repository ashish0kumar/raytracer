#pragma once
#include "texture.h"

struct Material {
    enum class Kind { Matte, Metal, Glass, Emit, Fog, Gloss };

    Kind kind;
    const Texture* albedo;
    double roughness = 0;
    double ior = 1.5;
};

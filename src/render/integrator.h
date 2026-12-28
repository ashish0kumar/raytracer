#pragma once
#include "../scene/scene.h"

Color trace(const Scene& scene, Ray ray, int maxDepth, Rng& rng);

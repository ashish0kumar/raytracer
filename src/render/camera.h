#pragma once
#include "../core/math.h"
#include "../core/rng.h"

// plain data, a UI can poke at this and rebuild the Camera
struct CameraSettings {
    Vec3 position{0, 0, 5};
    Vec3 target{0, 0, 0};
    Vec3 up{0, 1, 0};
    double fovDeg = 40;
    double aperture = 0;
    double focusDist = 5;
    double aspect = 16.0 / 9.0;
};

class Camera {
public:
    Camera(const CameraSettings& s, int width, int height);
    Ray ray(double px, double py, Rng& rng) const;

private:
    Vec3 eye_, corner_, dx_, dy_, right_, up_;
    double lens_;
};

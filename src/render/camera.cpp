#include "camera.h"

Camera::Camera(const CameraSettings& s, int width, int height) : eye_(s.position), lens_(s.aperture / 2) {
    Vec3 back = normalize(s.position - s.target);
    right_ = normalize(cross(s.up, back));
    up_ = cross(back, right_);

    double vh = 2 * std::tan(radians(s.fovDeg) / 2) * s.focusDist;
    double vw = vh * width / height;

    dx_ = right_ * (vw / width);
    dy_ = up_ * (-vh / height);
    corner_ = eye_ - back * s.focusDist - right_ * (vw / 2) + up_ * (vh / 2);
}

Ray Camera::ray(double px, double py, Rng& rng) const {
    Vec3 origin = eye_;
    if (lens_ > 0) {
        double r = lens_ * std::sqrt(rng.uniform());
        double a = rng.uniform(0, 2 * kPi);
        origin += right_ * (r * std::cos(a)) + up_ * (r * std::sin(a));
    }
    Vec3 target = corner_ + dx_ * px + dy_ * py;
    return {origin, target - origin, rng.uniform()};
}

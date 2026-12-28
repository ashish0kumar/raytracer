#pragma once
#include <algorithm>
#include <cmath>
#include <limits>

constexpr double kPi  = 3.14159265358979323846;
constexpr double kInf = std::numeric_limits<double>::infinity();
constexpr double kEps = 1e-4;

inline double radians(double deg) { return deg * kPi / 180.0; }

struct Vec3 {
    double x = 0, y = 0, z = 0;

    Vec3() = default;
    Vec3(double x, double y, double z) : x(x), y(y), z(z) {}
    explicit Vec3(double s) : x(s), y(s), z(s) {}

    double operator[](int i) const { return i == 0 ? x : (i == 1 ? y : z); }
    Vec3 operator-() const { return {-x, -y, -z}; }
    Vec3& operator+=(const Vec3& o) { x += o.x; y += o.y; z += o.z; return *this; }
    Vec3& operator*=(const Vec3& o) { x *= o.x; y *= o.y; z *= o.z; return *this; }
    Vec3& operator*=(double s) { x *= s; y *= s; z *= s; return *this; }
};

using Color = Vec3;

inline Vec3 operator+(Vec3 a, const Vec3& b) { return a += b; }
inline Vec3 operator-(const Vec3& a, const Vec3& b) { return {a.x - b.x, a.y - b.y, a.z - b.z}; }
inline Vec3 operator*(Vec3 a, const Vec3& b) { return a *= b; }
inline Vec3 operator*(Vec3 a, double s) { return a *= s; }
inline Vec3 operator*(double s, Vec3 a) { return a *= s; }
inline Vec3 operator/(Vec3 a, double s) { return a *= 1.0 / s; }

inline double dot(const Vec3& a, const Vec3& b) { return a.x * b.x + a.y * b.y + a.z * b.z; }
inline Vec3 cross(const Vec3& a, const Vec3& b) {
    return {a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x};
}
inline double length(const Vec3& v) { return std::sqrt(dot(v, v)); }
inline Vec3 normalize(const Vec3& v) { return v / length(v); }
inline double maxComponent(const Vec3& v) { return std::max(v.x, std::max(v.y, v.z)); }
inline Vec3 lerp(const Vec3& a, const Vec3& b, double t) { return a * (1 - t) + b * t; }
inline Vec3 minVec(const Vec3& a, const Vec3& b) { return {std::min(a.x, b.x), std::min(a.y, b.y), std::min(a.z, b.z)}; }
inline Vec3 maxVec(const Vec3& a, const Vec3& b) { return {std::max(a.x, b.x), std::max(a.y, b.y), std::max(a.z, b.z)}; }
inline Vec3 reflect(const Vec3& d, const Vec3& n) { return d - 2 * dot(d, n) * n; }

// frisvad-ish basis around n, n must be unit
inline void basis(const Vec3& n, Vec3& t, Vec3& b) {
    double s = std::copysign(1.0, n.z);
    double a = -1.0 / (s + n.z);
    double c = n.x * n.y * a;
    t = {1 + s * n.x * n.x * a, s * c, -s * n.x};
    b = {c, s + n.y * n.y * a, -n.y};
}

struct Ray {
    Vec3 o, d;
    double time = 0;
    Vec3 at(double t) const { return o + d * t; }
};

struct Aabb {
    Vec3 lo{kInf, kInf, kInf};
    Vec3 hi{-kInf, -kInf, -kInf};

    Aabb() = default;
    Aabb(const Vec3& a, const Vec3& b) : lo(minVec(a, b)), hi(maxVec(a, b)) {}

    void grow(const Vec3& p) { lo = minVec(lo, p); hi = maxVec(hi, p); }
    void grow(const Aabb& b) { lo = minVec(lo, b.lo); hi = maxVec(hi, b.hi); }
    Vec3 centre() const { return (lo + hi) * 0.5; }

    double area() const {
        Vec3 e = hi - lo;
        if (e.x < 0) return 0;
        return 2 * (e.x * e.y + e.y * e.z + e.z * e.x);
    }

    // inv = 1/dir, computed once per ray
    bool hit(const Vec3& o, const Vec3& inv, double tMin, double tMax, double& entry) const {
        for (int k = 0; k < 3; ++k) {
            double a = (lo[k] - o[k]) * inv[k];
            double b = (hi[k] - o[k]) * inv[k];
            if (inv[k] < 0) std::swap(a, b);
            tMin = a > tMin ? a : tMin;
            tMax = b < tMax ? b : tMax;
            if (tMax < tMin) return false;
        }
        entry = tMin;
        return true;
    }
};

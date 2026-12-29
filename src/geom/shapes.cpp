#include "shapes.h"

bool Sphere::intersect(const Ray& r, double tMin, double tMax, Hit& h, Rng&) const {
    Vec3 c = c_ + drift_ * r.time;
    Vec3 oc = c - r.o;
    double a = dot(r.d, r.d);
    double half = dot(r.d, oc);
    double disc = half * half - a * (dot(oc, oc) - r_ * r_);
    if (disc < 0) return false;

    double s = std::sqrt(disc);
    double t = (half - s) / a;
    if (t <= tMin || t >= tMax) {
        t = (half + s) / a;
        if (t <= tMin || t >= tMax) return false;
    }

    h.t = t;
    h.p = r.at(t);
    Vec3 n = (h.p - c) / r_;
    h.orient(r, n);
    h.u = (std::atan2(-n.z, n.x) + kPi) / (2 * kPi);
    h.v = std::acos(std::clamp(-n.y, -1.0, 1.0)) / kPi;
    h.mat = mat_;
    return true;
}

Aabb Sphere::bounds() const {
    Vec3 e(r_);
    Aabb box(c_ - e, c_ + e);
    box.grow(Aabb(c_ + drift_ - e, c_ + drift_ + e));
    return box;
}

double Sphere::sample(const Vec3& from, Rng& rng, Vec3& dir) const {
    Vec3 to = c_ - from;
    double dist2 = dot(to, to);
    if (dist2 <= r_ * r_) return 0;

    // uniform inside the cone the sphere covers
    double cosMax = std::sqrt(1 - r_ * r_ / dist2);
    double cosT = 1 - rng.uniform() * (1 - cosMax);
    double sinT = std::sqrt(std::max(0.0, 1 - cosT * cosT));
    double phi = rng.uniform(0, 2 * kPi);

    Vec3 w = to / std::sqrt(dist2), a, b;
    basis(w, a, b);
    dir = a * (std::cos(phi) * sinT) + b * (std::sin(phi) * sinT) + w * cosT;
    return 1 / (2 * kPi * (1 - cosMax));
}

double Sphere::pdf(const Vec3& from, const Hit&) const {
    Vec3 to = c_ - from;
    double dist2 = dot(to, to);
    if (dist2 <= r_ * r_) return 0;
    return 1 / (2 * kPi * (1 - std::sqrt(1 - r_ * r_ / dist2)));
}

Quad::Quad(Vec3 corner, Vec3 a, Vec3 b, const Material* m) : q_(corner), a_(a), b_(b), mat_(m) {
    Vec3 n = cross(a, b);
    n_ = normalize(n);
    w_ = n / dot(n, n);
    d_ = dot(n_, q_);
}

bool Quad::intersect(const Ray& r, double tMin, double tMax, Hit& h, Rng&) const {
    double denom = dot(n_, r.d);
    if (std::fabs(denom) < 1e-9) return false;

    double t = (d_ - dot(n_, r.o)) / denom;
    if (t <= tMin || t >= tMax) return false;

    Vec3 p = r.at(t);
    Vec3 rel = p - q_;
    double u = dot(w_, cross(rel, b_));
    double v = dot(w_, cross(a_, rel));
    if (u < 0 || u > 1 || v < 0 || v > 1) return false;

    h.t = t; h.u = u; h.v = v; h.p = p; h.mat = mat_;
    h.orient(r, n_);
    return true;
}

Aabb Quad::bounds() const {
    Aabb box(q_, q_ + a_ + b_);
    box.grow(Aabb(q_ + a_, q_ + b_));
    // flat boxes break the slab test
    box.lo = box.lo - Vec3(kEps);
    box.hi = box.hi + Vec3(kEps);
    return box;
}

double Quad::sample(const Vec3& from, Rng& rng, Vec3& dir) const {
    double u = rng.uniform(), v = rng.uniform();
    Vec3 to = q_ + a_ * u + b_ * v - from;
    double dist2 = dot(to, to);
    dir = to / std::sqrt(dist2);

    double cosine = std::fabs(dot(n_, dir));
    if (cosine < 1e-6) return 0;
    // area pdf -> solid angle pdf
    return dist2 / (cosine * length(cross(a_, b_)));
}

double Quad::pdf(const Vec3& from, const Hit& h) const {
    Vec3 to = h.p - from;
    double dist2 = dot(to, to);
    double cosine = std::fabs(dot(n_, to)) / std::sqrt(dist2);
    if (cosine < 1e-6) return 0;
    return dist2 / (cosine * length(cross(a_, b_)));
}

Box::Box(Vec3 centre, Vec3 size, const Material* m, double yawDeg)
    : c_(centre), half_(size * 0.5), sin_(std::sin(radians(yawDeg))), cos_(std::cos(radians(yawDeg))), mat_(m) {}

bool Box::intersect(const Ray& r, double tMin, double tMax, Hit& h, Rng&) const {
    Vec3 o = toLocal(r.o - c_);
    Vec3 d = toLocal(r.d);

    double enter = -kInf, leave = kInf;
    int enterAxis = 0, leaveAxis = 0;
    for (int k = 0; k < 3; ++k) {
        double inv = 1.0 / d[k];
        double a = (-half_[k] - o[k]) * inv;
        double b = (half_[k] - o[k]) * inv;
        if (a > b) std::swap(a, b);
        if (a > enter) { enter = a; enterAxis = k; }
        if (b < leave) { leave = b; leaveAxis = k; }
    }
    if (enter > leave) return false;

    double t = enter;
    int axis = enterAxis;
    bool inside = false;
    if (t <= tMin) { t = leave; axis = leaveAxis; inside = true; }
    if (t <= tMin || t >= tMax) return false;

    double sign = (d[axis] > 0) == inside ? 1 : -1;
    Vec3 n(axis == 0 ? sign : 0, axis == 1 ? sign : 0, axis == 2 ? sign : 0);
    Vec3 local = o + d * t;

    h.t = t;
    h.p = r.at(t);
    h.orient(r, toWorld(n));
    h.u = local[(axis + 1) % 3] / (2 * half_[(axis + 1) % 3]) + 0.5;
    h.v = local[(axis + 2) % 3] / (2 * half_[(axis + 2) % 3]) + 0.5;
    h.mat = mat_;
    return true;
}

Aabb Box::bounds() const {
    Aabb box;
    for (int i = 0; i < 8; ++i) {
        Vec3 corner((i & 1) ? half_.x : -half_.x, (i & 2) ? half_.y : -half_.y, (i & 4) ? half_.z : -half_.z);
        box.grow(c_ + toWorld(corner));
    }
    return box;
}

bool Cone::intersect(const Ray& r, double tMin, double tMax, Hit& h, Rng&) const {
    Vec3 o = r.o - base_;
    Vec3 d = r.d;
    double k2 = (r_ / h_) * (r_ / h_);
    double drop = h_ - o.y;

    double a = d.x * d.x + d.z * d.z - k2 * d.y * d.y;
    double half = o.x * d.x + o.z * d.z + k2 * drop * d.y;
    double c = o.x * o.x + o.z * o.z - k2 * drop * drop;

    bool found = false;
    auto take = [&](double t, const Vec3& n) {
        h.t = tMax = t;
        h.p = r.at(t);
        h.u = h.v = 0;
        h.mat = mat_;
        h.orient(r, normalize(n));
        found = true;
    };

    double disc = half * half - a * c;
    if (disc >= 0 && std::fabs(a) > 1e-12) {
        double s = std::sqrt(disc);
        for (double t : {(-half - s) / a, (-half + s) / a}) {
            if (t <= tMin || t >= tMax) continue;
            Vec3 p = o + d * t;
            if (p.y < 0 || p.y > h_) continue;
            take(t, {p.x, k2 * (h_ - p.y) + 1e-9, p.z});
        }
    }
    // bottom cap
    if (std::fabs(d.y) > 1e-12) {
        double t = -o.y / d.y;
        Vec3 p = o + d * t;
        if (t > tMin && t < tMax && p.x * p.x + p.z * p.z <= r_ * r_) take(t, {0, -1, 0});
    }
    return found;
}

bool Fog::intersect(const Ray& r, double tMin, double tMax, Hit& h, Rng& rng) const {
    Hit in, out;
    if (!shell_->intersect(r, -kInf, kInf, in, rng)) return false;
    if (!shell_->intersect(r, in.t + kEps, kInf, out, rng)) return false;

    double t0 = std::max(in.t, tMin);
    double t1 = std::min(out.t, tMax);
    if (t0 >= t1) return false;

    double len = length(r.d);
    double travel = -std::log(1 - rng.uniform()) / density_;
    if (travel >= (t1 - t0) * len) return false;

    h.t = t0 + travel / len;
    h.p = r.at(h.t);
    h.n = {0, 1, 0};
    h.front = true;
    h.mat = mat_;
    return true;
}

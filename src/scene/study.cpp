#include "study.h"
#include "../core/rng.h"

namespace {

void room(Scene& s) {
    auto floor = s.matte(s.texture<Planks>(Color(0.23, 0.12, 0.06), Color(0.09, 0.045, 0.025), 0.7));
    auto wall = s.matte(Color(0.20, 0.26, 0.30));
    auto trim = s.matte(Color(0.55, 0.50, 0.42));

    s.add<Quad>(Vec3(-16, 0, -3), Vec3(32, 0, 0), Vec3(0, 0, 18), floor);

    // back wall in four pieces, window hole is x[-0.5, 3.5] y[3, 6]
    s.add<Quad>(Vec3(-16, 0, -3), Vec3(15.5, 0, 0), Vec3(0, 12, 0), wall);
    s.add<Quad>(Vec3(3.5, 0, -3), Vec3(12.5, 0, 0), Vec3(0, 12, 0), wall);
    s.add<Quad>(Vec3(-0.5, 0, -3), Vec3(4, 0, 0), Vec3(0, 3, 0), wall);
    s.add<Quad>(Vec3(-0.5, 6, -3), Vec3(4, 0, 0), Vec3(0, 6, 0), wall);

    s.add<Box>(Vec3(1.5, 3.0, -2.93), Vec3(4.3, 0.14, 0.3), trim);
    s.add<Box>(Vec3(1.5, 6.0, -2.95), Vec3(4.3, 0.12, 0.12), trim);
    s.add<Box>(Vec3(-0.5, 4.5, -2.95), Vec3(0.12, 3.0, 0.12), trim);
    s.add<Box>(Vec3(3.5, 4.5, -2.95), Vec3(0.12, 3.0, 0.12), trim);
    s.add<Box>(Vec3(1.5, 4.5, -2.98), Vec3(0.07, 3.0, 0.07), trim);
    s.add<Box>(Vec3(1.5, 4.5, -2.98), Vec3(4.0, 0.07, 0.07), trim);
}

void desk(Scene& s) {
    auto wood = s.matte(s.texture<Planks>(Color(0.30, 0.14, 0.06), Color(0.16, 0.07, 0.03), 1.3));
    auto dark = s.matte(Color(0.06, 0.035, 0.02));
    s.add<Box>(Vec3(0, 1.85, 0), Vec3(8.4, 0.3, 3.4), wood);
    for (double x : {-3.9, 3.9})
        for (double z : {-1.4, 1.4})
            s.add<Box>(Vec3(x, 0.85, z), Vec3(0.25, 1.7, 0.25), dark);
}

void lamp(Scene& s) {
    // auto brass = s.metal(Color(0.80, 0.60, 0.30), 0.18);
    auto brass = s.gloss(Color(0.80, 0.60, 0.30), 0.3);
    s.add<Box>(Vec3(-2.9, 2.08, -0.4), Vec3(0.9, 0.16, 0.9), brass, 20);
    s.add<Box>(Vec3(-2.9, 2.75, -0.4), Vec3(0.1, 1.2, 0.1), brass);
    s.light(Vec3(-2.9, 3.68, -0.4), 0.34, s.emit(Color(42, 25, 11)));
}

void books(Scene& s) {
    Rng rng(7);
    const Color covers[] = {{0.35, 0.04, 0.04}, {0.04, 0.12, 0.25}, {0.07, 0.2, 0.09}, {0.45, 0.28, 0.05}};
    double y = 2.0;
    for (int i = 0; i < 4; ++i) {
        double h = rng.uniform(0.15, 0.25);
        s.add<Box>(Vec3(2.9, y + h / 2, -0.7), Vec3(1.5 - 0.12 * i, h, 1.0), s.matte(covers[i]), rng.uniform(-18, 18));
        y += h;
    }
    // little globe sitting on the pile
    const Texture* earth;
    earth = s.texture<Mottled>(Color(0.03, 0.12, 0.35), Color(0.15, 0.4, 0.1), 3.2, 0.0, 0.12);
    s.add<Sphere>(Vec3(2.9, y + 0.42, -0.7), 0.42, s.matte(earth));
}

void snowGlobe(Scene& s) {
    Vec3 c(-0.9, 2.95, 0.35);
    auto base = s.matte(s.texture<Marble>(Color(0.75), Color(0.04, 0.05, 0.07), 4.0));
    s.add<Box>(Vec3(c.x, 2.16, c.z), Vec3(1.15, 0.32, 1.15), base, 30);

    s.add<Sphere>(c, 0.68, s.glass(1.5));
    auto inner = s.make<Sphere>(c, 0.66, nullptr);
    s.add<Fog>(inner, 0.55, s.fog(Color(0.75, 0.85, 1.0)));
    s.add<Sphere>(c - Vec3(0, 0.3, 0), 0.22, s.matte(Color(0.6, 0.05, 0.05)));
    s.add<Sphere>(c - Vec3(0, 0.02, 0), 0.13, s.matte(Color(0.8)));
}

void trinkets(Scene& s) {
    // s.add<Sphere>(Vec3(0.75, 2.45, -0.5), 0.45, s.metal(Color(0.85, 0.87, 0.92), 0.02));
    s.add<Sphere>(Vec3(0.75, 2.45, -0.5), 0.45, s.gloss(Color(0.85, 0.87, 0.92), 0.3));
    s.add<Sphere>(Vec3(1.45, 2.24, 0.75), 0.24, s.glass(1.5, Color(0.55, 0.95, 0.75)));

    // a marble still rolling, gives the motion blur
    s.add<Sphere>(Vec3(0.05, 2.2, 1.2), 0.2, s.metal(Color(0.95, 0.6, 0.5), 0.05), Vec3(0.3, 0, 0));

    Rng rng(99);
    auto brass = s.metal(Color(0.85, 0.65, 0.25), 0.3);
    for (int i = 0; i < 40; ++i) {
        Vec3 p(rng.uniform(1.9, 3.6), 2.04, rng.uniform(0.3, 1.3));
        s.add<Sphere>(p, 0.04, brass);
    }
}

void tree(Scene& s) {
    const Vec3 at(-5.9, 0, -1.2);
    auto bark = s.matte(Color(0.09, 0.045, 0.02));
    auto needles = s.matte(s.texture<Mottled>(Color(0.015, 0.09, 0.035), Color(0.07, 0.24, 0.09), 9.0, -0.4, 0.4));
    s.add<Box>(at + Vec3(0, 0.45, 0), Vec3(0.4, 0.9, 0.4), bark);

    const Material* bulbs[] = {s.emit(Color(9, 5, 1.5)), s.emit(Color(8, 0.7, 0.5)),
                               s.emit(Color(0.6, 2.5, 9)), s.emit(Color(0.8, 7, 1.5))};
    const Material* baubles[] = {s.metal(Color(0.85, 0.08, 0.08), 0.08), s.metal(Color(0.9, 0.68, 0.25), 0.08),
                                 s.metal(Color(0.75, 0.78, 0.85), 0.05)};

    // base height, radius, height
    const double tiers[][3] = {{0.8, 1.65, 2.0}, {1.85, 1.35, 1.8}, {2.9, 1.05, 1.6}, {3.9, 0.72, 1.5}};

    Rng rng(2512);
    for (const auto& t : tiers) {
        double y = t[0], radius = t[1], height = t[2];
        s.add<Cone>(at + Vec3(0, y, 0), radius, height, needles);

        // point just off the surface, f = how far up this tier
        auto onSurface = [&](double f, double angle, double lift) {
            double rr = radius * (1 - f) + lift;
            return at + Vec3(rr * std::cos(angle), y + f * height, rr * std::sin(angle));
        };

        // fairy lights, a loose wavy string round each tier
        int count = int(radius * 18);
        for (int i = 0; i < count; ++i) {
            double a = 2 * kPi * i / count;
            double f = 0.17 + 0.09 * std::sin(a * 3 + y);
            s.add<Sphere>(onSurface(f, a, 0.05), 0.045, bulbs[i % 4]);
        }
        for (int i = 0; i < int(radius * 7); ++i) {
            double a = 2 * kPi * (i + rng.uniform(0, 0.6)) / int(radius * 7);
            s.add<Sphere>(onSurface(rng.uniform(0.04, 0.45), a, 0.09), 0.11, baubles[i % 3]);
        }
    }

    // star
    Vec3 top = at + Vec3(0, 5.55, 0);
    auto glow = s.emit(Color(10, 7, 2));
    s.add<Sphere>(top, 0.14, glow);
    s.add<Box>(top, Vec3(0.62, 0.05, 0.05), glow);
    s.add<Box>(top, Vec3(0.05, 0.62, 0.05), glow);

    // presents
    // auto ribbon = s.metal(Color(0.9, 0.7, 0.3), 0.25);
    auto ribbon = s.gloss(Color(0.9, 0.7, 0.3), 0.35);
    auto present = [&](Vec3 p, double size, Color paper, double yaw) {
        Vec3 c = p + Vec3(0, size / 2, 0);
        s.add<Box>(c, Vec3(size), s.matte(paper), yaw);
        s.add<Box>(c, Vec3(size * 1.02, size * 1.02, size * 0.16), ribbon, yaw);
        s.add<Box>(c, Vec3(size * 0.16, size * 1.02, size * 1.02), ribbon, yaw);
    };
    present({-6.7, 0, 0.7}, 0.8, {0.5, 0.04, 0.05}, 25);
    present({-5.4, 0, 0.9}, 0.6, {0.05, 0.18, 0.4}, -15);
}

}  // namespace

void buildStudy(Scene& s, CameraSettings& cam) {
    s.skyTop = {0.004, 0.008, 0.028};
    s.skyBottom = {0.03, 0.045, 0.09};
    s.stars = true;

    room(s);
    desk(s);
    lamp(s);
    books(s);
    snowGlobe(s);
    trinkets(s);
    tree(s);

    // the cube
    // s.add<Box>(Vec3(-1.95, 2.3, 0.95), Vec3(0.6), s.metal(Color(0.25, 0.7, 0.75), 0.12), 32);
    s.add<Box>(Vec3(-1.95, 2.3, 0.95), Vec3(0.6), s.gloss(Color(0.25, 0.7, 0.75), 0.25), 32);

    auto moon = s.texture<Mottled>(Color(2.2, 2.3, 2.6), Color(5.0, 5.2, 5.6), 0.55, -0.3, 0.3);
    s.light(Vec3(6.2, 8.2, -30), 1.6, s.emit(moon));

    // soft cool fill from behind the camera, out of frame
    s.light(Vec3(7, 9, 11), 2.0, s.emit(Color(1.1, 1.35, 1.9)));

    cam.position = {0.6, 4.3, 10.5};
    cam.target = {-0.9, 3.0, 0};
    cam.fovDeg = 38;
    cam.aperture = 0.1;
    cam.focusDist = length(Vec3(-0.9, 2.95, 0.9) - cam.position);

    s.panel({-2, 7, 1}, {3, 0, 0}, {0, 0, 1.5}, s.emit(Color(3, 2.5, 2)));

    s.commit();
}

#include "cornell.h"

void buildCornell(Scene& s, CameraSettings& cam) {
    auto red = s.matte(Color(0.65, 0.05, 0.05));
    auto white = s.matte(Color(0.73));
    auto green = s.matte(Color(0.12, 0.45, 0.15));

    s.add<Quad>(Vec3(555, 0, 0), Vec3(0, 555, 0), Vec3(0, 0, 555), green);
    s.add<Quad>(Vec3(0, 0, 0), Vec3(0, 555, 0), Vec3(0, 0, 555), red);
    s.add<Quad>(Vec3(0, 0, 0), Vec3(555, 0, 0), Vec3(0, 0, 555), white);
    s.add<Quad>(Vec3(0, 555, 0), Vec3(555, 0, 0), Vec3(0, 0, 555), white);
    s.add<Quad>(Vec3(0, 0, 555), Vec3(555, 0, 0), Vec3(0, 555, 0), white);

    s.panel({213, 554, 227}, {130, 0, 0}, {0, 0, 105}, s.emit(Color(15)));

    s.add<Box>(Vec3(366, 165, 353), Vec3(165, 330, 165), white, 15);
    s.add<Sphere>(Vec3(185, 90, 170), 90, s.glass(1.5));

    cam.position = {278, 278, -800};
    cam.target = {278, 278, 0};
    cam.fovDeg = 40;
    cam.focusDist = 800;
    cam.aspect = 1.0;

    s.commit();
}

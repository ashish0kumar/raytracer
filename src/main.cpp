#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <filesystem>
#include "render/renderer.h"
#include "scene/cornell.h"
#include "scene/study.h"

int main(int argc, char** argv) {
    int width = 1200, spp = 256, depth = 16, threads = 0;
    std::string out, name = "study";

    for (int i = 1; i < argc; i += 2) {
        const char* key = argv[i];
        const char* val = i + 1 < argc ? argv[i + 1] : nullptr;
        if (val && !std::strcmp(key, "-w")) width = std::atoi(val);
        else if (val && !std::strcmp(key, "-s")) spp = std::atoi(val);
        else if (val && !std::strcmp(key, "-d")) depth = std::atoi(val);
        else if (val && !std::strcmp(key, "-t")) threads = std::atoi(val);
        else if (val && !std::strcmp(key, "-o")) out = val;
        else if (val && !std::strcmp(key, "--scene")) name = val;
        else {
            std::fprintf(stderr, "usage: raytracer [-w width] [-s spp] [-d depth] [-t threads] [-o file.png] [--scene study|cornell]\n");
            return 1;
        }
    }
    if (width < 16 || spp < 1 || depth < 1 || threads < 0) {
        std::fprintf(stderr, "bad arguments\n");
        return 1;
    }

    Scene scene;
    CameraSettings view;
    if (name == "study") buildStudy(scene, view);
    else if (name == "cornell") buildCornell(scene, view);
    else {
        std::fprintf(stderr, "no scene called %s\n", name.c_str());
        return 1;
    }
    if (out.empty()) {
        std::filesystem::create_directories("renders");
        out = "renders/" + name + ".png";
    }

    Film film(width, int(width / view.aspect));
    Camera cam(view, film.width, film.height);
    Renderer renderer(threads);

    auto start = std::chrono::steady_clock::now();
    std::fprintf(stderr, "%dx%d, %d spp, %u threads\n", film.width, film.height, spp, renderer.threadCount());

    while (film.samples < spp) {
        renderer.render(scene, cam, film, std::min(16, spp - film.samples), depth);
        if (!film.savePng(out)) {
            std::fprintf(stderr, "\ncouldn't write %s\n", out.c_str());
            return 1;
        }
        std::fprintf(stderr, "\r%d / %d", film.samples, spp);
    }

    std::chrono::duration<double> took = std::chrono::steady_clock::now() - start;
    std::fprintf(stderr, "\ndone in %.1fs -> %s\n", took.count(), out.c_str());
}

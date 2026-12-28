#pragma once
#include <atomic>
#include <condition_variable>
#include <mutex>
#include <thread>
#include <vector>
#include "camera.h"
#include "film.h"
#include "../scene/scene.h"

// workers stay alive between passes and pull small tiles off an atomic counter
class Renderer {
public:
    explicit Renderer(unsigned threads = 0);
    ~Renderer();

    // adds "spp" samples to every pixel. blocks till done or cancelled
    bool render(const Scene& scene, const Camera& cam, Film& film, int spp, int maxDepth);
    void cancel() { cancel_ = true; }
    unsigned threadCount() const { return unsigned(workers_.size()); }

private:
    struct Job {
        const Scene* scene;
        const Camera* cam;
        Film* film;
        int spp, maxDepth, tilesX, tiles;
    };

    void workerLoop();
    void renderTile(int index);

    std::vector<std::thread> workers_;
    std::mutex lock_;
    std::condition_variable wake_, done_;
    Job job_{};
    std::atomic<int> nextTile_{0};
    std::atomic<bool> cancel_{false};
    unsigned busy_ = 0;
    unsigned long generation_ = 0;
    bool quit_ = false;
};

#include "renderer.h"
#include "integrator.h"

namespace {
constexpr int kTile = 16;
}

Renderer::Renderer(unsigned threads) {
    if (!threads) threads = std::max(1u, std::thread::hardware_concurrency());
    for (unsigned i = 0; i < threads; ++i) workers_.emplace_back([this] { workerLoop(); });
}

Renderer::~Renderer() {
    {
        std::lock_guard<std::mutex> g(lock_);
        quit_ = true;
    }
    wake_.notify_all();
    for (auto& w : workers_) w.join();
}

bool Renderer::render(const Scene& scene, const Camera& cam, Film& film, int spp, int maxDepth) {
    std::unique_lock<std::mutex> g(lock_);
    int tx = (film.width + kTile - 1) / kTile;
    int ty = (film.height + kTile - 1) / kTile;
    job_ = {&scene, &cam, &film, spp, maxDepth, tx, tx * ty};
    nextTile_ = 0;
    cancel_ = false;
    busy_ = threadCount();
    ++generation_;
    wake_.notify_all();
    done_.wait(g, [this] { return busy_ == 0; });

    if (cancel_) return false;   // film is half updated, caller should clear it
    film.samples += spp;
    return true;
}

void Renderer::workerLoop() {
    unsigned long seen = 0;
    for (;;) {
        {
            std::unique_lock<std::mutex> g(lock_);
            wake_.wait(g, [&] { return quit_ || generation_ != seen; });
            if (quit_) return;
            seen = generation_;
        }
        int i;
        while (!cancel_ && (i = nextTile_.fetch_add(1)) < job_.tiles) renderTile(i);

        std::lock_guard<std::mutex> g(lock_);
        if (--busy_ == 0) done_.notify_one();
    }
}

void Renderer::renderTile(int index) {
    Film& film = *job_.film;
    int x0 = (index % job_.tilesX) * kTile;
    int y0 = (index / job_.tilesX) * kTile;

    for (int y = y0; y < std::min(y0 + kTile, film.height); ++y) {
        for (int x = x0; x < std::min(x0 + kTile, film.width); ++x) {
            size_t p = size_t(y) * film.width + x;
            Rng rng(p * 0x9E3779B97F4A7C15ULL + film.samples, p);

            // jittered grid over the pixel, leftovers are plain random
            int grid = int(std::sqrt(double(job_.spp)));
            Color acc;
            for (int s = 0; s < job_.spp; ++s) {
                double jx = rng.uniform(), jy = rng.uniform();
                if (s < grid * grid) {
                    jx = (s % grid + jx) / grid;
                    jy = (s / grid + jy) / grid;
                }
                Color c = trace(*job_.scene, job_.cam->ray(x + jx, y + jy, rng), job_.maxDepth, rng);
                acc += c;
            }
            film.sum[p] += acc;
        }
    }
}

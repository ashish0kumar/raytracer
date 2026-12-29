#include "bvh.h"
#include <algorithm>

namespace {
constexpr int kBins = 12;
constexpr int kLeaf = 2;
constexpr int kMaxDepth = 60;
}

void Bvh::build(const std::vector<const Primitive*>& prims) {
    nodes_.clear();
    order_.clear();
    if (prims.empty()) return;

    std::vector<Item> items;
    for (const Primitive* p : prims) {
        Aabb b = p->bounds();
        items.push_back({p, b, b.centre()});
    }
    split(items, 0, int(items.size()), 0);
    for (const Item& it : items) order_.push_back(it.prim);
}

void Bvh::split(std::vector<Item>& items, int begin, int end, int depth) {
    size_t self = nodes_.size();
    nodes_.emplace_back();

    Aabb box, mids;
    for (int i = begin; i < end; ++i) {
        box.grow(items[i].box);
        mids.grow(items[i].mid);
    }
    nodes_[self].box = box;

    int n = end - begin;
    auto makeLeaf = [&] {
        nodes_[self].first = uint32_t(begin);
        nodes_[self].count = uint32_t(n);
    };
    if (n <= kLeaf || depth >= kMaxDepth) return makeLeaf();

    int bestAxis = -1, bestBin = 0;
    double bestCost = kInf;
    for (int axis = 0; axis < 3; ++axis) {
        double lo = mids.lo[axis], span = mids.hi[axis] - lo;
        if (span <= 0) continue;

        Aabb bins[kBins];
        int counts[kBins] = {};
        for (int i = begin; i < end; ++i) {
            int b = std::min(kBins - 1, int((items[i].mid[axis] - lo) / span * kBins));
            bins[b].grow(items[i].box);
            counts[b]++;
        }

        double rightArea[kBins];
        int rightCount[kBins];
        Aabb acc;
        int c = 0;
        for (int b = kBins - 1; b > 0; --b) {
            acc.grow(bins[b]);
            c += counts[b];
            rightArea[b] = acc.area();
            rightCount[b] = c;
        }

        Aabb left;
        int lc = 0;
        for (int b = 1; b < kBins; ++b) {
            left.grow(bins[b - 1]);
            lc += counts[b - 1];
            if (lc == 0 || rightCount[b] == 0) continue;
            double cost = left.area() * lc + rightArea[b] * rightCount[b];
            if (cost < bestCost) { bestCost = cost; bestAxis = axis; bestBin = b; }
        }
    }
    if (bestAxis < 0) return makeLeaf();

    double lo = mids.lo[bestAxis], span = mids.hi[bestAxis] - lo;
    auto it = std::partition(items.begin() + begin, items.begin() + end, [&](const Item& item) {
        return std::min(kBins - 1, int((item.mid[bestAxis] - lo) / span * kBins)) < bestBin;
    });
    int mid = int(it - items.begin());

    split(items, begin, mid, depth + 1);
    nodes_[self].first = uint32_t(nodes_.size());
    split(items, mid, end, depth + 1);
}

bool Bvh::intersect(const Ray& r, double tMin, double tMax, Hit& h, Rng& rng) const {
    if (nodes_.empty()) return false;
    Vec3 inv(1.0 / r.d.x, 1.0 / r.d.y, 1.0 / r.d.z);

    double entry;
    if (!nodes_[0].box.hit(r.o, inv, tMin, tMax, entry)) return false;

    uint32_t stack[kMaxDepth + 4];
    int top = 0;
    stack[top++] = 0;
    bool found = false;

    while (top) {
        uint32_t id = stack[--top];
        const Node& node = nodes_[id];

        if (node.count) {
            for (uint32_t i = 0; i < node.count; ++i) {
                if (order_[node.first + i]->intersect(r, tMin, tMax, h, rng)) {
                    tMax = h.t;
                    h.shape = order_[node.first + i];
                    found = true;
                }
            }
            continue;
        }

        uint32_t a = id + 1, b = node.first;
        double ta, tb;
        bool hitA = nodes_[a].box.hit(r.o, inv, tMin, tMax, ta);
        bool hitB = nodes_[b].box.hit(r.o, inv, tMin, tMax, tb);
        // push far child first so the near one gets popped next
        if (hitA && hitB) {
            if (ta > tb) std::swap(a, b);
            stack[top++] = b;
            stack[top++] = a;
        } else if (hitA) {
            stack[top++] = a;
        } else if (hitB) {
            stack[top++] = b;
        }
    }
    return found;
}

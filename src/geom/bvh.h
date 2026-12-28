#pragma once
#include <cstdint>
#include <vector>
#include "primitive.h"

// flat array BVH, binned SAH build, stack traversal
class Bvh {
public:
    void build(const std::vector<const Primitive*>& prims);
    bool intersect(const Ray& r, double tMin, double tMax, Hit& h, Rng& rng) const;

private:
    struct Node {
        Aabb box;
        uint32_t first = 0;   // leaf: first prim, inner: right child
        uint32_t count = 0;   // 0 for inner nodes
    };
    struct Item {
        const Primitive* prim;
        Aabb box;
        Vec3 mid;
    };

    void split(std::vector<Item>& items, int begin, int end, int depth);

    std::vector<Node> nodes_;
    std::vector<const Primitive*> order_;
};

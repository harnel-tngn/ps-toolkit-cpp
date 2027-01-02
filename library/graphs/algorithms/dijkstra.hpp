#pragma once

#include <cassert>
#include <cstddef>
#include <cstdint>
#include <queue>
#include <span>
#include <vector>

#include "library/graphs/graphs/weighted_adjacent_graph.hpp"

// note: distance is -1 when unreachable
inline std::vector<int64_t> dijkstra(const weighted_adjacent_graph &graph, const std::span<const int32_t> starts) {
    struct pq_elem {
        int32_t node;
        int64_t dist_sum;
    };

    size_t n = (size_t)graph.size();
    std::vector<int64_t> dists(n, -1);

    const auto comp = [](const pq_elem &l, const pq_elem &r) { return l.dist_sum > r.dist_sum; };
    std::priority_queue<pq_elem, std::vector<pq_elem>, decltype(comp)> pq(comp);
    for (auto start : starts) {
        if (dists[(size_t)start] == -1) {
            pq.push({start, 0});
            dists[(size_t)start] = 0;
        }
    }

    while (!pq.empty()) {
        auto [curr, dist_sum] = pq.top();
        pq.pop();

        if (dists[(size_t)curr] != dist_sum)
            continue;

        for (auto [dst, dist] : graph.adjacent(curr)) {
            assert(dist >= 0);
            auto new_dist_sum = dist_sum + dist;
            if (dists[(size_t)dst] == -1 || new_dist_sum < dists[(size_t)dst]) {
                dists[(size_t)dst] = new_dist_sum;
                pq.push({dst, new_dist_sum});
            }
        }
    }

    return dists;
}

inline std::vector<int64_t> dijkstra(const weighted_adjacent_graph &graph, const int32_t start) {
    int32_t starts[1] = {start};
    return dijkstra(graph, starts);
}

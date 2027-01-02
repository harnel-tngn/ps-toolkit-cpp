#pragma once

#include <cassert>
#include <cstddef>
#include <cstdint>
#include <deque>
#include <span>
#include <vector>

#include "library/graphs/graphs/weighted_adjacent_graph.hpp"

// note: distance is -1 when unreachable
inline std::vector<int64_t> zero_one_bfs(const weighted_adjacent_graph &graph, const std::span<const int32_t> starts) {
    struct bfs_elem {
        int32_t node;
        int64_t dist;
    };

    size_t n = (size_t)graph.size();
    std::vector<int64_t> dists(n, -1);

    std::deque<bfs_elem> deque;
    for (auto start : starts) {
        if (dists[(size_t)start] == -1) {
            deque.push_back({start, 0});
            dists[(size_t)start] = 0;
        }
    }

    while (!deque.empty()) {
        auto [curr, dist_sum] = deque.front();
        deque.pop_front();

        if (dists[(size_t)curr] != dist_sum)
            continue;

        for (auto [dst, dist] : graph.adjacent(curr)) {
            assert(dist == 0 || dist == 1);
            auto new_dist_sum = dist_sum + dist;
            if (dists[(size_t)dst] == -1 || new_dist_sum < dists[(size_t)dst]) {
                dists[(size_t)dst] = new_dist_sum;
                if (dist == 0)
                    deque.push_front({dst, new_dist_sum});
                else
                    deque.push_back({dst, new_dist_sum});
            }
        }
    }

    return dists;
}

inline std::vector<int64_t> zero_one_bfs(const weighted_adjacent_graph &graph, const int32_t start) {
    int32_t starts[1] = {start};
    return zero_one_bfs(graph, starts);
}

#pragma once

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <stack>
#include <vector>

#include "library/graphs/adjacent_graph.hpp"

// note: scc indices are topologically sorted; for every edge u -> v, scc_indices[u] < scc_indices[v]
inline auto get_scc_indices(const adjacent_graph &graph) {
    struct tarjan_info {
        bool visited;
        bool in_stack;
        int32_t relabel;
        int32_t reachable_min;
        int32_t scc_index;
    };

    std::vector<tarjan_info> tarjan_info_list((size_t)graph.size());
    std::stack<int32_t> vis_stack;
    auto relabel_counter = 0;
    auto scc_counter = 0;

    const auto tarjan = [&](this auto &&self, int32_t curr) -> void {
        vis_stack.push(curr);
        auto &curr_info = tarjan_info_list[(size_t)curr];
        curr_info.visited = true;
        curr_info.in_stack = true;
        curr_info.relabel = relabel_counter++;
        curr_info.reachable_min = curr_info.relabel;

        for (auto next : graph.adjacent(curr)) {
            auto &next_info = tarjan_info_list[(size_t)next];

            if (!next_info.visited) {
                // Forward edge
                self(next);
                curr_info.reachable_min = std::min(curr_info.reachable_min, next_info.reachable_min);
            } else if (next_info.in_stack) {
                curr_info.reachable_min = std::min(curr_info.reachable_min, next_info.reachable_min);
            }
        }

        if (curr_info.relabel == curr_info.reachable_min) {
            while (true) {
                auto top = vis_stack.top();
                auto &top_info = tarjan_info_list[(size_t)top];
                top_info.in_stack = false;
                top_info.scc_index = scc_counter;

                vis_stack.pop();
                if (top == curr)
                    break;
            }

            scc_counter++;
        }
    };

    for (auto idx = 0; idx < graph.size(); idx++) {
        if (!tarjan_info_list[(size_t)idx].visited)
            tarjan(idx);
    }

    std::vector<int32_t> scc_indices((size_t)graph.size());
    for (auto idx = 0; idx < graph.size(); idx++)
        scc_indices[(size_t)idx] = scc_counter - 1 - tarjan_info_list[(size_t)idx].scc_index;

    struct {
        std::vector<int32_t> scc_indices;
        int32_t scc_count;
    } retval{scc_indices, scc_counter};
    return retval;
}

inline adjacent_graph get_scc_dag(const adjacent_graph &graph, const std::vector<int32_t> &scc_indices,
                                  const int32_t scc_count) {
    adjacent_graph dag(scc_count);
    std::vector<std::vector<int32_t>> scc_grouped((size_t)scc_count);
    std::vector<bool> inserted((size_t)scc_count);

    for (auto src = 0; src < graph.size(); src++)
        scc_grouped[(size_t)scc_indices[(size_t)src]].push_back(src);

    for (auto scc_src = 0; scc_src < scc_count; scc_src++) {
        for (auto src : scc_grouped[(size_t)scc_src])
            for (auto dst : graph.adjacent(src)) {
                auto &scc_dst = scc_indices[(size_t)dst];
                if (scc_src != scc_dst && !inserted[(size_t)scc_dst]) {
                    inserted[(size_t)scc_dst] = true;
                    dag.push(scc_src, scc_dst);
                }
            }

        for (auto dst : dag.adjacent(scc_src))
            inserted[(size_t)dst] = false;
    }

    return dag;
}

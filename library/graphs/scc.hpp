#pragma once

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <stack>
#include <vector>

#include "library/graphs/adjacent_graph.hpp"

inline std::vector<int32_t> get_scc_indices(const adjacent_graph &graph) {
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
        scc_indices[(size_t)idx] = tarjan_info_list[(size_t)idx].scc_index;

    return scc_indices;
}

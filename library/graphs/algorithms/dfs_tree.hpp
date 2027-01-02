#pragma once

#include <cassert>
#include <cstddef>
#include <cstdint>
#include <span>
#include <utility>
#include <vector>

#include "library/graphs/edges/weighted_edge.hpp"
#include "library/graphs/graphs/weighted_adjacent_graph.hpp"
#include "library/graphs/graphs/weighted_tree.hpp"

struct dfs_tree {
  private:
    weighted_tree _tree;
    std::vector<int32_t> _depth;
    std::vector<std::vector<weighted_edge>> _backward_upside;
    std::vector<std::vector<weighted_edge>> _backward_self;
    std::vector<std::vector<weighted_edge>> _backward_downside;

    explicit dfs_tree(weighted_tree &&tree,
        std::vector<int32_t> &&depth,
        std::vector<std::vector<weighted_edge>> &&backward_upside,
        std::vector<std::vector<weighted_edge>> &&backward_self,
        std::vector<std::vector<weighted_edge>> &&backward_downside)
        : _tree(std::move(tree)), _depth(std::move(depth)), _backward_upside(std::move(backward_upside)),
          _backward_self(std::move(backward_self)), _backward_downside(std::move(backward_downside)) {
    }

  public:
    const weighted_tree &get_tree() const {
        return _tree;
    }
    int32_t get_depth(int32_t node) const {
        assert(0 <= node && node < _tree.node_count());
        return _depth[(size_t)node];
    }
    std::span<const weighted_edge> get_backward_edge_upside(int32_t node) const {
        assert(0 <= node && node < _tree.node_count());
        return _backward_upside[(size_t)node];
    }
    std::span<const weighted_edge> get_backward_edge_self(int32_t node) const {
        assert(0 <= node && node < _tree.node_count());
        return _backward_self[(size_t)node];
    }
    std::span<const weighted_edge> get_backward_edge_downside(int32_t node) const {
        assert(0 <= node && node < _tree.node_count());
        return _backward_downside[(size_t)node];
    }

    static dfs_tree from_graph(const weighted_adjacent_graph &graph) {
        weighted_adjacent_graph dfs_tree_graph(graph.size());
        std::vector<std::vector<weighted_edge>> backward_upside((size_t)graph.size());
        std::vector<std::vector<weighted_edge>> backward_self((size_t)graph.size());
        std::vector<std::vector<weighted_edge>> backward_downside((size_t)graph.size());
        std::vector<int32_t> depth((size_t)graph.size(), -1);

        const auto dfs = [&](this auto &&self, int32_t curr, int32_t curr_depth, int32_t from, int64_t weight) -> void {
            depth[(size_t)curr] = curr_depth;
            auto skip_count = 0;
            for (auto e : graph.adjacent(curr)) {
                if (e.dst == from && e.weight == weight && skip_count == 0) {
                    skip_count++;
                    continue;
                }

                if (depth[(size_t)e.dst] >= 0) {
                    if (depth[(size_t)e.dst] < curr_depth)
                        backward_upside[(size_t)curr].push_back(e);
                    else if (depth[(size_t)e.dst] > curr_depth)
                        backward_downside[(size_t)curr].push_back(e);
                    else
                        backward_self[(size_t)curr].push_back(e);
                } else {
                    dfs_tree_graph.push(curr, e.dst, e.weight);
                    dfs_tree_graph.push(e.dst, curr, e.weight);
                    self(e.dst, curr_depth + 1, curr, e.weight);
                }
            }
        };

        for (size_t idx = 0; idx < (size_t)graph.size(); idx++) {
            if (depth[idx] < 0)
                dfs((int32_t)idx, 0, -1, 0);
        }

        auto tree = weighted_tree::from_graph(dfs_tree_graph);
        return dfs_tree(std::move(tree),
            std::move(depth),
            std::move(backward_upside),
            std::move(backward_self),
            std::move(backward_downside));
    }
};

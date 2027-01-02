#pragma once

#include <algorithm>
#include <cassert>
#include <concepts>
#include <cstddef>
#include <cstdint>
#include <queue>
#include <ranges>
#include <span>
#include <vector>

#include "library/graphs/edges/weighted_edge.hpp"
#include "library/graphs/graphs/adjacent_graph.hpp"
#include "library/graphs/graphs/weighted_adjacent_graph.hpp"

struct weighted_tree {
  public:
    constexpr static int32_t EMPTY_NODE = -1;

  private:
    std::vector<int32_t> _roots;
    std::vector<int32_t> _tree_index;
    std::vector<weighted_edge> _parents;
    std::vector<std::vector<weighted_edge>> _children;
    mutable std::vector<int32_t> _topo;

    explicit weighted_tree(int32_t size) : _tree_index((size_t)size), _parents((size_t)size), _children((size_t)size) {
    }

    void _ensure_topo() const {
        if (_topo.size() != 0)
            return;

        std::queue<int32_t> q;
        for (auto root : _roots)
            q.push(root);

        while (!q.empty()) {
            auto curr = q.front();
            q.pop();
            _topo.push_back(curr);
            for (auto next : get_children(curr))
                q.push(next.dst);
        }
    }

  public:
    bool is_root(int32_t node) const {
        assert(0 <= node && node < node_count());
        return _parents[(size_t)node].dst == EMPTY_NODE;
    }
    bool is_leaf(int32_t node) const {
        assert(0 <= node && node < node_count());
        return get_children(node).size() == 0;
    }
    int32_t tree_index(int32_t node) const {
        assert(0 <= node && node < node_count());
        return _tree_index[(size_t)node];
    }
    weighted_edge get_parent(int32_t node) const {
        assert(0 <= node && node < node_count() && !is_root(node));
        return _parents[(size_t)node];
    }
    std::span<const int32_t> get_roots() const {
        return _roots;
    }
    std::span<const weighted_edge> get_children(int32_t node) const {
        assert(0 <= node && node < node_count());
        return _children[(size_t)node];
    }

    std::vector<int64_t> get_eccentric_info() const {
        struct dp_info {
            int64_t dist_first;
            int64_t dist_second;
            int64_t dist_up;
            int32_t dist_first_child;
        };
        std::vector<dp_info> dp((size_t)node_count());

        dp_bottom_up([&](const auto &curr) {
            auto &dp_curr = dp[(size_t)curr];
            for (auto [child, dist] : get_children(curr)) {
                const auto &dp_child = dp[(size_t)child];
                auto new_dist_first = dist + dp_child.dist_first;
                if (new_dist_first > dp_curr.dist_first) {
                    dp_curr.dist_second = dp_curr.dist_first;
                    dp_curr.dist_first = new_dist_first;
                    dp_curr.dist_first_child = child;
                } else if (new_dist_first > dp_curr.dist_second) {
                    dp_curr.dist_second = new_dist_first;
                }
            }
        });
        dp_top_down([&](const auto &curr) {
            if (is_root(curr))
                return;

            const auto &[parent, parent_weight] = get_parent(curr);
            auto &dp_curr = dp[(size_t)curr];
            const auto &dp_parent = dp[(size_t)parent];

            if (dp_parent.dist_first_child != curr)
                dp_curr.dist_up = parent_weight + std::max(dp_parent.dist_first, dp_parent.dist_up);
            else
                dp_curr.dist_up = parent_weight + std::max(dp_parent.dist_second, dp_parent.dist_up);
        });

        std::vector<int64_t> ecc((size_t)node_count());
        for (const auto &[idx, info] : dp | std::views::enumerate)
            ecc[(size_t)idx] = std::max(info.dist_first, std::max(info.dist_second, info.dist_up));

        return ecc;
    }

    template <std::invocable<int32_t> T> void dp_top_down(T f) const {
        _ensure_topo();
        for (auto x : _topo)
            f(x);
    }
    template <std::invocable<int32_t> T> void dp_bottom_up(T f) const {
        _ensure_topo();
        for (auto x : _topo | std::views::reverse)
            f(x);
    }

    void set_root(int32_t root_after) {
        _topo.clear();

        std::vector<int32_t> path;
        auto curr = root_after;
        while (!is_root(curr)) {
            path.push_back(curr);
            curr = _parents[(size_t)curr].dst;
        }
        auto root_before = curr;

        for (auto child : path | std::views::reverse) {
            auto [parent, weight] = _parents[(size_t)child];
            _children[(size_t)child].push_back({parent, weight});
            std::erase_if(_children[(size_t)parent], [&](const auto &e) { return e.dst == child; });
            _parents[(size_t)parent] = {child, weight};
        }

        _parents[(size_t)root_after] = {EMPTY_NODE, 0};
        _roots[(size_t)_tree_index[(size_t)root_before]] = root_after;
    }

    int32_t tree_count() const {
        return (int32_t)_roots.size();
    }
    int32_t node_count() const {
        return (int32_t)_parents.size();
    }

    static weighted_tree from_graph(const adjacent_graph &graph) {
        std::vector<bool> in_queue((size_t)graph.size());
        std::queue<int32_t> queue;
        weighted_tree t((int32_t)graph.size());

        auto tree_counter = 0;
        for (auto root = 0; root < graph.size(); root++) {
            if (in_queue[(size_t)root])
                continue;

            in_queue[(size_t)root] = true;
            queue.push(root);
            t._roots.push_back(root);
            t._parents[(size_t)root] = {EMPTY_NODE, 1};
            t._tree_index[(size_t)root] = tree_counter;

            while (!queue.empty()) {
                auto curr = queue.front();
                queue.pop();
                for (auto next : graph.adjacent(curr))
                    if (!in_queue[(size_t)next]) {
                        in_queue[(size_t)next] = true;
                        queue.push(next);
                        t._parents[(size_t)next] = {curr, 1};
                        t._tree_index[(size_t)next] = tree_counter;
                        t._children[(size_t)curr].push_back({next, 1});
                    }
            }

            tree_counter++;
        }

        return t;
    }
    static weighted_tree from_graph(const weighted_adjacent_graph &graph) {
        std::vector<bool> in_queue((size_t)graph.size());
        std::queue<int32_t> queue;
        weighted_tree t((int32_t)graph.size());

        auto tree_counter = 0;
        for (auto root = 0; root < graph.size(); root++) {
            if (in_queue[(size_t)root])
                continue;

            in_queue[(size_t)root] = true;
            queue.push(root);
            t._roots.push_back(root);
            t._parents[(size_t)root] = {EMPTY_NODE, 0};
            t._tree_index[(size_t)root] = tree_counter;

            while (!queue.empty()) {
                auto curr = queue.front();
                queue.pop();
                for (auto [next, weight] : graph.adjacent(curr))
                    if (!in_queue[(size_t)next]) {
                        in_queue[(size_t)next] = true;
                        queue.push(next);
                        t._parents[(size_t)next] = {curr, weight};
                        t._tree_index[(size_t)next] = tree_counter;
                        t._children[(size_t)curr].push_back({next, weight});
                    }
            }

            tree_counter++;
        }

        return t;
    }

    static weighted_tree from_parents(std::span<const int32_t> parents) {
        weighted_tree t((int32_t)parents.size());
        auto tree_counter = 0;

        for (auto curr = 0; curr < t.node_count(); curr++) {
            const auto &curr_parent = parents[(size_t)curr];
            t._parents[(size_t)curr] = {curr_parent, 1};

            if (curr_parent == EMPTY_NODE) {
                t._roots.push_back(curr);
                t._tree_index[(size_t)curr] = tree_counter++;
            } else {
                t._children[(size_t)curr_parent].push_back({curr, 1});
            }
        }

        t.dp_top_down([&](const auto &x) {
            if (t.is_root(x))
                return;
            t._tree_index[(size_t)x] = t._tree_index[(size_t)t._parents[(size_t)x].dst];
        });

        return t;
    }
};

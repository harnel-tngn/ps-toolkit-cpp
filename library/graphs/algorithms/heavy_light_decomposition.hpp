#pragma once

#include <cassert>
#include <cstddef>
#include <cstdint>
#include <ranges>
#include <utility>
#include <vector>

#include "library/graphs/graphs/weighted_tree.hpp"

struct hld_chain_slice {
    int32_t dfs_index_st_incl;
    int32_t dfs_index_ed_excl;
    bool is_reversed;
};

struct heavy_light_decomposition {
  private:
    struct element {
        int32_t subtree_size;
        int32_t dfs_index;
        int32_t chain_root;
        int32_t depth;
    };

    const weighted_tree &_tree;
    std::vector<element> _info;
    std::vector<int32_t> _dfs_index_to_node_index;

    explicit heavy_light_decomposition(
        const weighted_tree &tree, std::vector<element> &&info, std::vector<int32_t> &&dfs_index_to_node_index)
        : _tree(tree), _info(std::move(info)), _dfs_index_to_node_index(std::move(dfs_index_to_node_index)) {
    }

  public:
    const element &get_info(int32_t curr) const {
        assert(0 <= curr && curr < size());
        return _info[(size_t)curr];
    }

    int32_t kth_ancestor(int32_t node, int32_t move) const {
        assert(0 <= node && node < size());
        assert(0 <= move && move <= _info[(size_t)node].depth);

        while (true) {
            const auto &info_node = _info[(size_t)node];
            assert(info_node.depth >= move);

            const auto &info_root = _info[(size_t)info_node.chain_root];
            auto dist = info_node.depth - info_root.depth;
            if (move <= dist) {
                return _dfs_index_to_node_index[(size_t)(info_node.dfs_index - move)];
            } else {
                move -= dist + 1;
                node = _tree.get_parent(info_node.chain_root).dst;
            }
        };
    }

    int32_t get_lca(int32_t src, int32_t dst) const {
        assert(0 <= src && src < size());
        assert(0 <= dst && dst < size());
        assert(_tree.tree_index(src) == _tree.tree_index(dst));

        while (true) {
            auto src_info = _info[(size_t)src];
            auto dst_info = _info[(size_t)dst];

            if (src_info.chain_root == dst_info.chain_root) {
                return (src_info.depth < dst_info.depth) ? src : dst;
            } else {
                auto src_root_depth = _info[(size_t)src_info.chain_root].depth;
                auto dst_root_depth = _info[(size_t)dst_info.chain_root].depth;
                if (src_root_depth > dst_root_depth)
                    src = _tree.get_parent(src_info.chain_root).dst;
                else
                    dst = _tree.get_parent(dst_info.chain_root).dst;
            }
        }
    }

    std::vector<hld_chain_slice> get_path(int32_t src, int32_t dst, bool except_lca) const {
        assert(0 <= src && src < size());
        assert(0 <= dst && dst < size());
        assert(_tree.tree_index(src) == _tree.tree_index(dst));

        std::vector<hld_chain_slice> path_left;
        std::vector<hld_chain_slice> path_right;

        while (true) {
            auto src_info = _info[(size_t)src];
            auto dst_info = _info[(size_t)dst];

            if (src_info.chain_root == dst_info.chain_root) {
                if (except_lca && src == dst)
                    break;

                auto offset = except_lca ? 1 : 0;
                if (src_info.depth < dst_info.depth)
                    path_left.push_back({src_info.dfs_index + offset, dst_info.dfs_index + 1, false});
                else
                    path_left.push_back({dst_info.dfs_index + offset, src_info.dfs_index + 1, true});
                break;
            } else {
                auto src_root_info = _info[(size_t)src_info.chain_root];
                auto dst_root_info = _info[(size_t)dst_info.chain_root];
                if (src_root_info.depth > dst_root_info.depth) {
                    path_left.push_back({src_root_info.dfs_index, src_info.dfs_index + 1, true});
                    src = _tree.get_parent(src_info.chain_root).dst;
                } else {
                    path_right.push_back({dst_root_info.dfs_index, dst_info.dfs_index + 1, false});
                    dst = _tree.get_parent(dst_info.chain_root).dst;
                }
            }
        }

        for (auto x : path_right | std::views::reverse)
            path_left.push_back(x);

        return path_left;
    }

    hld_chain_slice get_subtree(int32_t node) const {
        assert(0 <= node && node < size());
        auto node_info = _info[(size_t)node];
        return {node_info.dfs_index, node_info.dfs_index + node_info.subtree_size, false};
    }
    bool is_ancestor(int32_t ancestor, int32_t child) const {
        assert(0 <= ancestor && ancestor < size());
        assert(0 <= child && child < size());
        auto ancestor_info = _info[(size_t)ancestor];
        auto child_info = _info[(size_t)child];
        return ancestor_info.dfs_index <= child_info.dfs_index
               && child_info.dfs_index < ancestor_info.dfs_index + ancestor_info.subtree_size;
    }

    int32_t size() const {
        return (int32_t)_info.size();
    }

    static heavy_light_decomposition from_tree(const weighted_tree &&tree) = delete;
    static heavy_light_decomposition from_tree(const weighted_tree &tree) {
        std::vector<element> info((size_t)tree.node_count());
        std::vector<int32_t> heavy((size_t)tree.node_count(), -1);

        tree.dp_bottom_up([&](const int32_t &curr) {
            auto &curr_info = info[(size_t)curr];
            auto &curr_heavy = heavy[(size_t)curr];
            curr_info.subtree_size = 1;

            for (auto [child, _] : tree.get_children(curr)) {
                const auto &child_info = info[(size_t)child];
                curr_info.subtree_size += child_info.subtree_size;

                if (curr_heavy == -1 || info[(size_t)curr_heavy].subtree_size < info[(size_t)child].subtree_size)
                    curr_heavy = child;
            }
        });

        auto dfs_counter = 0;
        std::vector<int32_t> dfs_index_to_node_index((size_t)tree.node_count());
        const auto dfs = [&](this auto &&self, int32_t curr, int32_t depth) -> void {
            auto &curr_info = info[(size_t)curr];
            const auto &curr_heavy = heavy[(size_t)curr];
            curr_info.depth = depth;
            curr_info.dfs_index = dfs_counter++;
            dfs_index_to_node_index[(size_t)curr_info.dfs_index] = curr;

            if (curr_heavy >= 0) {
                info[(size_t)curr_heavy].chain_root = curr_info.chain_root;
                self(curr_heavy, depth + 1);
            }

            for (auto [child, _] : tree.get_children(curr)) {
                if (child == curr_heavy)
                    continue;

                info[(size_t)child].chain_root = child;
                self(child, depth + 1);
            }
        };

        for (auto root : tree.get_roots()) {
            info[(size_t)root].chain_root = root;
            dfs(root, 0);
        }

        return heavy_light_decomposition(tree, std::move(info), std::move(dfs_index_to_node_index));
    }
};

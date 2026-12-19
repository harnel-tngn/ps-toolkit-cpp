#pragma once

#include <array>
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <limits>

#include "library/container/block_vector.hpp"
#include "library/op/commutative.hpp"
#include "library/op/monoid_like.hpp"

template <monoid_like TOp> struct dynamic_segtree {
    using element_type = TOp::element_type;

  private:
    static constexpr uint32_t NODE_EMPTY = std::numeric_limits<uint32_t>::max();
    static constexpr uint32_t ROOT_NODE_INDEX = 0;
    struct node {
        TOp::element_type element;
        uint32_t left;
        uint32_t right;
    };

    const int64_t _bias;
    const int64_t _size;
    block_vector<node, 512> _tree;

    template <bool IS_LEFT>
    [[gnu::always_inline]]
    void _ensure_child_exist(size_t index) {
        auto &curr = _tree[index];
        if (IS_LEFT && curr.left == NODE_EMPTY) {
            curr.left = _tree.size();
            _tree.push_back({TOp::identity(), NODE_EMPTY, NODE_EMPTY});
        } else if (!IS_LEFT && curr.right == NODE_EMPTY) {
            curr.right = _tree.size();
            _tree.push_back({TOp::identity(), NODE_EMPTY, NODE_EMPTY});
        }
    }

  public:
    explicit dynamic_segtree(int64_t min_incl, int64_t max_excl) : _bias(-min_incl), _size(max_excl - min_incl) {
        assert(min_incl <= max_excl);
        _tree.push_back({TOp::identity(), NODE_EMPTY, NODE_EMPTY});
    }
    void clear() {
        _tree.clear();
        _tree.push_back({TOp::identity(), NODE_EMPTY, NODE_EMPTY});
    }

    // tree[idx] = val
    void set_point(int64_t idx, element_type val) {
        idx += _bias;
        assert(0 <= idx && idx < _size);

        std::array<size_t, 64> path; // NOLINT(cppcoreguidelines-pro-type-member-init)

        int64_t lo = 0;
        int64_t hi = _size;
        auto curr_node_index = ROOT_NODE_INDEX;
        auto depth = 0;
        while (lo + 1 < hi) {
            path[(size_t)depth] = curr_node_index;
            depth++;
            auto mid = (lo + hi) / 2;
            if (idx < mid) {
                hi = mid;
                _ensure_child_exist<true>(curr_node_index);
                curr_node_index = _tree[curr_node_index].left;
            } else {
                lo = mid;
                _ensure_child_exist<false>(curr_node_index);
                curr_node_index = _tree[curr_node_index].right;
            }
        }

        _tree[curr_node_index].element = val;
        while (depth-- > 0) {
            auto &node = _tree[path[(size_t)depth]];
            auto left = node.left == NODE_EMPTY ? TOp::identity() : _tree[node.left].element;
            auto right = node.right == NODE_EMPTY ? TOp::identity() : _tree[node.right].element;
            node.element = TOp::op(left, right);
        }
    }

    void op_point(int64_t idx, element_type val) requires(commutative<TOp>) {
        idx += _bias;
        assert(0 <= idx && idx < _size);

        int64_t lo = 0;
        int64_t hi = _size;
        auto curr_node_index = ROOT_NODE_INDEX;
        while (lo + 1 < hi) {
            _tree[curr_node_index].element = TOp::op(_tree[curr_node_index].element, val);
            auto mid = (lo + hi) / 2;
            if (idx < mid) {
                hi = mid;
                _ensure_child_exist<true>(curr_node_index);
                curr_node_index = _tree[curr_node_index].left;
            } else {
                lo = mid;
                _ensure_child_exist<false>(curr_node_index);
                curr_node_index = _tree[curr_node_index].right;
            }
        }

        _tree[curr_node_index].element = TOp::op(_tree[curr_node_index].element, val);
    }

    element_type query_point(int64_t idx) const {
        return query_range(idx, idx + 1);
    }
    element_type query_range(int64_t st_incl, int64_t ed_excl) const {
        st_incl += _bias;
        ed_excl += _bias;
        assert(0 <= st_incl && st_incl <= ed_excl && ed_excl <= _size);

        const auto range = [&, &_tree = _tree](this auto &&self, int64_t node_st_incl, int64_t node_ed_excl,
                                               size_t node_index) -> element_type {
            auto &node = _tree[node_index];
            if (node_ed_excl <= st_incl || ed_excl <= node_st_incl)
                return TOp::identity();
            if (st_incl <= node_st_incl && node_ed_excl <= ed_excl)
                return node.element;

            auto node_mid = (node_st_incl + node_ed_excl) / 2;
            auto need_left = node.left != NODE_EMPTY;
            auto need_right = node.right != NODE_EMPTY;
            auto left = need_left ? self(node_st_incl, node_mid, node.left) : TOp::identity();
            auto right = need_right ? self(node_mid, node_ed_excl, node.right) : TOp::identity();
            return TOp::op(left, right);
        };

        return range(0, _size, ROOT_NODE_INDEX);
    }

    int64_t size() const {
        return _size;
    }
};

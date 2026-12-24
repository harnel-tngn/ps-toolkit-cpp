#pragma once

#include <algorithm>
#include <bit>
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <span>
#include <vector>

#include "library/op/lazyseg_op.hpp"

template <lazyseg_op TOp> struct lazy_segtree {
    using element_type = TOp::element_type;
    using tag_type = TOp::tag_type;

  private:
    const size_t _leaf_mask;
    const size_t _size;

    struct tree_node {
        element_type element;
        tag_type tag;
    };
    std::vector<tree_node> _tree;

    void _fill_out_of_border() {
        std::fill(_tree.begin() + (int64_t)(_leaf_mask + _size),
            _tree.end(),
            tree_node{TOp::element_identity(), TOp::tag_identity()});
    }

    bool _is_leaf(int32_t node_idx) {
        return node_idx >= (int32_t)_leaf_mask;
    }

    void _push_tag(int32_t node_idx, int32_t node_st_incl, int32_t node_ed_excl) {
        tree_node &node = _tree[(size_t)node_idx];
        if (node.tag == TOp::tag_identity())
            return;

        node.element = TOp::apply_tag(node_st_incl, node_ed_excl, node.element, node.tag);
        if (!_is_leaf(node_idx)) {
            tree_node &left = _tree[(size_t)(2 * node_idx)];
            tree_node &right = _tree[(size_t)(2 * node_idx + 1)];

            left.tag = TOp::merge_tag(left.tag, node.tag);
            right.tag = TOp::merge_tag(right.tag, node.tag);
        }

        node.tag = TOp::tag_identity();
    }

  public:
    explicit lazy_segtree(int32_t size)
        : _leaf_mask(std::bit_ceil((uint32_t)size)), _size((size_t)size), _tree(2 * _leaf_mask) {
        _fill_out_of_border();
        clear();
    }
    explicit lazy_segtree(int32_t size, element_type elem)
        : _leaf_mask(std::bit_ceil((uint32_t)size)), _size((size_t)size), _tree(2 * _leaf_mask) {
        _fill_out_of_border();
        clear(elem);
    }
    explicit lazy_segtree(int32_t size, std::span<const element_type> arr)
        : _leaf_mask(std::bit_ceil((uint32_t)size)), _size((size_t)size), _tree(2 * _leaf_mask) {
        _fill_out_of_border();
        clear(arr);
    }

    void clear() {
        std::fill(_tree.begin() + 1, _tree.end(), tree_node{TOp::element_identity(), TOp::tag_identity()});
    }
    void clear(element_type elem) {
        std::fill(_tree.begin() + (int64_t)(_leaf_mask),
            _tree.begin() + (int64_t)(_leaf_mask + _size),
            tree_node{elem, TOp::tag_identity()});

        for (auto idx = _leaf_mask - 1; idx > 0; idx--) {
            _tree[idx] =
                tree_node{TOp::merge_element(_tree[idx * 2].element, _tree[idx * 2 + 1].element), TOp::tag_identity()};
        }
    }
    void clear(std::span<const element_type> arr) {
        assert(arr.size() <= _size);
        for (size_t idx = 0; idx < arr.size(); idx++)
            _tree[_leaf_mask | idx] = tree_node{arr[idx], TOp::tag_identity()};

        std::fill(_tree.begin() + (int64_t)(_leaf_mask + arr.size()),
            _tree.end(),
            tree_node{TOp::element_identity(), TOp::tag_identity()});

        for (auto idx = _leaf_mask - 1; idx > 0; idx--) {
            _tree[idx] =
                tree_node{TOp::merge_element(_tree[idx * 2].element, _tree[idx * 2 + 1].element), TOp::tag_identity()};
        }
    }

    void range_update(int32_t st_incl, int32_t ed_excl, const tag_type &tag) {
        assert(0 <= st_incl && st_incl <= ed_excl && ed_excl <= (int32_t)_size);
        if (st_incl == ed_excl)
            return;

        [&, seg = this](this auto &&self, int32_t node_idx, int32_t node_st_incl, int32_t node_ed_excl) -> void {
            tree_node &node = seg->_tree[(size_t)node_idx];
            if (st_incl <= node_st_incl && node_ed_excl <= ed_excl) {
                node.tag = TOp::merge_tag(node.tag, tag);
                return;
            }

            seg->_push_tag(node_idx, node_st_incl, node_ed_excl);

            auto node_mid = (node_st_incl + node_ed_excl) / 2;
            auto need_left = st_incl < node_mid;
            auto need_right = node_mid < ed_excl;
            if (need_left)
                self(2 * node_idx, node_st_incl, node_mid);
            if (need_right)
                self(2 * node_idx + 1, node_mid, node_ed_excl);

            if (!seg->_is_leaf(node_idx)) {
                seg->_push_tag(2 * node_idx, node_st_incl, node_mid);
                seg->_push_tag(2 * node_idx + 1, node_mid, node_ed_excl);
                node.element = TOp::merge_element(
                    seg->_tree[(size_t)(2 * node_idx)].element, seg->_tree[(size_t)(2 * node_idx) + 1].element);
            }
        }(1, 0, (int32_t)_leaf_mask);
    }

    element_type range_query(int32_t st_incl, int32_t ed_excl) {
        assert(0 <= st_incl && st_incl <= ed_excl && ed_excl <= (int32_t)_size);
        if (st_incl == ed_excl)
            return TOp::element_identity();

        return [&, seg = this](
                   this auto &&self, int32_t node_idx, int32_t node_st_incl, int32_t node_ed_excl) -> element_type {
            seg->_push_tag(node_idx, node_st_incl, node_ed_excl);

            tree_node &node = seg->_tree[(size_t)node_idx];
            if (st_incl <= node_st_incl && node_ed_excl <= ed_excl)
                return node.element;

            auto node_mid = (node_st_incl + node_ed_excl) / 2;
            auto need_left = st_incl < node_mid;
            auto need_right = node_mid < ed_excl;
            auto left = need_left ? self(2 * node_idx, node_st_incl, node_mid) : TOp::element_identity();
            auto right = need_right ? self(2 * node_idx + 1, node_mid, node_ed_excl) : TOp::element_identity();
            return TOp::merge_element(left, right);
        }(1, 0, (int32_t)_leaf_mask);
    }

    int32_t size() const {
        return (int32_t)_size;
    }
};

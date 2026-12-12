#pragma once

#include <algorithm>
#include <bit>
#include <cassert>
#include <cstdint>
#include <span>
#include <vector>

#include "library/op/monoid_like.hpp"

template <int32_t N, monoid_like TOp> struct segtree {
    using element_type = TOp::element_type;

  private:
    static constexpr int32_t _leaf_mask = std::bit_ceil((uint32_t)N);
    std::vector<element_type> _tree;

  public:
    segtree() : _tree(2 * _leaf_mask) {
        fill_out_of_border();
        clear();
    }
    explicit segtree(element_type elem) : _tree(2 * _leaf_mask) {
        fill_out_of_border();
        clear(elem);
    }
    explicit segtree(std::span<const element_type> arr) : _tree(2 * _leaf_mask) {
        fill_out_of_border();
        clear(arr);
    }

    void fill_out_of_border() {
        std::fill(_tree.begin() + _leaf_mask + N, _tree.end(), TOp::identity());
    }

    void clear() {
        std::fill(_tree.begin(), _tree.end(), TOp::identity());
    }
    void clear(element_type elem) {
        std::fill(_tree.begin() + _leaf_mask, _tree.begin() + _leaf_mask + N, elem);
        for (auto idx = _leaf_mask - 1; idx >= 0; idx--)
            _tree[idx] = TOp::op(_tree[idx * 2], _tree[idx * 2 + 1]);
    }
    void clear(std::span<const element_type> arr) {
        for (auto idx = 0; idx < N; idx++) {
            if (idx < (int)arr.size())
                _tree[_leaf_mask | idx] = arr[idx];
            else
                _tree[_leaf_mask | idx] = TOp::identity();
        }

        for (auto idx = _leaf_mask - 1; idx >= 1; idx--)
            _tree[idx] = TOp::op(_tree[idx * 2], _tree[idx * 2 + 1]);
    }

    void set_point(int32_t idx, element_type val) {
        assert(0 <= idx && idx < N);

        auto last = _leaf_mask | idx;
        _tree[last] = val;
        auto curr = last / 2;

        while (curr != 0) {
            element_type newval;
            if (last % 2 == 0)
                newval = TOp::op(val, _tree[last ^ 1]);
            else
                newval = TOp::op(_tree[last ^ 1], val);

            _tree[curr] = newval;
            last = curr;
            val = newval;
            curr /= 2;
        }
    }

    element_type query_point(int idx) {
        assert(0 <= idx && idx < N);
        return _tree[_leaf_mask | idx];
    }
    element_type query_range(int stIncl, int edExcl) {
        assert(0 <= stIncl && stIncl < N);
        assert(0 <= edExcl && edExcl <= N);
        assert(stIncl <= edExcl);

        if (stIncl == edExcl)
            return TOp::identity();
        if (stIncl + 1 == edExcl)
            return query_point(stIncl);

        element_type agg_left = TOp::identity();
        element_type agg_right = TOp::identity();

        auto left = _leaf_mask | stIncl;
        auto right = _leaf_mask | (edExcl - 1);

        while (left <= right) {
            if ((left & 1) == 1)
                agg_left = TOp::op(agg_left, _tree[left++]);
            if ((right & 1) == 0)
                agg_right = TOp::op(_tree[right--], agg_right);

            left >>= 1;
            right >>= 1;
        }

        return TOp::op(agg_left, agg_right);
    }

    int32_t size() {
        return N;
    }
};

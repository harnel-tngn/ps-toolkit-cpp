#pragma once

#include <algorithm>
#include <bit>
#include <cassert>
#include <concepts>
#include <cstddef>
#include <cstdint>
#include <span>
#include <vector>

#include "library/op/commutative.hpp"
#include "library/op/group_like.hpp"
#include "library/op/monoid_like.hpp"

template <monoid_like TOp> struct segtree {
    using element_type = TOp::element_type;

  private:
    const size_t _leaf_mask;
    const size_t _size;
    std::vector<element_type> _tree;

    void _fill_out_of_border() {
        std::fill(_tree.begin() + (int64_t)(_leaf_mask + _size), _tree.end(), TOp::identity());
    }

  public:
    explicit segtree(int32_t size)
        : _leaf_mask(std::bit_ceil((uint32_t)size)), _size((size_t)size), _tree(2 * _leaf_mask) {
        _fill_out_of_border();
        clear();
    }
    explicit segtree(int32_t size, element_type elem)
        : _leaf_mask(std::bit_ceil((uint32_t)size)), _size((size_t)size), _tree(2 * _leaf_mask) {
        _fill_out_of_border();
        clear(elem);
    }
    explicit segtree(int32_t size, std::span<const element_type> arr)
        : _leaf_mask(std::bit_ceil((uint32_t)size)), _size((size_t)size), _tree(2 * _leaf_mask) {
        _fill_out_of_border();
        clear(arr);
    }

    void clear() {
        std::fill(_tree.begin() + 1, _tree.end(), TOp::identity());
    }
    void clear(element_type elem) {
        std::fill(_tree.begin() + (int64_t)(_leaf_mask), _tree.begin() + (int64_t)(_leaf_mask + _size), elem);
        for (auto idx = _leaf_mask - 1; idx > 0; idx--)
            _tree[idx] = TOp::op(_tree[idx * 2], _tree[idx * 2 + 1]);
    }
    void clear(std::span<const element_type> arr) {
        assert((int32_t)arr.size() <= _size);
        std::copy(arr.begin(), arr.end(), _tree.begin() + _leaf_mask);
        std::fill(_tree.begin() + (int64_t)(_leaf_mask + arr.size()), _tree.end(), TOp::identity());
        for (auto idx = _leaf_mask - 1; idx > 0; idx--)
            _tree[idx] = TOp::op(_tree[idx * 2], _tree[idx * 2 + 1]);
    }

    // tree[idx] = val
    void set_point(int32_t idx, element_type val) {
        assert(0 <= idx);
        set_point((size_t)idx, val);
    }
    // tree[idx] = val, faster path when TOp is Abelian group
    void set_point(size_t idx, element_type val) requires(commutative<TOp> && group_like<TOp>) {
        assert(idx < _size);
        auto difference = TOp::op(TOp::inv(query_point(idx)), val);
        op_point(idx, difference);
    }
    // tree[idx] = val
    void set_point(size_t idx, element_type val) {
        assert(idx < _size);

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

    // faster path of tree[idx] = seg[idx] op val
    void op_point(int32_t idx, element_type val) requires(commutative<TOp>) {
        assert(0 <= idx);
        op_point((size_t)idx, val);
    }
    void op_point(size_t idx, element_type val) requires(commutative<TOp>) {
        assert(idx < _size);

        auto curr = _leaf_mask | idx;
        while (curr != 0) {
            _tree[curr] = TOp::op(_tree[curr], val);
            curr /= 2;
        }
    }

    element_type query_point(int32_t idx) const {
        assert(0 <= idx);
        return query_point((size_t)idx);
    }
    element_type query_point(size_t idx) const {
        assert(idx < _size);
        return _tree[_leaf_mask | idx];
    }

    element_type query_range(int32_t st_incl, int32_t ed_excl) const {
        assert(0 <= st_incl && 0 <= ed_excl);
        return query_range((size_t)st_incl, (size_t)ed_excl);
    }
    element_type query_range(size_t st_incl, size_t ed_excl) const {
        assert(st_incl <= ed_excl && ed_excl <= _size);

        if (st_incl == ed_excl)
            return TOp::identity();
        if (st_incl + 1 == ed_excl)
            return query_point(st_incl);

        element_type agg_left = TOp::identity();
        element_type agg_right = TOp::identity();

        auto left = _leaf_mask | st_incl;
        auto right = _leaf_mask | (ed_excl - 1);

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

    // returns rightmost position x, which satisfies pred(query_range(0, x))
    template <std::predicate<const element_type &> F> int32_t max_right(F pred) const {
        assert(pred(TOp::identity()));

        size_t curr = 1;
        if (pred(_tree[(size_t)curr]))
            return (int32_t)_size;

        element_type agg = TOp::identity();
        while (curr < _leaf_mask) {
            const auto &left = _tree[(size_t)(2 * curr)];
            auto agg_right = TOp::op(agg, left);

            if (pred(agg_right)) {
                agg = agg_right;
                curr = 2 * curr + 1;
            } else {
                curr = 2 * curr;
            }
        }

        return (int32_t)(curr ^ _leaf_mask);
    }

    int32_t size() const {
        return _size;
    }
};

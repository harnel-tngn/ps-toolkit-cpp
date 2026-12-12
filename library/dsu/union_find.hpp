#pragma once

#include <algorithm>
#include <cassert>
#include <concepts>
#include <cstddef>
#include <cstdint>
#include <numeric>
#include <tuple>
#include <vector>

#include "library/op/group_like.hpp"

template <group_like TOp = archetype_group_like> struct union_find {
  private:
    using weight_type = typename TOp::element_type;
    constexpr static bool _have_weight = !std::same_as<TOp, archetype_group_like>;

    std::vector<size_t> _root;
    std::vector<int32_t> _size;

    // _weight_diffs[x] = weight of x - weight of _root[x]
    std::vector<weight_type> _weight_diffs;

  public:
    explicit union_find(int32_t n) requires(!_have_weight) : _root((size_t)n), _size((size_t)n) {
        std::iota(_root.begin(), _root.end(), 0);
        std::fill(_size.begin(), _size.end(), 1);
    }
    explicit union_find(int32_t n) requires(_have_weight)
        : _root((size_t)n), _size((size_t)n), _weight_diffs((size_t)n) {
        std::iota(_root.begin(), _root.end(), 0);
        std::fill(_size.begin(), _size.end(), 1);
        std::fill(_weight_diffs.begin(), _weight_diffs.end(), TOp::identity());
    }

    bool is_root(int32_t x) {
        assert(0 <= x && x < size());
        return (size_t)x == _root[(size_t)x];
    }

    size_t find(int32_t x) {
        assert(0 <= x && x < size());
        return find((size_t)x);
    }
    size_t find(size_t x) requires(!_have_weight) {
        assert(x < (size_t)size());

        auto root = x;
        while (root != _root[root])
            root = _root[root];

        while (x != _root[x])
            std::tie(_root[x], x) = std::make_tuple(root, _root[x]);

        return x;
    }
    size_t find(size_t x) requires(_have_weight) {
        assert(x < (size_t)size());

        auto curr = x;
        auto diff_sum = TOp::identity();
        while (curr != _root[curr]) {
            diff_sum = TOp::op(diff_sum, _weight_diffs[curr]);
            curr = _root[curr];
        }

        auto root = curr;
        curr = x;
        while (curr != _root[curr]) {
            std::tie(_root[curr], _weight_diffs[curr], diff_sum, curr) =
                std::make_tuple(root, diff_sum, TOp::op(TOp::inv(_weight_diffs[curr]), diff_sum), _root[curr]);
        }

        return root;
    }

    bool is_same_group(int32_t l, int32_t r) {
        return find(l) == find(r);
    }

    // get weight[l] - weight[r]
    weight_type get_difference(int32_t l, int32_t r) requires(_have_weight) {
        assert(0 <= l && l < size());
        assert(0 <= r && r < size());
        return get_difference((size_t)l, (size_t)r);
    }
    weight_type get_difference(size_t l, size_t r) requires(_have_weight) {
        assert(l < (size_t)size());
        assert(r < (size_t)size());

        auto l_root = find(l);
        auto r_root = find(r);
        assert(l_root == r_root);

        return TOp::op(_weight_diffs[l], TOp::inv(_weight_diffs[r]));
    }

    int32_t union_size(int32_t x) {
        assert(0 <= x && x < size());
        return union_size((size_t)x);
    }
    int32_t union_size(size_t x) {
        assert(x < (size_t)size());
        return _size[find(x)];
    }

    bool try_union(int32_t l, int32_t r) requires(!_have_weight) {
        assert(0 <= l && l < size());
        assert(0 <= r && r < size());

        auto l_root = find(l);
        auto r_root = find(r);
        if (l_root == r_root)
            return false;

        if (_size[l_root] <= _size[r_root]) {
            _root[r_root] = l_root;
            _size[l_root] += _size[r_root];
        } else {
            _root[l_root] = r_root;
            _size[r_root] += _size[l_root];
        }

        return true;
    }

    // set weight[l] - weight[r] = weight_diff
    bool try_union_set_difference(int32_t l, int32_t r, weight_type weight_diff) requires(_have_weight) {
        assert(0 <= l && l < size());
        assert(0 <= r && r < size());
        return try_union_set_difference((size_t)l, (size_t)r, weight_diff);
    }
    bool try_union_set_difference(size_t l, size_t r, weight_type weight_diff) requires(_have_weight) {
        assert(l < (size_t)size());
        assert(r < (size_t)size());

        auto l_root = find(l);
        auto r_root = find(r);
        if (l_root == r_root)
            return false;

        // weight_diff
        // = (weight[l] - weight[l_root]) + (weight[l_root] - weight[r_root]) - (weight[r] - weight[r_root])
        // = _weight_diffs[l] + (weight[l_root] - weight[r_root]) - _weight_diffs[r]
        if (_size[l_root] <= _size[r_root]) {
            _root[r_root] = l_root;
            _weight_diffs[r_root] =
                TOp::op(TOp::inv(_weight_diffs[r]), TOp::op(TOp::inv(weight_diff), _weight_diffs[l]));
            _size[l_root] += _size[r_root];
        } else {
            _root[l_root] = r_root;
            _weight_diffs[l_root] = TOp::op(TOp::inv(_weight_diffs[l]), TOp::op(weight_diff, _weight_diffs[r]));
            _size[r_root] += _size[l_root];
        }

        return true;
    }

    std::vector<size_t> roots() {
        std::vector<size_t> roots;
        for (auto idx = (size_t)0; idx < _root.size(); idx++)
            if (is_root(idx))
                roots.push_back(idx);

        return roots;
    }

    int32_t size() {
        return (int32_t)_root.size();
    }
};

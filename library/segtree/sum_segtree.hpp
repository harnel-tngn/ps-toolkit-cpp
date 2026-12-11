#pragma once

#include <bit>
#include <cassert>
#include <cstdint>
#include <cstring>
#include <vector>

template <int32_t N, typename T> struct sum_segtree {
  private:
    static constexpr int32_t _leaf_mask = std::bit_ceil((uint32_t)N);
    std::vector<T> _tree;

  public:
    sum_segtree() : _tree(2 * _leaf_mask) {
    }

    void set_point(int32_t idx, T val) {
        assert(0 <= idx && idx < N);
        add_point(idx, val - _tree[_leaf_mask | idx]);
    }

    void add_point(int32_t idx, T val) {
        assert(0 <= idx && idx < N);
        auto curr = _leaf_mask | idx;
        while (curr != 0) {
            _tree[curr] += val;
            curr >>= 1;
        }
    }

    T range_sum(int stIncl, int edExcl) {
        assert(0 <= stIncl && stIncl < N);
        assert(0 <= edExcl && edExcl <= N);
        assert(stIncl <= edExcl);

        T sum = 0;
        if (stIncl == edExcl)
            return sum;

        auto left = _leaf_mask | stIncl;
        auto right = _leaf_mask | (edExcl - 1);
        while (left <= right) {
            if ((left & 1) == 1)
                sum += _tree[left++];
            if ((right & 1) == 0)
                sum += _tree[right--];

            left >>= 1;
            right >>= 1;
        }

        return sum;
    }

    int32_t size() {
        return N;
    }
};

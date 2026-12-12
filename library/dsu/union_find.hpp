#pragma once

#include <algorithm>
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <numeric>
#include <vector>

struct union_find {
  private:
    std::vector<size_t> _root;
    std::vector<size_t> _size;

  public:
    explicit union_find(int32_t n) : _root((size_t)n), _size((size_t)n) {
        std::iota(_root.begin(), _root.end(), 0);
        std::fill(_size.begin(), _size.end(), 1);
    }

    bool is_root(int32_t x) {
        assert(0 <= x && x < size());
        return (size_t)x == _root[(size_t)x];
    }

    size_t find(int32_t x) {
        assert(0 <= x && x < size());
        return find((size_t)x);
    }
    size_t find(size_t x) {
        assert(x < (size_t)size());
        while (x != _root[x]) {
            _root[x] = _root[_root[x]];
            x = _root[x];
        }
        return x;
    }

    int32_t union_size(int32_t x) {
        assert(0 <= x && x < size());
        return union_size((size_t)x);
    }
    int32_t union_size(size_t x) {
        assert(x < (size_t)size());
        return (int32_t)_size[(size_t)find(x)];
    }

    bool try_union(int32_t l, int32_t r) {
        assert(0 <= l && l < size());
        assert(0 <= r && r < size());

        auto l_root = (size_t)find(l);
        auto r_root = (size_t)find(r);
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

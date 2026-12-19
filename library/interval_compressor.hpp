#pragma once

#include <algorithm>
#include <cassert>
#include <concepts>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <vector>

template <std::integral T> struct interval_compressor {
  private:
    bool _compressed;
    std::vector<T> _pivots;

  public:
    interval_compressor() : _compressed(true) {
    }
    explicit interval_compressor(int32_t capacity) : _compressed(true) {
        _pivots.reserve((size_t)capacity);
    }

    void push_value(const T &v) {
        assert(v != std::numeric_limits<T>::max());
        _compressed = false;
        _pivots.push_back(v);
    }

    void compress() {
        if (_compressed)
            return;

        std::sort(_pivots.begin(), _pivots.end());
        auto last = std::unique(_pivots.begin(), _pivots.end());
        _pivots.erase(last, _pivots.end());

        _compressed = true;
    }

    int32_t size() const {
        return 2 * (int32_t)_pivots.size() + 1;
    }

    const T &get_value(int32_t idx) const {
        assert(_compressed && idx % 2 == 1);
        idx /= 2;
        assert(0 <= idx && idx < (int32_t)_pivots.size());
        return _pivots[(size_t)idx];
    }
    auto get_interval(int32_t idx) const {
        assert(_compressed && idx % 2 == 0);
        idx /= 2;
        assert(0 <= idx && idx <= (int32_t)_pivots.size());
        auto st_incl = idx == 0 ? std::numeric_limits<T>::min() : T(1 + _pivots[(size_t)idx - 1]);
        auto ed_excl = idx == (int32_t)_pivots.size() ? std::numeric_limits<T>::max() : _pivots[(size_t)idx];

        struct {
            T st_incl;
            T ed_excl;
        } retval{st_incl, ed_excl};
        return retval;
    }
    auto get_index(const T &elem) const {
        assert(_compressed);
        auto it = std::lower_bound(_pivots.begin(), _pivots.end(), elem);
        auto is_pivot = (it != _pivots.end() && *it == elem);
        auto index = 2 * (int32_t)(it - _pivots.begin()) + (is_pivot ? 1 : 0);

        struct {
            int32_t index;
            bool is_pivot;
        } retval{index, is_pivot};
        return retval;
    }
};

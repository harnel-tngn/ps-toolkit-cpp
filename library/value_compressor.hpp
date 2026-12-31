#pragma once

#include <algorithm>
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <span>
#include <vector>

template <typename T> struct value_compressor {
  private:
    bool _compressed;
    std::vector<T> _vec;

  public:
    value_compressor() : _compressed(true) {
    }
    explicit value_compressor(std::span<const T> span) : _compressed(false), _vec(span.begin(), span.end()) {
        compress();
    }
    explicit value_compressor(int32_t capacity) : _compressed(true) {
        _vec.reserve((size_t)capacity);
    }

    void push_value(const T &v) {
        _compressed = false;
        _vec.push_back(v);
    }

    void compress() {
        if (_compressed)
            return;

        std::sort(_vec.begin(), _vec.end());
        auto last = std::unique(_vec.begin(), _vec.end());
        _vec.erase(last, _vec.end());
        _compressed = true;
    }

    int32_t size() const {
        return (int32_t)_vec.size();
    }

    const T &get_value(int32_t idx) const {
        assert(_compressed && 0 <= idx && idx < (int32_t)_vec.size());
        return _vec[(size_t)idx];
    }
    int32_t get_index(const T &elem) const {
        assert(_compressed);
        auto it = std::lower_bound(_vec.begin(), _vec.end(), elem);
        assert(it != _vec.end() && *it == elem);
        return it - _vec.begin();
    }
};

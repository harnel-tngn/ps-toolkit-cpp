#pragma once

#include <array>
#include <cassert>
#include <concepts>
#include <cstddef>
#include <vector>

template <typename T, size_t DIM> struct ndvector {
  private:
    std::array<size_t, DIM> _sizes;
    std::vector<T> _flattened;

    size_t _index(std::convertible_to<size_t> auto... indices) const requires(sizeof...(indices) == DIM) {
        std::array<size_t, DIM> indices_arr{static_cast<size_t>(indices)...};
        size_t pos = 0;
        for (size_t idx = 0; idx < DIM; idx++) {
            assert(indices_arr[idx] < _sizes[idx]);
            pos = pos * _sizes[idx] + indices_arr[idx];
        }

        return pos;
    }

  public:
    explicit ndvector(std::convertible_to<size_t> auto... sizes) requires(sizeof...(sizes) == DIM)
        : _sizes{static_cast<size_t>(sizes)...} {
        size_t total_size = 1;
        for (auto size : _sizes)
            total_size *= size;

        _flattened.resize(total_size);
    }
    explicit ndvector(const T &init, std::convertible_to<size_t> auto... sizes) requires(sizeof...(sizes) == DIM)
        : _sizes{static_cast<size_t>(sizes)...} {
        size_t total_size = 1;
        for (auto size : _sizes)
            total_size *= size;

        _flattened.assign(total_size, init);
    }

    void fill(const T &elem) {
        std::fill(_flattened.begin(), _flattened.end(), elem);
    }

    T &operator[](std::convertible_to<size_t> auto... indices) requires(sizeof...(indices) == DIM) {
        return _flattened[_index(indices...)];
    }
    const T &operator[](std::convertible_to<size_t> auto... indices) const requires(sizeof...(indices) == DIM) {
        return _flattened[_index(indices...)];
    }
};

#pragma once

#include <cassert>
#include <cstddef>
#include <cstdint>
#include <vector>

template <typename T, size_t SIZE> struct static_pow_table {
  private:
    static constexpr size_t ARRAY_SIZE = (size_t)2 * SIZE;
    std::vector<T> _pow;

  public:
    static_pow_table(T base, T inv) : _pow(ARRAY_SIZE) {
        _pow[SIZE] = T(1);
        for (size_t idx = SIZE; idx < ARRAY_SIZE - 1; idx++)
            _pow[idx + 1] = _pow[idx] * base;
        for (size_t idx = SIZE; idx >= 1; idx--)
            _pow[idx - 1] = _pow[idx] * inv;
    }

    T pow(int32_t idx) {
        idx += (int32_t)SIZE;
        assert(0 <= idx && idx < (int32_t)ARRAY_SIZE);
        return _pow[(size_t)idx];
    }
};

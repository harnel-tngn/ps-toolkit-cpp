#pragma once

#include <array>
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <cstdlib>

template <typename T, uint32_t LOG_STEP = 10> struct twostep_pow_table {
  private:
    static constexpr uint32_t SIZE = 1u << LOG_STEP;
    std::array<T, SIZE> _pow1;
    std::array<T, SIZE> _pow2;
    std::array<T, SIZE> _powinv1;
    std::array<T, SIZE> _powinv2;

  public:
    twostep_pow_table(T base, T inv) : _pow1(), _pow2(), _powinv1(), _powinv2() {
        _pow1[0] = T(1);
        _powinv1[0] = T(1);
        for (size_t idx = 1; idx < SIZE; idx++) {
            _pow1[idx] = _pow1[idx - 1] * base;
            _powinv1[idx] = _powinv1[idx - 1] * inv;
        }

        inv *= _powinv1[SIZE - 1];
        base *= _pow1[SIZE - 1];
        _powinv2[0] = T(1);
        _pow2[0] = T(1);
        for (size_t idx = 1; idx < SIZE; idx++) {
            _pow2[idx] = _pow2[idx - 1] * base;
            _powinv2[idx] = _powinv2[idx - 1] * inv;
        }
    }

    T pow(int32_t index) {
        assert((uint32_t)std::abs(index) < SIZE * SIZE);
        if (index > 0) {
            return _pow1[(size_t)(index) & (SIZE - 1)] * _pow2[(size_t)index >> LOG_STEP];
        } else {
            index *= -1;
            return _powinv1[(size_t)(index) & (SIZE - 1)] * _powinv2[(size_t)index >> LOG_STEP];
        }
    }
};

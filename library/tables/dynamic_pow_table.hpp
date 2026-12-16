#pragma once

#include <cstdint>
#include <cstdlib>
#include <vector>

template <typename T> struct dynamic_pow_table {
  private:
    T _base;
    T _inv;
    std::vector<T> _pow;
    std::vector<T> _powinv;

  public:
    dynamic_pow_table(T base, T inv) : _base(base), _inv(inv) {
        _pow.push_back((T)1);
        _powinv.push_back((T)1);
    }

    T pow(int32_t index) {
        while ((int32_t)_pow.size() <= std::abs(index)) {
            _pow.push_back(_pow.back() * _base);
            _powinv.push_back(_powinv.back() * _inv);
        }

        return index > 0 ? _pow[(size_t)index] : _powinv[(size_t)(-index)];
    }
};

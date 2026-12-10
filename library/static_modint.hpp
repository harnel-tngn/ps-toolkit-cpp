#pragma once

#include <cstdint>
#include <iostream>

template <int32_t mod> struct static_modint {
  private:
    int32_t _value;

  public:
    static_modint() {
    }
    static_modint(int64_t x) {
        _value = x % mod;
        if (_value < 0)
            _value += mod;
    }

    static_modint<mod> &operator+=(const static_modint<mod> &x) {
        this->_value = (uint32_t)(((uint64_t)this->_value + x._value) % mod);
        return *this;
    }
    friend static_modint<mod> operator+(static_modint<mod> l, const static_modint<mod> &r) {
        l += r;
        return l;
    }
    static_modint<mod> &operator-=(const static_modint<mod> &x) {
        this->_value = (uint32_t)(((uint64_t)this->_value - x._value + mod) % mod);
        return *this;
    }
    friend static_modint<mod> operator-(static_modint<mod> l, const static_modint<mod> &r) {
        l -= r;
        return l;
    }
    static_modint<mod> &operator*=(const static_modint<mod> &x) {
        this->_value = (uint32_t)(((uint64_t)this->_value * x._value) % mod);
        return *this;
    }
    friend static_modint<mod> operator*(static_modint<mod> l, const static_modint<mod> &r) {
        l *= r;
        return l;
    }

    friend std::istream &operator>>(std::istream &is, static_modint<mod> &p) {
        return is >> p._value;
    }
    friend std::ostream &operator<<(std::ostream &os, static_modint<mod> p) {
        return os << p._value;
    }
};

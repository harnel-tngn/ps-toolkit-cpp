#pragma once

#include <cstdint>
#include <iostream>
#include <type_traits>

template <int32_t mod> struct static_modint_i32 {
  protected:
    int32_t _value;

    static int32_t reduce(int64_t x) {
        return ((x % mod) + mod) % mod;
    }

  public:
    static_modint_i32() {
    }
    static_modint_i32(int64_t x) {
        _value = reduce(x);
    }

    static_modint_i32<mod> &operator+=(const static_modint_i32<mod> &x) {
        this->_value = (int32_t)(((int64_t)this->_value + x._value) % mod);
        return *this;
    }
    static_modint_i32<mod> &operator-=(const static_modint_i32<mod> &x) {
        this->_value = (int32_t)(((int64_t)this->_value - x._value + mod) % mod);
        return *this;
    }
    static_modint_i32<mod> &operator*=(const static_modint_i32<mod> &x) {
        this->_value = (int32_t)(((int64_t)this->_value * x._value) % mod);
        return *this;
    }
};

template <int64_t mod> struct static_modint_i64 {
  protected:
    int64_t _value;

    static int64_t reduce(int64_t x) {
        return (int64_t)(((__int128_t)(x % mod) + mod) % mod);
    }

  public:
    static_modint_i64() {
    }
    static_modint_i64(int64_t x) {
        _value = reduce(x);
    }

    static_modint_i64<mod> &operator+=(const static_modint_i64<mod> &x) {
        this->_value = (int64_t)(((uint64_t)this->_value + x._value) % mod);
        return *this;
    }
    static_modint_i64<mod> &operator-=(const static_modint_i64<mod> &x) {
        this->_value = (int64_t)(((uint64_t)this->_value - x._value + mod) % mod);
        return *this;
    }
    static_modint_i64<mod> &operator*=(const static_modint_i64<mod> &x) {
        this->_value = (int64_t)(((__int128_t)this->_value * x._value) % mod);
        return *this;
    }
};

template <auto mod> auto pick_impl_type() {
    if constexpr (sizeof(decltype(mod)) <= 4)
        return std::type_identity<static_modint_i32<mod>>();
    else if constexpr (sizeof(decltype(mod)) == 8)
        return std::type_identity<static_modint_i64<mod>>();
    else
        static_assert(false, "Size unsupported");
}

template <auto mod> using impl_type = typename decltype(pick_impl_type<mod>())::type;

template <auto mod> struct static_modint : impl_type<mod> {
  public:
    using impl_type<mod>::impl_type;

    friend static_modint<mod> operator+(static_modint<mod> l, const static_modint<mod> &r) {
        l += r;
        return l;
    }
    friend static_modint<mod> operator-(static_modint<mod> l, const static_modint<mod> &r) {
        l -= r;
        return l;
    }
    friend static_modint<mod> operator*(static_modint<mod> l, const static_modint<mod> &r) {
        l *= r;
        return l;
    }

    friend std::istream &operator>>(std::istream &is, static_modint<mod> &p) {
        int64_t val;
        is >> val;
        p._value = p.reduce(val);
        return is;
    }
    friend std::ostream &operator<<(std::ostream &os, static_modint<mod> p) {
        return os << p._value;
    }
};

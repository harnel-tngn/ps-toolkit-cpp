#pragma once

#include <cassert>
#include <concepts>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <iostream>
#include <limits>
#include <numeric>
#include <type_traits>

#include "library/number_theory/bezout.hpp"
#include "library/number_theory/miller_rabin.hpp"
#include "library/safe_abs.hpp"

inline constexpr int64_t PRIME_998244353 = 998'244'353;
inline constexpr int64_t PRIME_10_POW_9_PLUS_7 = 1'000'000'007;
inline constexpr int64_t MERSENNE_61 = (1LL << 61) - 1;

template <int64_t MOD> struct static_modint {
  private:
    constexpr static bool _is_mod_prime = miller_rabin::is_prime(MOD);
    using value_type = typename decltype([] {
        static_assert(MOD >= 0, "MOD is non-positive");
        if constexpr (MOD <= std::numeric_limits<int32_t>::max())
            return std::type_identity<uint32_t>();
        else if constexpr (MOD <= std::numeric_limits<int64_t>::max())
            return std::type_identity<uint64_t>();
        else
            static_assert(false, "Size unsupported");
    }())::type;
    using doublesize_type = typename decltype([] {
        static_assert(MOD >= 0, "MOD is non-positive");
        if constexpr (MOD <= std::numeric_limits<int32_t>::max())
            return std::type_identity<uint64_t>();
        else if constexpr (MOD <= std::numeric_limits<int64_t>::max())
            return std::type_identity<__uint128_t>();
        else
            static_assert(false, "Size unsupported");
    }())::type;

    value_type _value;

    template <std::integral T> static value_type _reduce(T x) {
        x %= MOD;
        if (x < 0)
            x += MOD;
        return (value_type)x;
    }

  public:
    static_modint() : _value(0) {
    }
    template <std::integral T> static_modint(T x) { // NOLINT(google-explicit-constructor)
        if constexpr (std::is_same<T, __int128_t>())
            _value = _reduce((__int128_t)x);
        else if constexpr (std::is_same<T, __uint128_t>())
            _value = _reduce((__uint128_t)x);
        else if constexpr (std::is_signed<T>())
            _value = _reduce((int64_t)x);
        else
            _value = _reduce((uint64_t)x);
    }

    static_modint<MOD> &operator+=(const static_modint<MOD> &x) {
        value_type v = this->_value + x._value;
        if (v >= MOD)
            v -= MOD;
        this->_value = (value_type)v;
        return *this;
    }
    friend static_modint<MOD> operator+(static_modint<MOD> l, const static_modint<MOD> &r) {
        l += r;
        return l;
    }
    static_modint<MOD> &operator-=(const static_modint<MOD> &x) {
        value_type v = this->_value + ((value_type)MOD - x._value);
        if (v >= MOD)
            v -= MOD;
        this->_value = (value_type)v;
        return *this;
    }
    friend static_modint<MOD> operator-(static_modint<MOD> l, const static_modint<MOD> &r) {
        l -= r;
        return l;
    }
    static_modint<MOD> &operator*=(const static_modint<MOD> &x) requires(MOD == MERSENNE_61) {
        // Note that 2^61 = 1 (mod MERSENNE_61)
        constexpr uint64_t lomask = (1ull << 61) - 1;
        auto mul = (__uint128_t)this->_value * x._value;
        auto lo = (uint64_t)(mul & lomask);
        auto hi = (uint64_t)(mul >> 61);
        auto mult = lo + hi;
        if (mult >= MOD)
            mult -= MOD;
        this->_value = mult;
        return *this;
    }
    static_modint<MOD> &operator*=(const static_modint<MOD> &x) {
        doublesize_type v = ((doublesize_type)this->_value * x._value) % MOD;
        this->_value = (value_type)v;
        return *this;
    }
    friend static_modint<MOD> operator*(static_modint<MOD> l, const static_modint<MOD> &r) {
        l *= r;
        return l;
    }
    static_modint<MOD> &operator/=(const static_modint<MOD> &x) {
        auto xinv = x.inv();
        doublesize_type v = ((doublesize_type)this->_value * xinv._value) % MOD;
        this->_value = (value_type)v;
        return *this;
    }
    friend static_modint<MOD> operator/(static_modint<MOD> l, const static_modint<MOD> &r) {
        l /= r;
        return l;
    }

    bool is_invertible() const {
        if constexpr (_is_mod_prime)
            return _value != 0;
        else
            return std::gcd(_value, MOD) == 1;
    }
    static_modint<MOD> inv() const {
        auto [g, x, _] = bezout((int64_t)_value, MOD);
        assert(g == 1);
        if (x < 0)
            x += MOD;
        static_modint<MOD> inv;
        inv._value = (value_type)x;
        return inv;
    }

    template <std::integral T> static_modint<MOD> pow(T exp) const {
        if (exp < 0) {
            assert(is_invertible());
            return inv().pow(safe_negate(exp));
        }

        static_modint<MOD> result = 1;
        auto this_pow = *this;
        while (exp > 0) {
            if (exp % 2 == 1)
                result *= this_pow;

            this_pow *= this_pow;
            exp /= 2;
        }

        return result;
    }

    value_type value() const {
        return _value;
    }

    auto operator<=>(const static_modint<MOD> &rhs) const = default;

    template <std::integral T, std::integral U> static static_modint<MOD> modpow(T t, U u) {
        static_modint<MOD> mint = t;
        return mint.pow(u);
    }

    friend std::istream &operator>>(std::istream &is, static_modint<MOD> &p) {
        int64_t val;
        is >> val;
        p._value = p._reduce(val);
        return is;
    }
    friend std::ostream &operator<<(std::ostream &os, static_modint<MOD> p) {
        return os << p._value;
    }
};

template <auto MOD> struct std::hash<static_modint<MOD>> {
    size_t operator()(const static_modint<MOD> &x) const noexcept {
        return (size_t)x.value();
    }
};

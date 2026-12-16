#pragma once

#include <cassert>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <iostream>
#include <limits>
#include <type_traits>

#include "library/number_theory/miller_rabin.hpp"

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

  public:
    static_modint() : _value(0) {
    }
    explicit static_modint(int64_t x) {
        _value = reduce(x);
    }
    static value_type reduce(int64_t x) {
        x %= MOD;
        if (x < 0)
            x += MOD;
        return (value_type)x;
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

    static_modint<MOD> inv() requires(_is_mod_prime) {
        assert(_value != 0);
        return pow(MOD - 2);
    }

    static_modint<MOD> pow(uint64_t exp) {
        auto result = static_modint<MOD>(1);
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

    friend std::istream &operator>>(std::istream &is, static_modint<MOD> &p) {
        int64_t val;
        is >> val;
        p._value = p.reduce(val);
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

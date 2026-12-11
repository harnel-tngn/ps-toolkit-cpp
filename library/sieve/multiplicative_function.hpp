#pragma once

#include <concepts>
#include <cstdint>

template <typename T>
concept multiplicative_function = requires(T f, typename T::value_type l, typename T::value_type r) {
    { f.identity() } -> std::same_as<typename T::value_type>;
    { f.merge(l, r) } -> std::same_as<typename T::value_type>;
    { f.at_prime_power(0, 0, 0) } -> std::same_as<typename T::value_type>;
};

namespace multiplicative {

struct empty {
    using value_type = bool;
    bool identity() {
        return false;
    }
    bool merge(bool, bool) {
        return false;
    }
    bool at_prime_power(int32_t, int32_t, int32_t) {
        return false;
    }
};
static_assert(multiplicative_function<empty>);

struct totient {
    using value_type = int32_t;
    int32_t identity() {
        return 1;
    }
    int32_t merge(int32_t l, int32_t r) {
        return l * r;
    }
    int32_t at_prime_power(int32_t prime, int32_t, int32_t power) {
        return power / prime * (prime - 1);
    }
};
static_assert(multiplicative_function<totient>);

struct divisor_count {
    using value_type = int32_t;
    int32_t identity() {
        return 1;
    }
    int32_t merge(int32_t l, int32_t r) {
        return l * r;
    }
    int32_t at_prime_power(int32_t, int32_t exponent, int32_t) {
        return 1 + exponent;
    }
};
static_assert(multiplicative_function<divisor_count>);

} // namespace multiplicative

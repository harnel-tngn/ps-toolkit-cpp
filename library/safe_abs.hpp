#pragma once

#include <concepts>
#include <type_traits>

template <std::integral T> std::make_unsigned_t<T> safe_negate(T x) {
    using U = std::make_unsigned_t<T>;
    return U(-U(x));
}

template <std::integral T> std::make_unsigned_t<T> safe_abs(T x) {
    using U = std::make_unsigned_t<T>;
    if (x >= 0)
        return U(x);
    else
        return U(-U(x));
}

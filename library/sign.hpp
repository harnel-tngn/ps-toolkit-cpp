#pragma once

#include <concepts>
#include <cstdint>

namespace std {

// I have no idea why c++ don't have this function
template <std::signed_integral T> int32_t sign(const T &x) {
    if (x > 0)
        return 1;
    else if (x < 0)
        return -1;
    else
        return 0;
}

} // namespace std

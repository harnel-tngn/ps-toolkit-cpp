#pragma once

#include <cstdint>

template <typename T = int64_t> bool in_range(T val, T min_incl, T max_excl) {
    return min_incl <= val && val < max_excl;
}

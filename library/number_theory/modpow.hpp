#pragma once

#include <cstdint>

constexpr int64_t mulmod(int64_t l, int64_t r, int64_t mod) {
    return int64_t((__int128_t)l * r % mod);
}

constexpr int64_t modpow(int64_t base, int64_t exp, int64_t mod) {
    int64_t result = 1;
    base %= mod;
    while (exp > 0) {
        if (exp % 2 == 1)
            result = mulmod(result, base, mod);

        base = mulmod(base, base, mod);
        exp /= 2;
    }
    return result;
}

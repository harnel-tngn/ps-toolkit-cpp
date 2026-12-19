#pragma once

#include <cassert>
#include <cstdint>
#include <cstdlib>
#include <numeric>
#include <vector>

#include "library/number_theory/miller_rabin.hpp"
#include "library/random_helper.hpp"

inline int64_t pollard_rho(int64_t n) {
    if (n == 1 || miller_rabin::is_prime(n))
        return n;

    if (n % 2 == 0)
        return 2;

    int64_t c = random_helper.int64(1, n);
    int64_t d = 1ll;
    int64_t x = random_helper.int64(2, n);
    int64_t y = x;

    while (d == 1) {
        x = (int64_t)(((__int128_t)x * x + c) % n);
        y = (int64_t)(((__int128_t)y * y + c) % n);
        y = (int64_t)(((__int128_t)y * y + c) % n);

        d = std::gcd(n, std::abs(x - y));
    }

    if (miller_rabin::is_prime(d))
        return d;
    else
        return pollard_rho(d);
}

struct factors {
    int64_t prime_divisor;
    int32_t exp;
};

inline std::vector<factors> factorize(int64_t n) {
    assert(n > 0);

    std::vector<factors> factors;
    while (n != 1) {
        auto prime_divisor = pollard_rho(n);
        auto count = 0;
        while (n % prime_divisor == 0) {
            n /= prime_divisor;
            count++;
        }

        factors.push_back({prime_divisor, count});
    }

    return factors;
}

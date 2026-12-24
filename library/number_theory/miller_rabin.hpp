#pragma once

#include <bit>
#include <cassert>
#include <cstdint>

#include "library/number_theory/modpow.hpp"

struct miller_rabin {
  private:
    template <int64_t arg> static constexpr bool _check_single(const int64_t p, const int64_t q, const int32_t k) {
        if (arg % p == 0)
            return true;

        auto aq = modpow(arg, q, p);
        if (aq == 1 || aq == p - 1)
            return true;

        for (auto idx = 0; idx < k - 1; idx++) {
            aq = mulmod(aq, aq, p);
            if (aq == p - 1)
                return true;
        }

        return false;
    }

    template <int64_t arg, int64_t... args>
    static constexpr bool _check(const int64_t p, const int64_t q, const int32_t k) {
        if constexpr (sizeof...(args) == 0)
            return _check_single<arg>(p, q, k);
        else
            return _check_single<arg>(p, q, k) && _check<args...>(p, q, k);
    }

  public:
    static constexpr bool is_prime(const int64_t p) {
        if (p == 2)
            return true;
        if (p <= 1 || p % 2 == 0)
            return false;

        auto q = p - 1;
        auto k = std::countr_zero((uint64_t)q);
        q >>= k;

        // values are from https://miller-rabin.appspot.com/
        if (p < 291831)
            return _check<126401071349994536>(p, q, k);
        else if (p < 1050535501)
            return _check<336781006125, 9639812373923155>(p, q, k);
        else if (p < 273919523041)
            return _check<15, 7363882082, 992620450144556>(p, q, k);
        else if (p < 68631876934741)
            return _check<2, 2411878016334956535, 6013387904567421573, 5659550249276598413>(p, q, k);
        else if (p < 7999252175582851)
            return _check<2, 4130806001517, 149795463772692060, 186635894390467037, 3967304179347715805>(p, q, k);
        else if (p < 585226005592931977)
            return _check<2,
                123635709730000,
                9233062284813009,
                43835965440333360,
                761179012939631437,
                1263739024124850375>(p, q, k);
        return _check<2, 325, 9375, 28178, 450775, 9780504, 1795265022>(p, q, k);
    }
};

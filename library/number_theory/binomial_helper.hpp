#pragma once

#include <algorithm>
#include <cassert>
#include <cstdint>
#include <vector>

#include "library/container/block_vector.hpp"
#include "library/modint/static_modint.hpp"
#include "library/number_theory/miller_rabin.hpp"
#include "library/number_theory/pollard_rho.hpp"

template <int64_t MOD> struct binomial_helper {
  private:
    constexpr static bool _is_mod_prime = miller_rabin::is_prime(MOD);
    using mint = static_modint<MOD>;

    block_vector<mint, 512> _fac;
    block_vector<mint, 512> _facinv;
    std::vector<factors> _factors;

    int32_t _get_coprime_part(int32_t n) {
        for (auto &factor : _factors)
            while (n % factor.prime_divisor == 0)
                n /= (int32_t)factor.prime_divisor;

        return n;
    }

    void _ensure_table_size(int32_t n) {
        auto size_prev = (int32_t)_fac.size();
        if (size_prev > n)
            return;

        _fac.resize(1 + n);
        _facinv.resize(1 + n);

        for (auto idx = size_prev; idx <= n; idx++) {
            auto coprime_part = _get_coprime_part(idx);
            _fac[idx] = _fac[idx - 1] * coprime_part;
            // trick here: store coprime_part at _facinv temporarily
            if (idx != size_prev)
                _facinv[idx - 1] = coprime_part;
        }

        _facinv[n] = 1 / _fac[n];
        for (auto idx = n; idx > size_prev; idx--) {
            _facinv[idx - 1] *= _facinv[idx];
        }
    }

    int32_t _get_exp(int64_t prime, int64_t n) {
        int32_t count = 0;
        while (n > 0) {
            n /= prime;
            count += (int32_t)n;
        }

        return count;
    }

  public:
    binomial_helper() {
        _fac.push_back(1);
        _facinv.push_back(1);
        _factors = factorize(MOD);
    }
    explicit binomial_helper(int32_t capacity) {
        _fac.push_back(1);
        _facinv.push_back(1);
        _factors = factorize(MOD);
        _ensure_table_size(capacity);
    }

    mint comb(int32_t n, int32_t k) {
        assert(n >= 0 && k >= 0);
        if (k > n)
            return 0;

        k = std::min(k, n - k);
        mint mult = 1;
        for (const auto &factor : _factors) {
            auto exp = _get_exp(factor.prime_divisor, n) - _get_exp(factor.prime_divisor, k) -
                       _get_exp(factor.prime_divisor, n - k);

            mint mint_prime = factor.prime_divisor;
            mult *= mint_prime.pow(exp);
        }

        _ensure_table_size(n);

        auto n_fac = _fac[n];
        auto k_fac_inv = _facinv[k];
        auto n_minus_k_fac_inv = _facinv[n - k];
        return mult * n_fac * k_fac_inv * n_minus_k_fac_inv;
    }
};

#pragma once

#include <concepts>
#include <cstddef>
#include <cstdint>
#include <vector>

#include "library/sieve/multiplicative_function.hpp"

template <int32_t N, multiplicative_function F = multiplicative::empty> struct linear_sieve {
  private:
    std::vector<int32_t> _primes;
    std::vector<int32_t> _spf;

    struct spf_info {
        int32_t exponent;
        int32_t power;
    };
    std::vector<spf_info> _spf_info;
    F _mult_function;
    std::vector<typename F::value_type> _mult_table;

    constexpr static bool _eval_multiplicative() {
        return !std::same_as<F, multiplicative::empty>;
    }

    void _build() {
        if (_eval_multiplicative()) {
            _mult_table[1] = _mult_function.identity();
        }

        for (auto curr = 2; curr <= N; curr++) {
            if (_spf[(size_t)curr] == 0) {
                _primes.push_back(curr);
                _spf[(size_t)curr] = curr;

                if (_eval_multiplicative()) {
                    _spf_info[(size_t)curr] = {1, curr};
                    _mult_table[(size_t)curr] = _mult_function.at_prime_power(curr, 1, curr);
                }
            }

            auto spf_curr = _spf[(size_t)curr];
            for (auto prime : _primes) {
                auto mult = curr * prime;
                if (mult > N)
                    break;

                _spf[(size_t)mult] = prime;
                if (spf_curr == prime) {
                    if (_eval_multiplicative()) {
                        auto &prev = _spf_info[(size_t)curr];
                        auto exp = prev.exponent + 1;
                        auto power = prev.power * prime;
                        _spf_info[(size_t)mult] = {exp, power};
                        _mult_table[(size_t)mult] = _mult_function.merge(
                            _mult_table[(size_t)(mult / power)], _mult_function.at_prime_power(prime, exp, power));
                    }
                    break;
                } else {
                    if (_eval_multiplicative()) {
                        _spf_info[(size_t)mult] = {1, prime};
                        _mult_table[(size_t)mult] = _mult_function.merge(
                            _mult_table[(size_t)curr], _mult_function.at_prime_power(prime, 1, prime));
                    }
                }
            }
        }
    }

  public:
    linear_sieve() requires(!_eval_multiplicative()) : _spf(1 + N) {
        _build();
    }
    linear_sieve() requires(_eval_multiplicative()) : _spf(1 + N), _spf_info(1 + N), _mult_table(1 + N) {
        _build();
    }
    explicit linear_sieve(F multiplicative_function) requires(_eval_multiplicative())
        : _spf(1 + N), _spf_info(1 + N), _mult_table(1 + N), _mult_function(multiplicative_function) {
        _build();
    }

    const std::vector<int32_t> &get_primes() const {
        return _primes;
    }

    const std::vector<int32_t> &get_spf() const {
        return _spf;
    }

    const std::vector<typename F::value_type> &get_multiplicatives() const requires(_eval_multiplicative()) {
        return _mult_table;
    }
};

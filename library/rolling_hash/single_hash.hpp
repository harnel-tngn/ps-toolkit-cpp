#pragma once

#include <cstdint>

#include "library/modint/static_modint.hpp"
#include "library/random_helper.hpp"
#include "library/tables/pow_table.hpp"

struct single_hash {
  private:
    static constexpr uint64_t MOD = MERSENNE_61;
    using mint = static_modint<MOD>;

    static inline pow_table<mint> single_hash_powtable = [] {
        auto base = (mint)random_helper.int64(1LL << 32);
        auto inv = base.inv();
        pow_table<mint> table(base, inv);
        return table;
    }();

  public:
    using hash_type = static_modint<MOD>;

  public:
    static hash_type eval_hash(int64_t elem, int32_t index) {
        return single_hash_powtable.pow(index) * (mint)elem;
    }

    static hash_type shift_hash(hash_type hash, int32_t move) {
        return hash * single_hash_powtable.pow(move);
    }
};

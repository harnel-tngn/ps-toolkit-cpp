#pragma once

#include <cstdint>
#include <limits>
#include <random>

struct random_helper {
  private:
    std::random_device _rd;
    std::mt19937_64 _gen;

  public:
    random_helper() : _gen(_rd()) {
    }

    int64_t int64() {
        std::uniform_int_distribution<int64_t> dist(0, std::numeric_limits<int64_t>::max());
        return dist(_gen);
    }
    int64_t int64(int64_t max_excl) {
        return int64(0, max_excl);
    }
    int64_t int64(int64_t min_incl, int64_t max_excl) {
        std::uniform_int_distribution<int64_t> dist(min_incl, max_excl - 1);
        return dist(_gen);
    }
};

inline random_helper random_helper;

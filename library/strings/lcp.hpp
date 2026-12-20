#pragma once

#include <cstddef>
#include <string>

#include "library/strings/rolling_hash.hpp"

int get_lcp(rolling_hash &rh, int l, int r) {
    auto lo = 0;
    auto hi = rh.size() + 1;
    while (1 + lo < hi) {
        auto mid = (lo + hi) / 2;
        if (l + mid > rh.size() || r + mid > rh.size()) {
            hi = mid;
            continue;
        }

        if (rh.is_equal(l, l + mid, r, r + mid))
            lo = mid;
        else
            hi = mid;
    }

    return lo;
}

auto get_suffix_array_comparer(std::string &s, rolling_hash &rh) {
    return [&s, &rh](auto &l, auto &r) {
        auto lcp = (int)get_lcp(rh, l, r);
        return s[(size_t)(l + lcp)] < s[(size_t)(r + lcp)];
    };
}

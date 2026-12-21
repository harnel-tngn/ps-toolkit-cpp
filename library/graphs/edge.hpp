#pragma once

#include <cstdint>

struct weighted_edge {
    int32_t dst;
    int64_t weight;

    bool operator==(const weighted_edge &e) const = default;
};

#pragma once

#include <cstdint>

struct weighted_flow_edge {
    int32_t dst;
    int32_t opp;
    int64_t flow;
    int64_t cost;
    int64_t capacity;

    bool can_flow() const {
        return flow < capacity;
    }

    bool operator==(const weighted_flow_edge &e) const = default;
};

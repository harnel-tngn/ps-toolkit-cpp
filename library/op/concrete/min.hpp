#pragma once

#include <algorithm>
#include <limits>

namespace ops {

template <typename T> struct min {
    using element_type = T;
    static constexpr bool commutative = true;
    static T identity() {
        return std::numeric_limits<element_type>::max();
    }
    static T op(T l, T r) {
        return std::min(l, r);
    }
};

} // namespace ops

#pragma once

#include <algorithm>
#include <limits>

namespace ops {

template <typename T> struct max {
    using element_type = T;
    static constexpr bool commutative = true;
    static T identity() {
        return std::numeric_limits<element_type>::min();
    }
    static T op(T l, T r) {
        return std::max(l, r);
    }
};

} // namespace ops

#pragma once

namespace ops {

template <typename T> struct bitwise_xor {
    using element_type = T;
    static constexpr bool commutative = true;
    static T identity() {
        return 0;
    }
    static T op(T l, T r) {
        return l ^ r;
    }
    static T inv(T x) {
        return x;
    }
};

} // namespace ops

#pragma once

#include <algorithm>
#include <limits>

namespace ops {

template <typename T> struct sum {
    using element_type = T;
    static constexpr bool commutative = true;
    static T identity() {
        return 0;
    }
    static T op(T l, T r) {
        return l + r;
    }
    static T inv(T x) {
        return -x;
    }
};

template <typename T> struct prod {
    using element_type = T;
    static constexpr bool commutative = true;
    static T identity() {
        return 1;
    }
    static T op(T l, T r) {
        return l * r;
    }
};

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

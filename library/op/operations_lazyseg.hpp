#pragma once

#include <cstdint>

namespace ops {

template <typename T> struct lazyseg_sum {
    using element_type = T;
    using tag_type = T;

    static T element_identity() {
        return T(0);
    }
    static T merge_element(T left, T right) {
        return left + right;
    }

    static T tag_identity() {
        return T(0);
    }
    static T merge_tag(T left, T right) {
        return left + right;
    }
    static T apply_tag([[maybe_unused]] int32_t st_incl, [[maybe_unused]] int32_t ed_excl, T val, T tag) {
        return val + tag;
    }
};

} // namespace ops

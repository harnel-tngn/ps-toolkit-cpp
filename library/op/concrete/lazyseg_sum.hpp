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
    static T apply_tag(int32_t st_incl, int32_t ed_excl, T val, T tag) {
        return val + tag * (ed_excl - st_incl);
    }
};

} // namespace ops

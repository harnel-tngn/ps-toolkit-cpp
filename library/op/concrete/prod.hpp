#pragma once

namespace ops {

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

} // namespace ops

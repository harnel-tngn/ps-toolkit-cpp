#pragma once

#include <concepts>

template <typename T>
concept monoid_like = requires(T monoid, T::element_type val) {
    typename T::element_type;
    { T::identity() } -> std::same_as<typename T::element_type>;
    { T::op(val, val) } -> std::same_as<typename T::element_type>;
};

struct archetype_monoid {
    using element_type = bool;
    static element_type identity();
    static element_type op(element_type l, element_type r);
};

struct archetype_commutative_monoid {
    using element_type = bool;
    static constexpr bool commutative = true;
    static element_type identity();
    static element_type op(element_type l, element_type r);
};

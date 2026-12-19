#pragma once

#include <concepts>

#include "library/op/monoid_like.hpp"

template <typename T>
concept group_like = monoid_like<T> && requires(T group, T::element_type val) {
    { T::inv(val) } -> std::same_as<typename T::element_type>;
};

struct archetype_group {
    using element_type = bool;
    static element_type identity();
    static element_type op(element_type l, element_type r);
    static element_type inv(element_type x);
};

struct archetype_commutative_group {
    using element_type = bool;
    static constexpr bool commutative = true;
    static element_type identity();
    static element_type op(element_type l, element_type r);
    static element_type inv(element_type x);
};

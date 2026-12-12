#pragma once

#include <concepts>

template <typename T>
concept monoid_like = requires(T monoid, T::element_type val) {
    typename T::element_type;
    { T::identity() } -> std::same_as<typename T::element_type>;
    { T::op(val, val) } -> std::same_as<typename T::element_type>;
};

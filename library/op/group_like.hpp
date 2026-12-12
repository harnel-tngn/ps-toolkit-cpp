#pragma once

#include <concepts>

#include "library/op/monoid_like.hpp"

template <typename T>
concept group_like = monoid_like<T> && requires(T group, T::element_type val) {
    { T::inv(val) } -> std::same_as<typename T::element_type>;
};

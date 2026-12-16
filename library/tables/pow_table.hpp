#pragma once

#include <concepts>
#include <cstdint>

template <typename T, typename TElement>
concept pow_table = requires(T table, TElement e, int32_t i) {
    { T(e, e) } -> std::same_as<T>;
    { table.pow(i) } -> std::same_as<TElement>;
};

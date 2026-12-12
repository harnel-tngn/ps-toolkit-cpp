#pragma once

#include <concepts>
#include <cstdint>
#include <span>

template <typename T>
concept segtree_like =
    requires(T seg, int32_t index, typename T::element_type e, std::span<const typename T::element_type> span) {
        { T() } -> std::same_as<T>;
        { T(e) } -> std::same_as<T>;
        { T(span) } -> std::same_as<T>;
        { seg.clear() } -> std::same_as<void>;
        { seg.clear(e) } -> std::same_as<void>;
        { seg.clear(span) } -> std::same_as<void>;

        { seg.size() } -> std::convertible_to<int64_t>;

        { seg.set_point(index, e) } -> std::same_as<void>;

        { seg.query_point(index) } -> std::same_as<typename T::element_type>;
        { seg.query_range(index, index) } -> std::same_as<typename T::element_type>;
    };

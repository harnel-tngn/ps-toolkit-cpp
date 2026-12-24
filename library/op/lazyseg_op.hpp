#pragma once

#include <concepts>
#include <cstdint>

template <typename T>
concept lazyseg_op = requires(int32_t st_incl, int32_t ed_excl, T::element_type val, T::tag_type tag) {
    { T::element_identity() } -> std::same_as<typename T::element_type>;
    { T::merge_element(val, val) } -> std::same_as<typename T::element_type>;

    requires(std::equality_comparable<typename T::tag_type>);
    { T::tag_identity() } -> std::same_as<typename T::tag_type>;
    { T::merge_tag(tag, tag) } -> std::same_as<typename T::tag_type>;
    { T::apply_tag(st_incl, ed_excl, val, tag) } -> std::same_as<typename T::element_type>;
};

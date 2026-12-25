#pragma once

#include <cmath>
#include <concepts>
#include <cstdint>
#include <type_traits>

#include "library/sign.hpp"

template <std::signed_integral T> struct vector2d;

template <std::signed_integral T> struct point2d {
    T x;
    T y;

    vector2d<T> operator-(const point2d<T> &other) const {
        return {x - other.x, y - other.y};
    }
    point2d<T> operator+(const vector2d<T> &other) const {
        return {x + other.dx, y + other.dy};
    }
    point2d<T> operator-(const vector2d<T> &other) const {
        return {x - other.dx, y - other.dy};
    }

    static int32_t ccw(const point2d<T> &l, const point2d<T> &m, const point2d<T> &r) {
        return std::sign(vector2d<T>::cross(m - l, r - m));
    }

    auto operator<=>(const point2d<T> &other) const = default;

    constexpr static point2d<T> zero() {
        return {T(0), T(0)};
    }
};

template <std::signed_integral T> struct vector2d {
    T dx;
    T dy;

    vector2d<T> operator+(const vector2d<T> &other) const {
        return {dx + other.dx, dy + other.dy};
    }
    vector2d<T> operator-(const vector2d<T> &other) const {
        return {dx - other.dx, dy - other.dy};
    }

    using U = std::conditional_t<sizeof(T) >= 8, __int128_t, int64_t>;
    static U dot(const vector2d<T> &l, const vector2d<T> &r) {
        return (U)l.dx * r.dx + (U)l.dy * r.dy;
    }
    static U cross(const vector2d<T> &l, const vector2d<T> &r) {
        return (U)r.dy * l.dx - (U)r.dx * l.dy;
    }

    U magnitude_square() const {
        return (U)dx * dx + (U)dy * dy;
    }
    double magnitude() const {
        return std::sqrt((double)dx * dx + (double)dy * dy);
    }

    auto operator<=>(const vector2d<T> &other) const = default;

    constexpr static vector2d<T> zero() {
        return {T(0), T(0)};
    }
};

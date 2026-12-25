#pragma once

#include <cmath>
#include <concepts>
#include <cstdint>
#include <type_traits>

template <std::signed_integral T> struct vector2d;

template <std::signed_integral T> struct point2d {
    T x;
    T y;

    vector2d<T> operator-(const point2d<T> &other) const {
        return {x - other.x, y - other.y};
    }
    point2d<T> operator+(const vector2d<T> &other) const {
        return {x + other.x, y + other.y};
    }
    point2d<T> operator-(const vector2d<T> &other) const {
        return {x - other.x, y - other.y};
    }

    bool operator==(const point2d<T> &other) const = default;

    using U = std::conditional_t<sizeof(T) >= 8, __int128_t, int64_t>;
    static U ccw(const point2d<T> &l, const point2d<T> &m, const point2d<T> &r) {
        auto v1 = m - l;
        auto v2 = r - m;
        return (U)v2.dy * v1.dx - (U)v2.dx * v1.dy;
    }
};

template <std::signed_integral T> struct vector2d {
    T dx;
    T dy;

    double magnitude() const {
        return std::sqrt((double)dx * dx + (double)dy * dy);
    }

    bool operator==(const vector2d<T> &other) const = default;
};

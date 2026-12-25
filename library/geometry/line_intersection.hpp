#pragma once

#include <algorithm>
#include <concepts>

#include "library/geometry/point2d.hpp"

enum struct line_intersection_result {
    DISJOINT,
    CROSS,
    TOUCH,
    OVERLAP,
};

template <std::signed_integral T>
inline bool is_inside_line(const point2d<T> &a, const point2d<T> &b, const point2d<T> &mid) {
    if (point2d<T>::ccw(a, b, mid) != 0)
        return false;

    auto check_x = std::min(a.x, b.x) <= mid.x && mid.x <= std::max(a.x, b.x);
    auto check_y = std::min(a.y, b.y) <= mid.y && mid.y <= std::max(a.y, b.y);
    return check_x && check_y;
}

template <std::signed_integral T> inline bool is_strict_overlap(T a, T b, T c, T d) {
    auto st = std::max(std::min(a, b), std::min(c, d));
    auto ed = std::min(std::max(a, b), std::max(c, d));
    return st < ed;
}

template <std::signed_integral T>
inline line_intersection_result line_intersection(
    const point2d<T> &a, const point2d<T> &b, const point2d<T> &c, const point2d<T> &d) {
    auto s1 = point2d<T>::ccw(a, b, c);
    auto s2 = point2d<T>::ccw(a, b, d);
    auto s3 = point2d<T>::ccw(c, d, a);
    auto s4 = point2d<T>::ccw(c, d, b);

    if (s1 * s2 > 0 || s3 * s4 > 0) {
        // At same side
        return line_intersection_result::DISJOINT;
    } else if (s1 * s2 < 0 && s3 * s4 < 0) {
        // Intersects in single point
        return line_intersection_result::CROSS;
    } else if (s1 == 0 && s2 == 0 && s3 == 0 && s4 == 0) {
        // Colinear
        auto v1 = is_inside_line(a, b, c);
        auto v2 = is_inside_line(a, b, d);
        auto v3 = is_inside_line(c, d, a);
        auto v4 = is_inside_line(c, d, b);

        if (v1 || v2 || v3 || v4) {
            auto x_overlap = is_strict_overlap(a.x, b.x, c.x, d.x);
            auto y_overlap = is_strict_overlap(a.y, b.y, c.y, d.y);
            if (x_overlap || y_overlap)
                return line_intersection_result::OVERLAP;
            else
                return line_intersection_result::TOUCH;
        } else {
            return line_intersection_result::DISJOINT;
        }
    } else {
        // T-shaped
        return line_intersection_result::TOUCH;
    }
}

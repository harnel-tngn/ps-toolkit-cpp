#pragma once

#include <algorithm>
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <numeric>
#include <ranges>
#include <vector>

#include "library/geometry/point2d.hpp"

template <typename T> std::vector<int32_t> convex_hull(const std::vector<point2d<T>> &points, bool include_colinear) {
    assert(!points.empty());

    std::vector<int32_t> point_indices(points.size());
    std::iota(point_indices.begin(), point_indices.end(), 0);
    std::sort(point_indices.begin(), point_indices.end(), [&](const int32_t &l, const int32_t &r) {
        const auto &pl = points[(size_t)l];
        const auto &pr = points[(size_t)r];
        if (pl.x != pr.x)
            return pl.x < pr.x;
        return pl.y < pr.y;
    });

    auto it = std::unique(point_indices.begin(), point_indices.end(), [&](const int32_t &l, const int32_t &r) {
        return points[(size_t)l] == points[(size_t)r];
    });
    point_indices.erase(it, point_indices.end());

    std::vector<int32_t> buffer;
    std::vector<bool> in_buffer(points.size());

    for (auto idx : point_indices) {
        buffer.push_back(idx);
        in_buffer[(size_t)idx] = true;

        while (buffer.size() >= 3) {
            auto ccw = point2d<T>::ccw(points[(size_t)buffer[buffer.size() - 3]],
                points[(size_t)buffer[buffer.size() - 2]],
                points[(size_t)buffer[buffer.size() - 1]]);

            if (ccw < 0) {
                in_buffer[(size_t)buffer[buffer.size() - 2]] = false;
                buffer.pop_back();
                buffer.pop_back();
                buffer.push_back(idx);
            } else if (!include_colinear && ccw == 0) {
                buffer.pop_back();
                buffer.pop_back();
                buffer.push_back(idx);
            } else {
                break;
            }
        }
    }

    auto lowerbody_size = buffer.size();

    for (auto idx : point_indices | std::views::reverse) {
        if (idx != point_indices.front() && in_buffer[(size_t)idx])
            continue;

        buffer.push_back(idx);
        in_buffer[(size_t)idx] = true;

        while (buffer.size() >= lowerbody_size + 2) {
            auto ccw = point2d<T>::ccw(points[(size_t)buffer[buffer.size() - 3]],
                points[(size_t)buffer[buffer.size() - 2]],
                points[(size_t)buffer[buffer.size() - 1]]);

            if (ccw < 0) {
                in_buffer[(size_t)buffer[buffer.size() - 2]] = false;
                buffer.pop_back();
                buffer.pop_back();
                buffer.push_back(idx);
            } else if (!include_colinear && ccw == 0) {
                buffer.pop_back();
                buffer.pop_back();
                buffer.push_back(idx);
            } else {
                break;
            }
        }
    }

    buffer.pop_back();
    return buffer;
}

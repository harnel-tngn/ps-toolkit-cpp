#pragma once

#include <array>
#include <concepts>
#include <cstdint>
#include <cstdlib>

#include "library/geometry/point2d.hpp"
#include "library/sign.hpp"

template <std::signed_integral T> struct anglesort {
  private:
    // y
    // ^ 4 3 2
    // | 5 0 1
    // | 6 7 8
    // +-----> x
    static constexpr std::array<int32_t, 9> _sign_to_index{6, 7, 8, 5, 0, 1, 4, 3, 2};

    static int32_t _get_index(point2d<T> p) {
        auto sx = 1 + std::sign(p.x);
        auto sy = 1 + std::sign(p.y);
        return _sign_to_index[(size_t)(3 * sy + sx)];
    }
    static int32_t _get_index(vector2d<T> p) {
        auto sx = 1 + std::sign(p.dx);
        auto sy = 1 + std::sign(p.dy);
        return _sign_to_index[(size_t)(3 * sy + sx)];
    }

  public:
    static auto get_point_comparer(bool tiebreak_by_distance) {
        return get_point_comparer(point2d<T>::zero(), tiebreak_by_distance);
    }
    static auto get_point_comparer(const point2d<T> &origin, bool tiebreak_by_distance) {
        return [=](const point2d<T> &l, const point2d<T> &r) -> bool {
            auto vecl = l - origin;
            auto vecr = r - origin;

            auto lidx = _get_index(vecl);
            auto ridx = _get_index(vecr);
            if (lidx != ridx)
                return lidx < ridx;

            auto ccw = vector2d<T>::cross(vecl, vecr);
            if (tiebreak_by_distance && ccw == 0) {
                if (vecl.dx != vecr.dx) {
                    if (vecl.dx > 0)
                        return vecl.dx < vecr.dx;
                    else
                        return vecl.dx > vecr.dx;
                } else {
                    if (vecl.dy > 0)
                        return vecl.dy < vecr.dy;
                    else
                        return vecl.dy > vecr.dy;
                }
            } else {
                return ccw > 0;
            }
        };
    }

    static auto get_vector_comparer(bool tiebreak_by_distance) {
        return get_vector_comparer(vector2d<T>::zero(), tiebreak_by_distance);
    }
    static auto get_vector_comparer(const vector2d<T> &origin, bool tiebreak_by_distance) {
        return [=](const vector2d<T> &l, const vector2d<T> &r) -> bool {
            auto vecl = l - origin;
            auto vecr = r - origin;

            auto lidx = _get_index(vecl);
            auto ridx = _get_index(vecr);
            if (lidx != ridx)
                return lidx < ridx;

            auto ccw = vector2d<T>::cross(vecl, vecr);
            if (tiebreak_by_distance && ccw == 0) {
                if (vecl.dx != vecr.dx) {
                    if (vecl.dx > 0)
                        return vecl.dx < vecr.dx;
                    else
                        return vecl.dx > vecr.dx;
                } else {
                    if (vecl.dy > 0)
                        return vecl.dy < vecr.dy;
                    else
                        return vecl.dy > vecr.dy;
                }
            } else {
                return ccw > 0;
            }
        };
    }
};

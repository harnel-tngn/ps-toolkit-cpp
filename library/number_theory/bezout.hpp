#pragma once

#include <cassert>
#include <cstdint>

// gcd(x,y) = ax+by
inline constexpr auto bezout(int64_t x, int64_t y) {
    assert(x >= 0 && y >= 0);
    int64_t x_cx = 1;
    int64_t x_cy = 0;
    int64_t y_cx = 0;
    int64_t y_cy = 1;

    struct bezout_result {
        int64_t gcd;
        int64_t coeff_x;
        int64_t coeff_y;
    };

    if (y == 0)
        return bezout_result{x, x_cx, x_cy};

    while (true) {
        auto x_div_y = x / y;
        x -= y * x_div_y;
        if (x == 0)
            return bezout_result{y, y_cx, y_cy};

        x_cx -= y_cx * x_div_y;
        x_cy -= y_cy * x_div_y;
        auto y_div_x = y / x;
        y -= x * y_div_x;

        if (y == 0)
            return bezout_result{x, x_cx, x_cy};

        y_cx -= x_cx * y_div_x;
        y_cy -= x_cy * y_div_x;
    }
}

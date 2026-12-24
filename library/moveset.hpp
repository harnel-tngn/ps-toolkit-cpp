#pragma once

#include <cstdint>
#include <utility>
#include <vector>

namespace moveset {

inline const std::vector<std::pair<int32_t, int32_t>> wasd{
    std::make_pair(-1, 0),
    std::make_pair(1, 0),
    std::make_pair(0, -1),
    std::make_pair(0, 1),
};

inline const std::vector<std::pair<int32_t, int32_t>> diagonal{
    std::make_pair(-1, -1),
    std::make_pair(-1, 1),
    std::make_pair(1, -1),
    std::make_pair(1, 1),
};

inline const std::vector<std::pair<int32_t, int32_t>> knight{
    std::make_pair(-1, 2),
    std::make_pair(-1, -2),
    std::make_pair(1, -2),
    std::make_pair(1, 2),
    std::make_pair(-2, 1),
    std::make_pair(-2, -1),
    std::make_pair(2, -1),
    std::make_pair(2, 1),
};

inline const std::vector<std::pair<int32_t, int32_t>> all{
    std::make_pair(-1, -1),
    std::make_pair(-1, 0),
    std::make_pair(-1, 1),
    std::make_pair(0, -1),
    std::make_pair(0, 1),
    std::make_pair(1, -1),
    std::make_pair(1, 0),
    std::make_pair(1, 1),
};

} // namespace moveset

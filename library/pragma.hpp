#include <ranges> // IWYU pragma: keep
#include <vector> // IWYU pragma: keep
// ranges is included here to improve quick action
// vector is included here to prevent quick action suggesting std::__cxx1998::vector instead of std::vector

#if defined(__GNUC__) && !defined(__clang__) && !defined(HARNEL_DEBUG)
#pragma GCC optimize("O3")
#endif

#if !defined(HARNEL_DEBUG) && !defined(NDEBUG)
#define NDEBUG
#endif

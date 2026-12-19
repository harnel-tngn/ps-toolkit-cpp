#pragma once

#include <concepts>
#include <iomanip>
#include <iostream>
#include <ostream>
#include <type_traits>

struct custom_istream {
    custom_istream() {
        std::cin.tie(nullptr);
    }

    template <typename T> friend custom_istream &operator>>(custom_istream &is, T &p) {
        std::cin >> p;
        return is;
    }
};

struct custom_ostream {
    custom_ostream() {
        std::cout << std::setprecision(99);
        std::ios_base::sync_with_stdio(false);
    }

    template <typename T> friend custom_ostream &operator<<(custom_ostream &os, const T &p) {
#ifndef HARNEL_DEBUG
        std::cout << p;
#else
        std::cout << "\033[32m" << p << "\033[0m";
#endif
        return os;
    }

    using manip_t = std::ostream &(*)(std::ostream &);
    friend custom_ostream &operator<<(custom_ostream &os, manip_t fun) {
        if (fun == static_cast<manip_t>(std::endl)) {
            os << '\n';
            return os;
        } else {
#ifndef HARNEL_DEBUG
            std::cout << fun;
#else
            std::cout << "\033[32m" << fun << "\033[0m";
#endif
            return os;
        }
    }
};

struct custom_ostream_debug {
    custom_ostream_debug() {
        std::cerr << std::setprecision(99);
    }

    template <typename T>
    friend custom_ostream_debug &operator<<(custom_ostream_debug &os, [[maybe_unused]] const T &p) {
#ifdef HARNEL_DEBUG
        std::cerr << "\033[31m" << p << "\033[0m";
#endif
        return os;
    }

    using manip_t = std::ostream &(*)(std::ostream &);
    friend custom_ostream_debug &operator<<(custom_ostream_debug &os, [[maybe_unused]] manip_t fun) {
#ifdef HARNEL_DEBUG
        if (fun == static_cast<manip_t>(std::endl)) {
            os << '\n';
        } else {
            std::cerr << "\033[31m" << fun << "\033[0m";
        }
#endif
        return os;
    }

    template <std::invocable F>
    friend custom_ostream_debug &operator<<(custom_ostream_debug &os, [[maybe_unused]] F &&fun) {
        static_assert(!std::is_void_v<std::invoke_result_t<F>>);
#ifdef HARNEL_DEBUG
        os << fun();
#endif
        return os;
    }
};

inline custom_istream cin;
inline custom_ostream cout;
inline custom_ostream_debug cerr;

#pragma once

#include <cassert>
#include <cstdint>
#include <cstdlib>
#include <ranges>
#include <string>

#include "library/container/circular_deque.hpp"
#include "library/modint/static_modint.hpp"
#include "library/rolling_hash/single_hash.hpp"

struct rolling_hash {
  public:
    using hash_type = single_hash::hash_type;

  private:
    circular_deque<hash_type> _hash_psum;
    int32_t _count;
    int32_t _bias;

  public:
    rolling_hash() : _count(0), _bias(0) {
        _hash_psum.push_back({});
    }

    void push_front(int64_t x) {
        _bias--;
        auto hash = _hash_psum.front() - single_hash::eval_hash(x, _bias);
        _hash_psum.push_front(hash);
        _count++;
    }
    void push_back(int64_t x) {
        auto hash = _hash_psum.back() + single_hash::eval_hash(x, _count + _bias);
        _hash_psum.push_back(hash);
        _count++;
    }
    void pop_front() {
        assert(_count > 0);
        _bias++;
        _hash_psum.pop_front();
        _count--;
    }
    void pop_back() {
        assert(_count > 0);
        _hash_psum.pop_back();
        _count--;
    }

    void clear() {
        _count = 0;
        _bias = 0;
        _hash_psum.clear();
        _hash_psum.push_back({});
    }
    int32_t size() const {
        return _count;
    }

    hash_type get_hash() const {
        return get_hash(0, _count);
    }
    hash_type get_hash(int32_t st_incl, int32_t ed_excl) const {
        assert(0 <= st_incl && st_incl <= ed_excl && ed_excl <= _count);
        return single_hash::shift_hash(_hash_psum[(size_t)ed_excl] - _hash_psum[(size_t)st_incl], -(_bias + st_incl));
    }

    static hash_type get_hash(std::string &s) {
        single_hash::hash_type hash;
        for (auto [i, ch] : s | std::views::enumerate)
            hash += single_hash::eval_hash(ch, i);

        return hash;
    }
};

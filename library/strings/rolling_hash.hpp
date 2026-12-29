#pragma once

#include <cassert>
#include <cstddef>
#include <cstdint>
#include <cstdlib>
#include <string>

#include "library/container/circular_deque.hpp"
#include "library/modint/static_modint.hpp"
#include "library/random_helper.hpp"
#include "library/tables/pow_table.hpp"
#include "library/tables/twostep_pow_table.hpp"

template <pow_table<static_modint<MERSENNE_61>> TPowTable> struct rolling_hash_impl {
  public:
    using hash_type = static_modint<MERSENNE_61>;

  private:
    static inline TPowTable _powtable = [] {
        auto base = (hash_type)random_helper.int64(1LL << 32, MERSENNE_61);
        auto inv = base.inv();
        TPowTable table(base, inv);
        return table;
    }();

    struct hash_pair {
        hash_type forward;
        hash_type backward;
    };

    int32_t _bias;
    circular_deque<hash_pair> _hash_dual;

  public:
    rolling_hash_impl() : _bias(0) {
        _hash_dual.push_back({});
    }
    explicit rolling_hash_impl(int32_t capacity) : _bias(0), _hash_dual(1 + capacity) {
        _hash_dual.push_back({});
    }

    void push_front(const int64_t x) {
        _bias--;
        auto index = _bias;
        auto &[forward, backward] = _hash_dual.front();
        auto val = hash_type(x + MERSENNE_61 / 2);
        _hash_dual.push_front({
            forward - val * _powtable.pow(index),
            backward - val * _powtable.pow(-index),
        });
    }
    void push_back(const int64_t x) {
        auto index = size() + _bias;
        auto &[forward, backward] = _hash_dual.back();
        auto val = hash_type(x + MERSENNE_61 / 2);
        _hash_dual.push_back({
            forward + val * _powtable.pow(index),
            backward + val * _powtable.pow(-index),
        });
    }
    void pop_front() {
        assert(size() > 0);
        _bias++;
        _hash_dual.pop_front();
    }
    void pop_back() {
        assert(size() > 0);
        _hash_dual.pop_back();
    }

    template <size_t SIZE> void push_back(const char (&s)[SIZE]) {
        // Make sure input is null-termiated string
        assert(s[SIZE - 1] == 0);
        auto powtable_index = size() + _bias;
        auto pow_curr = _powtable.pow(powtable_index);
        auto powinv_curr = _powtable.pow(-powtable_index);
        auto base = _powtable.pow(1);
        auto inv = _powtable.pow(-1);
        auto [forward, backward] = _hash_dual.back();

        for (size_t idx = 0; idx < SIZE - 1; idx++) {
            auto val = hash_type(s[idx] + MERSENNE_61 / 2);
            forward += val * pow_curr;
            backward += val * powinv_curr;
            _hash_dual.push_back({forward, backward});
            pow_curr *= base;
            powinv_curr *= inv;
        }
    }
    void push_back(const std::string &s) {
        auto powtable_index = size() + _bias;
        auto pow_curr = _powtable.pow(powtable_index);
        auto powinv_curr = _powtable.pow(-powtable_index);
        auto base = _powtable.pow(1);
        auto inv = _powtable.pow(-1);
        auto [forward, backward] = _hash_dual.back();

        for (auto ch : s) {
            auto val = hash_type(ch + MERSENNE_61 / 2);
            forward += val * pow_curr;
            backward += val * powinv_curr;
            _hash_dual.push_back({forward, backward});
            pow_curr *= base;
            powinv_curr *= inv;
        }
    }

    void clear() {
        _bias = 0;
        _hash_dual.clear();
        _hash_dual.push_back({});
    }
    int32_t size() const {
        return _hash_dual.size() - 1;
    }

    hash_type get_hash() const {
        return get_hash(0, size());
    }
    hash_type get_hash(int32_t st_incl, int32_t ed_excl) const {
        assert(0 <= st_incl && st_incl <= ed_excl && ed_excl <= size());
        auto psum = _hash_dual[(size_t)ed_excl].forward - _hash_dual[(size_t)st_incl].forward;
        psum *= _powtable.pow(-(st_incl + _bias));
        return psum;
    }
    hash_type get_hash_reverse() const {
        return get_hash_reverse(0, size());
    }
    hash_type get_hash_reverse(int32_t st_incl, int32_t ed_excl) const {
        assert(0 <= st_incl && st_incl <= ed_excl && ed_excl <= size());
        auto psum = _hash_dual[(size_t)ed_excl].backward - _hash_dual[(size_t)st_incl].backward;
        psum *= _powtable.pow((ed_excl - 1) + _bias);
        return psum;
    }

    static hash_type get_hash(const std::string &s) {
        hash_type hash;
        for (size_t idx = 0; idx < s.size(); idx++) {
            auto val = hash_type(s[idx] + MERSENNE_61 / 2);
            hash += val * _powtable.pow((int32_t)idx);
        }

        return hash;
    }
    static hash_type get_hash_reverse(const std::string &s) {
        hash_type hash;
        for (size_t idx = 0; idx < s.size(); idx++) {
            auto val = hash_type(s[s.size() - 1 - idx] + MERSENNE_61 / 2);
            hash += val * _powtable.pow((int32_t)idx);
        }

        return hash;
    }

    bool is_equal(int32_t st_incl_l, int32_t ed_excl_l, int32_t st_incl_r, int32_t ed_excl_r) const {
        assert(0 <= st_incl_l && st_incl_l <= ed_excl_l && ed_excl_l <= size());
        assert(0 <= st_incl_r && st_incl_r <= ed_excl_r && ed_excl_r <= size());
        auto psum_l = _hash_dual[(size_t)ed_excl_l].forward - _hash_dual[(size_t)st_incl_l].forward;
        auto psum_r = _hash_dual[(size_t)ed_excl_r].forward - _hash_dual[(size_t)st_incl_r].forward;
        return psum_l * _powtable.pow(-st_incl_l + st_incl_r) == psum_r;
    }

    bool is_palindrome(int32_t st_incl, int32_t ed_excl) const {
        assert(0 <= st_incl && st_incl <= ed_excl && ed_excl <= size());
        auto psum_forward = _hash_dual[(size_t)ed_excl].forward - _hash_dual[(size_t)st_incl].forward;
        auto psum_backward = _hash_dual[(size_t)ed_excl].backward - _hash_dual[(size_t)st_incl].backward;
        return psum_forward * _powtable.pow(-st_incl - 2 * _bias - ed_excl + 1) == psum_backward;
    }
};

struct rolling_hash : rolling_hash_impl<twostep_pow_table<static_modint<MERSENNE_61>, 12>> {
    using rolling_hash_impl::rolling_hash_impl;
};

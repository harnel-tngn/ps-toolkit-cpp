#pragma once

#include <algorithm>
#include <bit>
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <vector>

template <typename T> struct circular_deque {
  private:
    std::vector<T> _list;
    size_t _mask;
    size_t _head;
    size_t _count;

    void _resize_if_need() {
        if (_count < _list.size())
            return;

        auto capacity = _list.size();
        _list.resize(2 * capacity);

        _head &= _mask;
        auto move_count = capacity - _head;
        std::copy(_list.begin() + (int32_t)_head, _list.begin() + (int32_t)capacity, _list.end() - (int32_t)move_count);

        _mask = _list.size() - 1;
        _head = _list.size() - move_count;
    }

  public:
    circular_deque() : circular_deque(16) {
    }
    explicit circular_deque(int32_t capacity)
        : _list(std::bit_ceil((uint32_t)capacity)), _mask(_list.size() - 1), _head(0), _count(0) {
        assert(capacity > 0);
    }

    const T &front() {
        assert(_count > 0);
        return _list[_head & _mask];
    }
    const T &back() {
        assert(_count > 0);
        return _list[(_head + _count - 1) & _mask];
    }

    T &operator[](size_t idx) {
        assert(idx < _count);
        return _list[(_head + idx) & _mask];
    }
    const T &operator[](size_t idx) const {
        assert(idx < _count);
        return _list[(_head + idx) & _mask];
    }

    void push_front(const T &e) {
        _resize_if_need();
        _head--;
        _list[_head & _mask] = e;
        _count++;
    }
    void push_back(const T &e) {
        _resize_if_need();
        _list[(_head + _count) & _mask] = e;
        _count++;
    }
    void pop_front() {
        assert(_count > 0);
        _head++;
        _count--;
    }
    void pop_back() {
        assert(_count > 0);
        _count--;
    }

    size_t size() const {
        return _count;
    }

    void clear() {
        _head = 0;
        _count = 0;
    }
};

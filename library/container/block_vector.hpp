#pragma once

#include <array>
#include <bit>
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <memory>
#include <vector>

template <typename T, size_t BLOCK_SIZE> requires(std::has_single_bit(BLOCK_SIZE)) struct block_vector {
  private:
    constexpr static size_t MASK = BLOCK_SIZE - 1;
    constexpr static size_t LOG_BLOCK_SIZE = std::countr_zero(BLOCK_SIZE);

    std::vector<std::unique_ptr<std::array<T, BLOCK_SIZE>>> _blocks;
    size_t _size;

  public:
    block_vector() : _blocks(), _size(0) {
    }

    void push_back(const T &x) {
        if (capacity() == _size) {
            auto new_block = std::make_unique<std::array<T, BLOCK_SIZE>>();
            _blocks.push_back(std::move(new_block));
        }

        _size++;
        (*this)[_size - 1] = x;
    }

    T &operator[](int32_t idx) {
        assert(idx >= 0);
        return (*this)[(size_t)idx];
    }
    T &operator[](size_t idx) {
        assert(idx < _size);
        return (*_blocks[idx >> LOG_BLOCK_SIZE])[idx & MASK];
    }
    const T &operator[](int32_t idx) const {
        assert(idx >= 0);
        return (*this)[(size_t)idx];
    }
    const T &operator[](size_t idx) const {
        assert(idx < _size);
        return (*_blocks[idx >> LOG_BLOCK_SIZE])[idx & MASK];
    }

    void clear() {
        _size = 0;
    }

    void resize(int32_t size) {
        assert(size >= 0);
        reserve(size);
        _size = (size_t)size;
    }
    void reserve(int32_t size) {
        assert(size >= 0);
        auto block_count = 1 + ((size - 1) >> LOG_BLOCK_SIZE);
        while (_blocks.size() < (size_t)block_count) {
            auto new_block = std::make_unique<std::array<T, BLOCK_SIZE>>();
            _blocks.push_back(std::move(new_block));
        }
    }

    size_t capacity() const {
        return _blocks.size() << LOG_BLOCK_SIZE;
    }
    size_t size() const {
        return _size;
    }
};

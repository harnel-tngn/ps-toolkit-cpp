#pragma once

#include <algorithm>
#include <array>
#include <bit>
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <memory>
#include <ranges>
#include <span>
#include <utility>
#include <vector>

template <typename T, size_t BLOCK_SIZE = 1024> requires(std::has_single_bit(BLOCK_SIZE) && BLOCK_SIZE != 1)
struct insertable_vector {
  private:
    constexpr static size_t LOG_BLOCK_SIZE = std::countr_zero(BLOCK_SIZE);

    struct block {
        int32_t element_count;
        std::unique_ptr<std::array<T, BLOCK_SIZE>> block;
    };

    std::vector<block> _blocks;
    std::vector<block> _empty_blocks;
    int32_t _size;

    block _get_new_block() {
        if (_empty_blocks.empty()) {
            auto new_block = std::make_unique<std::array<T, BLOCK_SIZE>>();
            return {0, std::move(new_block)};
        } else {
            auto block = std::move(_empty_blocks.back());
            _empty_blocks.pop_back();
            return block;
        }
    }

    void _insert_into_block(size_t block_idx, size_t pos, const T &x) {
        block &block_curr = _blocks[block_idx];
        auto it = block_curr.block->begin() + pos;
        std::shift_right(it, block_curr.block->begin() + block_curr.element_count + 1, 1);
        block_curr.element_count++;
        *it = x;

        if (block_curr.element_count == BLOCK_SIZE) {
            block_curr.element_count = BLOCK_SIZE / 2;
            _blocks.insert(_blocks.begin() + (int32_t)(block_idx + 1), _get_new_block());
            _blocks[block_idx + 1].element_count = BLOCK_SIZE / 2;
            std::copy(_blocks[block_idx].block->begin() + BLOCK_SIZE / 2,
                _blocks[block_idx].block->end(),
                _blocks[block_idx + 1].block->begin());
        }
    }

    void _erase_from_block(size_t block_idx, size_t pos) {
        block &block_curr = _blocks[block_idx];
        auto it = block_curr.block->begin() + pos;
        std::shift_left(it, block_curr.block->begin() + block_curr.element_count, 1);
        block_curr.element_count--;

        if (block_curr.element_count == 0 && _blocks.size() != 1) {
            _empty_blocks.push_back(std::move(block_curr));
            _blocks.erase(_blocks.begin() + (int32_t)block_idx);
        }
    }

  public:
    insertable_vector() : _blocks(), _size(0) {
        auto new_block = std::make_unique<std::array<T, BLOCK_SIZE>>();
        _blocks.push_back({0, std::move(new_block)});
    }

    const T &at(int32_t pos) {
        assert(0 <= pos && pos < _size);
        for (size_t block_idx = 0; block_idx < _blocks.size(); block_idx++) {
            if (pos < _blocks[block_idx].element_count) {
                return (*_blocks[block_idx].block)[(size_t)pos];
            }
            pos -= _blocks[block_idx].element_count;
        }

        std::unreachable();
    }
    void insert(int32_t pos, const T &x) {
        assert(0 <= pos && pos <= _size);
        for (size_t block_idx = 0; block_idx < _blocks.size(); block_idx++) {
            if (pos <= _blocks[block_idx].element_count) {
                _insert_into_block(block_idx, (size_t)pos, x);
                break;
            }
            pos -= _blocks[block_idx].element_count;
        }

        _size++;
    }
    void erase(int32_t pos) {
        assert(0 <= pos && pos < _size);
        for (size_t block_idx = 0; block_idx < _blocks.size(); block_idx++) {
            if (pos < _blocks[block_idx].element_count) {
                _erase_from_block(block_idx, (size_t)pos);
                break;
            }
            pos -= _blocks[block_idx].element_count;
        }

        _size--;
    }

    auto views() {
        const auto select = [](block &e) { return std::span<T>(e.block->data(), (size_t)e.element_count); };
        return _blocks | std::ranges::views::transform(select) | std::views::join;
    }
    auto views() const {
        const auto select = [](const block &e) { return std::span<const T>(e.block->data(), (size_t)e.element_count); };
        return _blocks | std::ranges::views::transform(select) | std::views::join;
    }

    void clear() {
        _size = 0;
        for (size_t idx = 0; idx < _blocks.size(); idx++) {
            auto &block = _blocks[idx];
            block.element_count = 0;
            if (idx != 0)
                _empty_blocks.push_back(std::move(block));
        }
        _blocks.resize(1);
    }

    void reserve(int32_t size) {
        assert(size >= 0);
        while (capacity() < size) {
            auto new_block = std::make_unique<std::array<T, BLOCK_SIZE>>();
            _empty_blocks.push_back({0, std::move(new_block)});
        }
    }

    int32_t capacity() const {
        return (int32_t)(_blocks.size() + _empty_blocks.size()) << LOG_BLOCK_SIZE;
    }
    int32_t size() const {
        return _size;
    }
};

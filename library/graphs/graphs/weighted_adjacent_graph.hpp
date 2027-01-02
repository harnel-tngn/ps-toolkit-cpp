#pragma once

#include <cassert>
#include <cstddef>
#include <cstdint>
#include <span>
#include <vector>

#include "library/graphs/edges/weighted_edge.hpp"

struct weighted_adjacent_graph {
  private:
    std::vector<std::vector<weighted_edge>> _adj;

  public:
    explicit weighted_adjacent_graph(int32_t size) : _adj((size_t)size) {
    }

    void push(int32_t src, int32_t dst, int64_t weight) {
        assert(0 <= src && src < size());
        assert(0 <= dst && dst < size());
        _adj[(size_t)src].push_back({dst, weight});
    }

    std::span<const weighted_edge> adjacent(int32_t node) const {
        assert(0 <= node && node < size());
        return _adj[(size_t)node];
    }

    int32_t size() const {
        return (int32_t)_adj.size();
    }
};

#pragma once

#include <cassert>
#include <cstddef>
#include <cstdint>
#include <span>
#include <vector>

#include "library/graphs/edges/flow_edge.hpp"

struct flow_graph {
  private:
    std::vector<std::vector<flow_edge>> _adj;

  public:
    explicit flow_graph(int32_t size) : _adj((size_t)size) {
    }

    void push(int32_t src, int32_t dst, int64_t capacity) {
        push(src, dst, capacity, 0);
    }
    void push(int32_t src, int32_t dst, int64_t capacity, int64_t capacity_backward) {
        assert(0 <= src && src < size());
        assert(0 <= dst && dst < size());

        auto forward_index = _adj[(size_t)src].size();
        _adj[(size_t)src].push_back({dst, 0, 0, capacity});
        auto backward_index = _adj[(size_t)dst].size();
        _adj[(size_t)dst].push_back({src, 0, 0, capacity_backward});

        _adj[(size_t)src][forward_index].opp = (int32_t)backward_index;
        _adj[(size_t)dst][backward_index].opp = (int32_t)forward_index;
    }

    std::span<flow_edge> adjacent(int32_t node) {
        assert(0 <= node && node < size());
        return _adj[(size_t)node];
    }
    std::span<const flow_edge> adjacent(int32_t node) const {
        assert(0 <= node && node < size());
        return _adj[(size_t)node];
    }

    flow_edge &get_opposite(const flow_edge &e) {
        return _adj[(size_t)e.dst][(size_t)e.opp];
    }
    const flow_edge &get_opposite(const flow_edge &e) const {
        return _adj[(size_t)e.dst][(size_t)e.opp];
    }

    int32_t size() const {
        return (int32_t)_adj.size();
    }
};

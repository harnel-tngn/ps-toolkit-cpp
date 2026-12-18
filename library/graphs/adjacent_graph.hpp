#pragma once

#include <cassert>
#include <cstddef>
#include <cstdint>
#include <span>
#include <vector>

struct adjacent_graph {
  private:
    std::vector<std::vector<int32_t>> _adj;

  public:
    explicit adjacent_graph(int32_t size) : _adj((size_t)size) {
    }

    void push(int32_t src, int32_t dst) {
        assert(0 <= src && src < size());
        assert(0 <= dst && dst < size());
        _adj[(size_t)src].push_back(dst);
    }

    std::span<const int32_t> adjacent(int32_t node) const {
        assert(0 <= node && node < size());
        return _adj[(size_t)node];
    }

    adjacent_graph get_reverse() const {
        adjacent_graph graph(size());
        for (auto src = 0; src < size(); src++)
            for (auto dst : adjacent(src))
                graph.push(dst, src);

        return graph;
    }

    int32_t size() const {
        return (int32_t)_adj.size();
    }
};

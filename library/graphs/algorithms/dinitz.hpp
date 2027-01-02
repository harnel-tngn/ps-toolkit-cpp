#pragma once

#include <algorithm>
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <queue>
#include <utility>
#include <vector>

#include "library/graphs/graphs/flow_graph.hpp"

struct dinitz {
  private:
    static constexpr int32_t LEVEL_UNREACHABLE = -1;

    flow_graph &_graph;
    std::vector<int32_t> _level_graph;
    std::vector<int32_t> _work;
    const int32_t _source;
    const int32_t _sink;

    explicit dinitz(flow_graph &graph, int32_t source, int32_t sink)
        : _graph(graph), _level_graph((size_t)graph.size()), _work((size_t)graph.size()), _source(source), _sink(sink) {
        assert(source != sink);
    }

    void _build_level_graph() {
        std::fill(_level_graph.begin(), _level_graph.end(), LEVEL_UNREACHABLE);
        _level_graph[(size_t)_source] = 0;

        std::queue<int32_t> q;
        q.push(_source);

        while (!q.empty()) {
            auto curr = q.front();
            auto next_level = _level_graph[(size_t)curr] + 1;
            q.pop();

            if (curr == _sink)
                continue;

            for (const auto &e : _graph.adjacent(curr)) {
                if (e.can_flow() && _level_graph[(size_t)e.dst] == LEVEL_UNREACHABLE) {
                    _level_graph[(size_t)e.dst] = next_level;
                    q.push(e.dst);
                }
            }
        }
    }

    int64_t _make_flow(const int32_t pos, const int64_t curr_flow) {
        if (pos == _sink)
            return curr_flow;

        auto curr_level = _level_graph[(size_t)pos];
        auto work_curr = _work[(size_t)pos];
        auto adjacent = _graph.adjacent(pos);
        auto adjacent_count = (int32_t)adjacent.size();

        while (work_curr < adjacent_count) {
            auto &e = adjacent[(size_t)work_curr];
            if (!e.can_flow() || curr_level >= _level_graph[(size_t)e.dst]) {
                work_curr++;
                continue;
            }

            auto flow = _make_flow(e.dst, std::min(e.capacity - e.flow, curr_flow));
            if (flow == 0) {
                work_curr++;
                continue;
            }

            auto &backward = _graph.get_opposite(e);
            e.flow += flow;
            backward.flow -= flow;

            _work[(size_t)pos] = work_curr;
            return flow;
        }

        _level_graph[(size_t)pos] = LEVEL_UNREACHABLE;
        return 0;
    }

    // note: will edit graph
    int64_t _max_flow() {
        int64_t total_flow = 0;

        while (true) {
            std::fill(_work.begin(), _work.end(), 0);
            _build_level_graph();

            if (_level_graph[(size_t)_sink] == LEVEL_UNREACHABLE)
                break;

            while (true) {
                auto f = _make_flow(_source, std::numeric_limits<int64_t>::max());
                total_flow += f;
                if (f == 0)
                    break;
            }
        }

        return total_flow;
    }

  public:
    // note: will edit graph
    static int64_t max_flow(flow_graph &graph, const int32_t source, const int32_t sink) {
        assert(source != sink);
        dinitz d(graph, source, sink);
        return d._max_flow();
    }

    static auto min_cut(flow_graph &graph, const int32_t source, const int32_t sink) {
        assert(source != sink);
        dinitz d(graph, source, sink);

        auto max_flow = d._max_flow();
        std::vector<int32_t> sink_side;
        std::vector<int32_t> source_side;

        for (auto idx = 0; idx < graph.size(); idx++) {
            if (idx == source || idx == sink)
                continue;

            if (d._level_graph[(size_t)idx] != LEVEL_UNREACHABLE) {
                source_side.push_back(idx);
            } else {
                sink_side.push_back(idx);
            }
        }

        struct {
            int64_t min_cut;
            std::vector<int32_t> source_side;
            std::vector<int32_t> sink_side;
        } ret(max_flow, std::move(source_side), std::move(sink_side));
        return ret;
    }
};

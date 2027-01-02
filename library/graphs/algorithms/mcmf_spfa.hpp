#pragma once

#include <algorithm>
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <queue>
#include <vector>

#include "library/graphs/graphs/weighted_flow_graph.hpp"
#include "library/graphs/mcmf_result.hpp"

struct mcmf_spfa {
  private:
    weighted_flow_graph &_graph;
    const int32_t _source;
    const int32_t _sink;

    struct spfa_elem {
        int64_t cost_per_flow;
        int64_t flow;
        int32_t track;
        bool visited;
        bool in_queue;
    };
    std::queue<int32_t> _spfa_queue;
    std::vector<spfa_elem> _spfa_info;

    explicit mcmf_spfa(weighted_flow_graph &graph, int32_t source, int32_t sink)
        : _graph(graph), _source(source), _sink(sink), _spfa_info((size_t)graph.size()) {
        assert(source != sink);
    }

    mcmf_result _mcmf() {
        int64_t total_flow = 0;
        int64_t total_cost = 0;

        while (true) {
            rebuild_spfa();
            const auto &spfa_sink = _spfa_info[(size_t)_sink];
            if (!spfa_sink.visited)
                break;

            const auto cost_per_flow = spfa_sink.cost_per_flow;
            const auto flow = spfa_sink.flow;

            auto curr = _sink;
            while (curr != _source) {
                auto track = _spfa_info[(size_t)curr].track;
                auto &backward = _graph.adjacent(curr)[(size_t)track];
                auto &forward = _graph.adjacent(backward.dst)[(size_t)backward.opp];

                forward.flow += flow;
                backward.flow -= flow;
                curr = backward.dst;
            }

            total_flow += flow;
            total_cost += flow * cost_per_flow;
        }

        return mcmf_result{total_cost, total_flow};
    }

    void rebuild_spfa() {
        std::fill(_spfa_info.begin(), _spfa_info.end(), spfa_elem{});
        _spfa_info[(size_t)_source] = {0, std::numeric_limits<int64_t>::max(), 0, true, true};
        _spfa_queue.push(_source);

        while (!_spfa_queue.empty()) {
            auto src = _spfa_queue.front();
            auto &elem_src = _spfa_info[(size_t)src];
            _spfa_queue.pop();

            elem_src.in_queue = false;
            for (auto &e : _graph.adjacent(src)) {
                if (!e.can_flow())
                    continue;

                auto flow = std::min(elem_src.flow, e.capacity - e.flow);
                auto cost_per_flow = elem_src.cost_per_flow + e.cost;
                auto &elem_dst = _spfa_info[(size_t)e.dst];

                if (!elem_dst.visited || cost_per_flow < elem_dst.cost_per_flow) {
                    elem_dst.flow = flow;
                    elem_dst.visited = true;
                    elem_dst.track = e.opp;
                    elem_dst.cost_per_flow = cost_per_flow;

                    if (!elem_dst.in_queue) {
                        elem_dst.in_queue = true;
                        _spfa_queue.push(e.dst);
                    }
                }
            }
        }
    }

  public:
    // note: will edit graph
    static mcmf_result mcmf(weighted_flow_graph &graph, const int32_t source, const int32_t sink) {
        assert(source != sink);
        mcmf_spfa mcmf(graph, source, sink);
        return mcmf._mcmf();
    }
};

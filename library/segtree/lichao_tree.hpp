#pragma once

#include <cassert>
#include <cstdint>
#include <functional>
#include <limits>
#include <numeric>
#include <utility>

#include "library/container/block_vector.hpp"

template <typename TCoeff, typename TComparer = std::less<TCoeff>> struct lichao_tree {
  private:
    static constexpr int32_t NODE_EMPTY = std::numeric_limits<int32_t>::max();
    static constexpr int32_t ROOT_NODE_INDEX = 0;

    // y = ax + b
    struct line {
        TCoeff a;
        TCoeff b;
        TCoeff eval(int64_t x) const {
            return a * x + b;
        }
    };
    struct node {
        line element;
        int32_t left;
        int32_t right;
    };

    const int64_t _min_incl;
    const int64_t _max_excl;
    block_vector<node, 512> _tree;
    const TComparer _comparer;

    template <bool IS_LEFT>
    [[gnu::always_inline]]
    bool _try_create_child(int32_t index, const line &element) {
        auto &curr = _tree[index];
        if (IS_LEFT && curr.left == NODE_EMPTY) {
            curr.left = _tree.size();
            _tree.push_back({element, NODE_EMPTY, NODE_EMPTY});
            return true;
        } else if (!IS_LEFT && curr.right == NODE_EMPTY) {
            curr.right = _tree.size();
            _tree.push_back({element, NODE_EMPTY, NODE_EMPTY});
            return true;
        }

        return false;
    }

    void _descend(int32_t node_idx, line line, int64_t st_incl, int64_t ed_excl) {
        if (node_idx == 0 && _tree.size() == 0) {
            _tree.push_back({line, NODE_EMPTY, NODE_EMPTY});
            return;
        }

        node &curr_node = _tree[node_idx];
        auto mid = std::midpoint(st_incl, ed_excl);
        auto left_win = _comparer(line.eval(st_incl), curr_node.element.eval(st_incl));
        auto right_win = _comparer(line.eval(ed_excl - 1), curr_node.element.eval(ed_excl - 1));
        auto mid_win = _comparer(line.eval(mid), curr_node.element.eval(mid));

        if (mid_win)
            std::swap(curr_node.element, line);

        auto move_to_child = st_incl + 1 != ed_excl;
        if (left_win != mid_win && move_to_child) {
            if (!_try_create_child<true>(node_idx, line))
                _descend(curr_node.left, line, st_incl, mid);
        }
        if (right_win != mid_win && move_to_child) {
            if (!_try_create_child<false>(node_idx, line))
                _descend(curr_node.right, line, mid, ed_excl);
        }
    }

  public:
    explicit lichao_tree(int64_t min_incl, int64_t max_excl, TComparer comparer = TComparer())
        : _min_incl(min_incl), _max_excl(max_excl), _comparer(comparer) {
        assert(min_incl < max_excl);
    }
    void clear() {
        _tree.clear();
    }

    void insert(const TCoeff &a, const TCoeff &b) {
        auto new_line = line{a, b};
        _descend(0, new_line, _min_incl, _max_excl);
    }

    line query(int64_t x) const {
        assert(_min_incl <= x && x < _max_excl);
        assert(_tree.size() != 0);

        auto node_idx = 0;
        auto argmin = _tree[0].element;
        auto min = argmin.eval(x);
        auto st_incl = _min_incl;
        auto ed_excl = _max_excl;
        while (true) {
            auto mid = std::midpoint(st_incl, ed_excl);
            if (x < mid) {
                node_idx = _tree[node_idx].left;
                ed_excl = mid;
            } else {
                node_idx = _tree[node_idx].right;
                st_incl = mid;
            }

            if (node_idx == NODE_EMPTY)
                break;

            auto val = _tree[node_idx].element.eval(x);
            if (_comparer(val, min)) {
                min = val;
                argmin = _tree[node_idx].element;
            }
        }

        return argmin;
    }

    int64_t min_incl() const {
        return _min_incl;
    }
    int64_t max_excl() const {
        return _max_excl;
    }
};

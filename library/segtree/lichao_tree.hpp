#pragma once

#include <cassert>
#include <cstdint>
#include <functional>
#include <limits>
#include <numeric>
#include <optional>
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
    block_vector<bool, 2048> _has_value;
    const TComparer _comparer;

    template <bool IS_LEFT>
    [[gnu::always_inline]]
    bool _try_create_child(int32_t index, const line &element) {
        auto &curr = _tree[index];
        if (IS_LEFT && curr.left == NODE_EMPTY) {
            curr.left = _tree.size();
            _tree.push_back({element, NODE_EMPTY, NODE_EMPTY});
            _has_value.push_back(true);
            return true;
        } else if (!IS_LEFT && curr.right == NODE_EMPTY) {
            curr.right = _tree.size();
            _tree.push_back({element, NODE_EMPTY, NODE_EMPTY});
            _has_value.push_back(true);
            return true;
        }

        return false;
    }

    template <bool IS_LEFT>
    [[gnu::always_inline]]
    bool _try_create_child(int32_t index) {
        auto &curr = _tree[index];
        if (IS_LEFT && curr.left == NODE_EMPTY) {
            curr.left = _tree.size();
            _tree.push_back({{TCoeff(0), TCoeff(0)}, NODE_EMPTY, NODE_EMPTY});
            _has_value.push_back(false);
            return true;
        } else if (!IS_LEFT && curr.right == NODE_EMPTY) {
            curr.right = _tree.size();
            _tree.push_back({{TCoeff(0), TCoeff(0)}, NODE_EMPTY, NODE_EMPTY});
            _has_value.push_back(false);
            return true;
        }

        return false;
    }

    void _descend(int32_t node_idx, line line, int64_t st_incl, int64_t ed_excl) {
        node &curr_node = _tree[node_idx];
        if (!_has_value[node_idx]) {
            curr_node.element = line;
            _has_value[node_idx] = true;
            return;
        }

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
        _tree.push_back({{TCoeff(0), TCoeff(0)}, NODE_EMPTY, NODE_EMPTY});
        _has_value.push_back(false);
    }
    void clear() {
        _tree.clear();
        _tree.push_back({{TCoeff(0), TCoeff(0)}, NODE_EMPTY, NODE_EMPTY});
        _has_value.clear();
        _has_value.push_back(false);
    }

    void insert(const TCoeff &a, const TCoeff &b) {
        auto new_line = line{a, b};
        _descend(0, new_line, _min_incl, _max_excl);
    }
    void insert(const TCoeff &a, const TCoeff &b, int64_t st_incl, int64_t ed_excl) {
        assert(_min_incl <= st_incl && st_incl <= ed_excl && ed_excl <= _max_excl);
        if (st_incl == ed_excl)
            return;

        auto new_line = line{a, b};

        return [&, &_tree = _tree, lichao = this](
                   this auto &&self, int32_t node_idx, int64_t node_st_incl, int64_t node_ed_excl) -> void {
            if (st_incl <= node_st_incl && node_ed_excl <= ed_excl)
                return lichao->_descend(node_idx, new_line, node_st_incl, node_ed_excl);

            auto mid = std::midpoint(node_st_incl, node_ed_excl);
            if (st_incl < mid) {
                lichao->template _try_create_child<true>(node_idx);
                self(_tree[node_idx].left, node_st_incl, mid);
            }
            if (mid < ed_excl) {
                lichao->template _try_create_child<false>(node_idx);
                self(_tree[node_idx].right, mid, node_ed_excl);
            }
        }(0, _min_incl, _max_excl);
    }

    std::optional<line> query(int64_t x) const {
        assert(_min_incl <= x && x < _max_excl);
        assert(_tree.size() != 0);

        auto node_idx = 0;
        auto argmin = std::optional<line>();
        auto min = TCoeff(0);

        auto st_incl = _min_incl;
        auto ed_excl = _max_excl;
        while (node_idx != NODE_EMPTY) {
            auto &curr_node = _tree[node_idx];
            if (_has_value[node_idx]) {
                auto val = curr_node.element.eval(x);
                if (!argmin.has_value() || _comparer(val, min)) {
                    min = val;
                    argmin = curr_node.element;
                }
            }

            auto mid = std::midpoint(st_incl, ed_excl);
            if (x < mid) {
                node_idx = curr_node.left;
                ed_excl = mid;
            } else {
                node_idx = curr_node.right;
                st_incl = mid;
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

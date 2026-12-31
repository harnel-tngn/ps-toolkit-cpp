#pragma once

// mars segment tree, for interval
#include <algorithm>
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <vector>

#include "library/segtree/lazy_segtree.hpp"
#include "library/value_compressor.hpp"

struct mars_seg {
  private:
    struct seg_elem {
        int32_t min_val;
        int64_t min_count;
    };

    struct op {
        using element_type = seg_elem;
        using tag_type = int32_t;

        static seg_elem element_identity() {
            return {std::numeric_limits<int32_t>::max(), 0};
        }
        static seg_elem merge_element(seg_elem left, seg_elem right) {
            if (left.min_val < right.min_val)
                return left;
            else if (left.min_val > right.min_val)
                return right;
            return {left.min_val, left.min_count + right.min_count};
        }

        static int32_t tag_identity() {
            return 0;
        }
        static int32_t merge_tag(int32_t left, int32_t right) {
            return left + right;
        }
        static seg_elem apply_tag(
            [[maybe_unused]] int32_t st_incl, [[maybe_unused]] int32_t ed_excl, seg_elem val, int32_t tag) {
            return {val.min_val + tag, val.min_count};
        }
    };

    value_compressor<int64_t> _compressor;
    lazy_segtree<op> _seg;

  public:
    explicit mars_seg(const std::vector<int64_t> &xs) : _compressor(xs), _seg(std::max(0, _compressor.size() - 1)) {
        assert(xs.size() > 0);
        std::vector<seg_elem> init((size_t)_compressor.size() - 1);
        for (auto idx = 0; idx < _compressor.size() - 1; idx++)
            init[(size_t)idx].min_count = _compressor.get_value(idx + 1) - _compressor.get_value(idx);

        _seg.clear(init);
    }

    void add_line(int64_t st_incl, int64_t ed_excl) {
        _seg.range_update(_compressor.get_index(st_incl), _compressor.get_index(ed_excl), 1);
    }
    void remove_line(int64_t st_incl, int64_t ed_excl) {
        _seg.range_update(_compressor.get_index(st_incl), _compressor.get_index(ed_excl), -1);
    }

    int64_t count_off(int64_t st_incl, int64_t ed_excl) {
        auto elem = _seg.range_query(_compressor.get_index(st_incl), _compressor.get_index(ed_excl));
        assert(elem.min_val >= 0);

        if (elem.min_val != 0)
            return 0;
        else
            return elem.min_count;
    }
    int64_t count_on() {
        return count_on(_compressor.get_value(0), _compressor.get_value(_compressor.size() - 1));
    }
    int64_t count_on(int64_t st_incl, int64_t ed_excl) {
        return ed_excl - st_incl - count_off(st_incl, ed_excl);
    }
};

#pragma once

#include <cassert>
#include <cstddef>
#include <cstdint>
#include <set>
#include <type_traits>
#include <vector>

template <typename T> requires(std::is_integral_v<T> || std::is_scoped_enum_v<T>) struct piecewise_mapper {
  private:
    struct type_info {
        T type;
        int32_t offset;
        int32_t size;
    };

    int32_t _size_sum;

    static constexpr auto _cmp_info_type = [](const auto l, const auto r) { return l.type < r.type; };
    static constexpr auto _cmp_info_offset = [](const auto l, const auto r) { return l.offset > r.offset; };
    std::set<type_info, std::remove_const_t<decltype(_cmp_info_type)>> _info_type;
    std::set<type_info, std::remove_const_t<decltype(_cmp_info_offset)>> _info_offset;

  public:
    piecewise_mapper() : _size_sum(0), _info_type(_cmp_info_type), _info_offset(_cmp_info_offset) {
    }
    explicit piecewise_mapper(std::vector<T> types, std::vector<int32_t> sizes) : piecewise_mapper() {
        assert(types.size() == sizes.size());

        for (size_t idx = 0; idx < types.size(); idx++)
            add_type(types[idx], sizes[idx]);
    }

    void add_type(T type, int32_t size) {
        assert(size >= 0);
        type_info info{type, _size_sum, size};

        [[maybe_unused]] auto insert_type = _info_type.insert(info).second;
        assert(insert_type);

        if (size > 0) {
            [[maybe_unused]] auto insert_offset = _info_offset.insert(info).second;
            assert(insert_offset);
        }

        _size_sum += size;
    }

    int32_t get_unified_index(T type, int32_t index) const {
        assert(index >= 0);
        auto it = _info_type.find({type, 0, 0});
        assert(it != _info_type.end() && index < it->size);
        return it->offset + index;
    }

    auto from_unified_index(int32_t index) const {
        assert(0 <= index && index < _size_sum);
        auto it = _info_offset.lower_bound({{}, index, {}});
        assert(it != _info_offset.end());

        struct {
            T type;
            int32_t index;
        } retval{it->type, index - it->offset};
        return retval;
    }

    int32_t size() const {
        return _size_sum;
    }
};

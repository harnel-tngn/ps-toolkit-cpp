#include <cstdint>

#include "library/container/block_vector.hpp"
#include "library/container/insertable_vector.hpp"
#include "library/id_mapper/piecewise_mapper.hpp"
#include "library/modint/static_modint.hpp"
#include "library/op/commutative.hpp"
#include "library/op/concrete/lazyseg_sum.hpp"
#include "library/op/concrete/prod.hpp"
#include "library/op/concrete/sum.hpp"
#include "library/op/group_like.hpp"
#include "library/op/monoid_like.hpp"
#include "library/segtree/lazy_segtree.hpp"
#include "library/segtree/segtree.hpp"
#include "library/segtree/segtree_like.hpp"
#include "library/sieve/multiplicative_function.hpp"
#include "library/tables/dynamic_pow_table.hpp"
#include "library/tables/pow_table.hpp"
#include "library/tables/static_pow_table.hpp"
#include "library/tables/twostep_pow_table.hpp"

template struct static_modint<PRIME_998244353>;
template struct static_modint<PRIME_10_POW_9_PLUS_7>;
template struct static_modint<MERSENNE_61>;

static_assert(multiplicative_function<multiplicative::empty>);
static_assert(multiplicative_function<multiplicative::totient>);
static_assert(multiplicative_function<multiplicative::divisor_count>);

static_assert(group_like<ops::sum<int32_t>> && commutative<ops::sum<int32_t>>);
static_assert(monoid_like<ops::prod<int32_t>> && commutative<ops::prod<int32_t>>);

static_assert(segtree_like<segtree<archetype_monoid>>);
static_assert(segtree_like<segtree<archetype_commutative_monoid>>);
static_assert(segtree_like<segtree<archetype_group>>);
static_assert(segtree_like<segtree<archetype_commutative_group>>);

template struct lazy_segtree<ops::lazyseg_sum<int64_t>>;

using mint = static_modint<MERSENNE_61>;
static_assert(pow_table<dynamic_pow_table<mint>, mint>);
static_assert(pow_table<static_pow_table<mint, 1010101>, mint>);
static_assert(pow_table<twostep_pow_table<mint, 10>, mint>);

template struct block_vector<int, 1024>;
template struct insertable_vector<int, 1024>;

template struct piecewise_mapper<int>;

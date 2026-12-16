#include <cstdint>

#include "library/modint/static_modint.hpp"
#include "library/op/commutative.hpp"
#include "library/op/group_like.hpp"
#include "library/op/monoid_like.hpp"
#include "library/op/operations.hpp"
#include "library/segtree/segtree.hpp"
#include "library/segtree/segtree_like.hpp"
#include "library/sieve/multiplicative_function.hpp"

template struct static_modint<PRIME_998244353>;
template struct static_modint<PRIME_10_POW_9_PLUS_7>;
template struct static_modint<MERSENNE_61>;

static_assert(multiplicative_function<multiplicative::empty>);
static_assert(multiplicative_function<multiplicative::totient>);
static_assert(multiplicative_function<multiplicative::divisor_count>);

static_assert(group_like<ops::sum<int32_t>> && commutative<ops::sum<int32_t>>);
static_assert(monoid_like<ops::prod<int32_t>> && commutative<ops::prod<int32_t>>);

static_assert(segtree_like<segtree<10, ops::sum<int32_t>>>);

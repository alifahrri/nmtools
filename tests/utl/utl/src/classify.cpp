#include "nmtools/utl/fmath.hpp"
#include "nmtools/meta/bits/transform/numeric_limits.hpp"
#include "nmtools/testing/doctest.hpp"

#include <cmath>
#include <cstdint>
#include <utility>

// constexpr floating-point classification : utl::fpclassify / isnan /
// isinf / isfinite / isnormal must agree with std::fpclassify for every
// IEEE-754 class ( zero , subnormal , normal , infinite , nan ) , both at
// compile time ( static_assert ) and at runtime . long double is checked
// runtime-only : on x86 it carries padding bits which forbid folding its
// bit_cast in constant expressions .

namespace utl = nmtools::utl;
using fc = utl::float_class;

static const char* to_str(fc c)
{
    switch (c) {
        case fc::zero: return "zero";
        case fc::subnormal: return "subnormal";
        case fc::normal: return "normal";
        case fc::infinite: return "infinite";
        default: return "nan";
    }
}

// map std::fpclassify result to our enum for cross-checking
static fc from_std(int c)
{
    #ifdef FP_NAN
    if (c == FP_NAN) return fc::nan;
    if (c == FP_INFINITE) return fc::infinite;
    if (c == FP_ZERO) return fc::zero;
    if (c == FP_SUBNORMAL) return fc::subnormal;
    #endif
    return fc::normal;
}

#define CHECK_CLASS(expr, expected) \
    do { \
        auto actual_ = utl::fpclassify(expr); \
        CHECK_MESSAGE(actual_ == (expected), to_str(actual_) << " != " << to_str(expected) \
            << " for " << #expr); \
    } while (0)

// cross-check one value against std::fpclassify ( same type , no casts :
// narrowing long double to double would turn its subnormals into zero )
#define CROSS_CHECK(x) \
    do { \
        auto mine_ = utl::fpclassify(x); \
        auto theirs_ = from_std(std::fpclassify(x)); \
        CHECK_MESSAGE(mine_ == theirs_, to_str(mine_) << " != std:" << to_str(theirs_) \
            << " for " << #x); \
    } while (0)

/********************************************************************* */
/* compile-time contract ( float / double )                          */
/*                                                                    */
/* Requires constexpr bit_cast : clang has it via __builtin_bit_cast , */
/* gcc >= 10 ; older gcc ( e.g. 9 ) only gets the runtime path , so   */
/* the whole static_assert block compiles out there and the CHECKs    */
/* below carry the full load .                                        */
/********************************************************************* */

using FL = nmtools::numeric_limits<float>;
using DL = nmtools::numeric_limits<double>;

#if nmtools_has_constexpr_bit_cast

static_assert(utl::fpclassify(0.0f)  == fc::zero, "");
static_assert(utl::fpclassify(-0.0f) == fc::zero, "");
static_assert(utl::fpclassify(FL::denorm_min())   == fc::subnormal, "");
static_assert(utl::fpclassify(-FL::denorm_min())  == fc::subnormal, "");
static_assert(utl::fpclassify(FL::min())          == fc::normal, "");
static_assert(utl::fpclassify(FL::max())          == fc::normal, "");
static_assert(utl::fpclassify(FL::lowest())       == fc::normal, "");
static_assert(utl::fpclassify(FL::infinity())     == fc::infinite, "");
static_assert(utl::fpclassify(-FL::infinity())    == fc::infinite, "");
static_assert(utl::fpclassify(FL::quiet_NaN())    == fc::nan, "");
static_assert(utl::fpclassify(-FL::quiet_NaN())   == fc::nan, "");
static_assert(utl::fpclassify(FL::signaling_NaN())== fc::nan, "");

static_assert(utl::fpclassify(0.0)   == fc::zero, "");
static_assert(utl::fpclassify(DL::denorm_min()) == fc::subnormal, "");
static_assert(utl::fpclassify(DL::min())        == fc::normal, "");
static_assert(utl::fpclassify(DL::max())        == fc::normal, "");
static_assert(utl::fpclassify(DL::infinity())   == fc::infinite, "");
static_assert(utl::fpclassify(DL::quiet_NaN())  == fc::nan, "");

// predicates
static_assert(utl::isnan(FL::quiet_NaN()), "");
static_assert(!utl::isnan(FL::infinity()), "");
static_assert(utl::isinf(-DL::infinity()), "");
static_assert(!utl::isinf(DL::quiet_NaN()), "");
static_assert(utl::isfinite(0.0), "");
static_assert(utl::isfinite(DL::max()), "");
static_assert(!utl::isfinite(DL::infinity()), "");
static_assert(!utl::isfinite(DL::quiet_NaN()), "");
static_assert(utl::isnormal(1.0), "");
static_assert(!utl::isnormal(DL::denorm_min()), "");
static_assert(!utl::isnormal(0.0), "");

// usable inside constant expressions of other constexpr functions
constexpr float guarded_reciprocal(float x)
{
    return utl::isfinite(x) && x != 0.0f ? 1.0f / x : 0.0f;
}
static_assert(guarded_reciprocal(4.0f) == 0.25f, "");
static_assert(guarded_reciprocal(FL::infinity()) == 0.0f, "");
static_assert(guarded_reciprocal(FL::quiet_NaN()) == 0.0f, "");
#endif // nmtools_has_constexpr_bit_cast

// detection idiom : does utl::isnan(X) substitute at all ?
template <typename X, typename = decltype(utl::isnan(std::declval<X>()))>
constexpr bool has_isnan_impl(int) { return true; }
template <typename X>
constexpr bool has_isnan_impl(long) { return false; }
template <typename X>
constexpr bool has_isnan = has_isnan_impl<X>(0);

TEST_SUITE("utl::classify") {

/********************************************************************* */
/* runtime cross-check vs std::fpclassify                            */
/********************************************************************* */

TEST_CASE("float classes match std")
{
    volatile float zero = 0.0f, neg_zero = -0.0f;
    volatile float denorm = FL::denorm_min();
    volatile float small_norm = FL::min(), big = FL::max();
    volatile float inf = FL::infinity(), ninf = -FL::infinity();
    volatile float nan = FL::quiet_NaN(), snan = FL::signaling_NaN();

    CHECK_CLASS(zero, fc::zero);        CHECK_CLASS(neg_zero, fc::zero);
    CHECK_CLASS(denorm, fc::subnormal); CHECK_CLASS(small_norm, fc::normal);
    CHECK_CLASS(big, fc::normal);       CHECK_CLASS(inf, fc::infinite);
    CHECK_CLASS(ninf, fc::infinite);    CHECK_CLASS(nan, fc::nan);
    CHECK_CLASS(snan, fc::nan);

    CROSS_CHECK(zero); CROSS_CHECK(denorm); CROSS_CHECK(small_norm);
    CROSS_CHECK(big);  CROSS_CHECK(inf);    CROSS_CHECK(nan);
}

TEST_CASE("double classes match std")
{
    volatile double zero = 0.0;
    volatile double denorm = DL::denorm_min();
    volatile double norm = DL::min(), big = DL::max();
    volatile double inf = DL::infinity(), nan = DL::quiet_NaN();

    CHECK_CLASS(zero, fc::zero);        CHECK_CLASS(denorm, fc::subnormal);
    CHECK_CLASS(norm, fc::normal);      CHECK_CLASS(big, fc::normal);
    CHECK_CLASS(inf, fc::infinite);     CHECK_CLASS(nan, fc::nan);

    CROSS_CHECK(zero); CROSS_CHECK(denorm); CROSS_CHECK(norm);
    CROSS_CHECK(big);  CROSS_CHECK(inf);    CROSS_CHECK(nan);
}

TEST_CASE("sign is orthogonal to class")
{
    volatile float p0 = 0.0f, m0 = -0.0f;
    volatile float pinf = FL::infinity(), ninf = -FL::infinity();
    volatile float pnan = FL::quiet_NaN(), nnan = -FL::quiet_NaN();

    CHECK_CLASS(p0, fc::zero);       CHECK_CLASS(m0, fc::zero);
    CHECK_CLASS(pinf, fc::infinite); CHECK_CLASS(ninf, fc::infinite);
    CHECK_CLASS(pnan, fc::nan);      CHECK_CLASS(nnan, fc::nan);

    // signbit ( pre-existing ) completes the picture
    CHECK(utl::signbit(m0) == true);
    CHECK(utl::signbit(p0) == false);
    CHECK(utl::signbit(ninf) == true);
}

TEST_CASE("long double classes match std")
{
    #ifndef NMTOOLS_HAS_LONG_DOUBLE_BITOPS
    MESSAGE("long double bit ops not available on this target"
        " ( no integer type wide enough to hold its bits ) ; skipped");
    #else
    using LL = nmtools::numeric_limits<long double>;
    volatile long double zero = 0.0L;
    volatile long double denorm = LL::denorm_min();
    volatile long double norm = LL::min(), big = LL::max();
    volatile long double inf = LL::infinity(), nan = LL::quiet_NaN();

    CHECK_CLASS(zero, fc::zero);        CHECK_CLASS(denorm, fc::subnormal);
    CHECK_CLASS(norm, fc::normal);      CHECK_CLASS(big, fc::normal);
    CHECK_CLASS(inf, fc::infinite);     CHECK_CLASS(nan, fc::nan);

    CROSS_CHECK(zero); CROSS_CHECK(denorm); CROSS_CHECK(norm);
    CROSS_CHECK(big);  CROSS_CHECK(inf);    CROSS_CHECK(nan);

    #if defined(__LDBL_MANT_DIG__) && (__LDBL_MANT_DIG__ == 64) && defined(__SIZEOF_INT128__)
    {
        // x86/m68k 80-bit extended : explicit integer bit ( J ) .
        // all-ones exponent + fraction(63)==0 is infinity even when J=1
        // ( this is exactly how clang encodes +inf on x86-64 ) , and
        // fraction(63)!=0 is nan whatever J is .
        using u128 = __uint128_t;
        auto make = [](u128 bits){ return utl::bit_cast<long double>(bits); };
        volatile long double inf_j0 = make((u128{0x7FFF} << 64));
        volatile long double inf_j1 = make((u128{0x7FFF} << 64) | (u128{1} << 63));
        volatile long double nan_j0 = make((u128{0x7FFF} << 64) | u128{1});
        volatile long double nan_j1 = make((u128{0x7FFF} << 64) | (u128{3} << 62));
        CHECK_CLASS(inf_j0, fc::infinite);
        CHECK_CLASS(inf_j1, fc::infinite);
        CHECK_CLASS(nan_j0, fc::nan);
        CHECK_CLASS(nan_j1, fc::nan);
    }
    #endif // x86/m68k 80-bit extended
    #endif // NMTOOLS_HAS_LONG_DOUBLE_BITOPS
}

TEST_CASE("float16 classes")
{
    #ifdef NMTOOLS_HAS_FLOAT16
    using f16 = nmtools::float16_t;
    auto bits = [](uint16_t b){ return utl::bit_cast<f16>(b); };
    volatile f16 zero = bits(0x0000), neg_zero = bits(0x8000);
    volatile f16 smin = bits(0x0001), smax_denorm = bits(0x03FF);
    volatile f16 min_norm = bits(0x0400), big = bits(0x7BFF);
    volatile f16 inf = bits(0x7C00), ninf = bits(0xFC00);
    volatile f16 qnan = bits(0x7E00), snan = bits(0x7C01), nnan = bits(0xFE00);

    CHECK_CLASS(zero, fc::zero);          CHECK_CLASS(neg_zero, fc::zero);
    CHECK_CLASS(smin, fc::subnormal);     CHECK_CLASS(smax_denorm, fc::subnormal);
    CHECK_CLASS(min_norm, fc::normal);    CHECK_CLASS(big, fc::normal);
    CHECK_CLASS(inf, fc::infinite);       CHECK_CLASS(ninf, fc::infinite);
    CHECK_CLASS(qnan, fc::nan);           CHECK_CLASS(snan, fc::nan);
    CHECK_CLASS(nnan, fc::nan);

    // predicates on float16 too
    CHECK(utl::isnan(qnan) == true);
    CHECK(utl::isinf(inf) == true);
    CHECK(utl::isfinite(big) == true);
    CHECK(utl::isnormal(smin) == false);
    #else
    MESSAGE("float16 not available on this compiler/target ; skipped");
    #endif // NMTOOLS_HAS_FLOAT16
}

TEST_CASE("predicates constrained to floating points")
{
    // detection idiom : utl::isnan must substitute for real float types
    // and fall out of overload resolution for everything else (no silent
    // integer -> float conversions) .
    static_assert(has_isnan<float>, "");
    static_assert(has_isnan<double>, "");
    static_assert(has_isnan<long double>, "");
    static_assert(!has_isnan<int>, "");
    static_assert(!has_isnan<bool>, "");
    static_assert(!has_isnan<char>, "");
    CHECK( has_isnan<float> == true );
    CHECK( has_isnan<int> == false );
}

} // TEST_SUITE

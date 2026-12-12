#include "nmtools/utl/bit.hpp"
#include "nmtools/testing/doctest.hpp"

#include <cstdint>
#include <utility>

// C++20 <bit> integer-counting subset in utl : countl_zero countr_zero
// popcount bit_width has_single_bit bit_floor bit_ceil . All are pure
// integer arithmetic , so unlike the float utilities every contract here
// is checked at compile time ( static_assert ) ; runtime cases add wide
// input sweeps cross-checked against compiler builtins .

namespace utl = nmtools::utl;

using u8  = uint8_t;
using u16 = uint16_t;
using u32 = uint32_t;
using u64 = uint64_t;

/* ---------------- constexpr contracts : countl_zero ---------------- */

static_assert( utl::countl_zero(u32{0}) == 32 );          // std semantics : width
static_assert( utl::countl_zero(u32{1}) == 31 );
static_assert( utl::countl_zero(u32{2}) == 30 );
static_assert( utl::countl_zero(u32{3}) == 30 );
static_assert( utl::countl_zero(u32{0x80000000u}) == 0 );
static_assert( utl::countl_zero(u32{0x7fffffff}) == 1 );
static_assert( utl::countl_zero(u32{0xffffffff}) == 0 );
static_assert( utl::countl_zero(u64{0}) == 64 );
static_assert( utl::countl_zero(u64{1}) == 63 );
static_assert( utl::countl_zero(u64{0x8000000000000000ull}) == 0 );
static_assert( utl::countl_zero(u8{0}) == 8 );            // narrow widths too
static_assert( utl::countl_zero(u8{1}) == 7 );
static_assert( utl::countl_zero(u16{0xffff}) == 0 );

/* ---------------- constexpr contracts : countr_zero ---------------- */

static_assert( utl::countr_zero(u32{0}) == 32 );
static_assert( utl::countr_zero(u32{1}) == 0 );           // odd -> 0
static_assert( utl::countr_zero(u32{2}) == 1 );
static_assert( utl::countr_zero(u32{0x80000000u}) == 31 );// single top bit
static_assert( utl::countr_zero(u32{0xffffffff}) == 0 );
static_assert( utl::countr_zero(u64{0x8000000000000000ull}) == 63 );
static_assert( utl::countr_zero(u8{0}) == 8 );
static_assert( utl::countr_zero(u8{0x80}) == 7 );

/* ---------------- constexpr contracts : popcount ---------------- */

static_assert( utl::popcount(u32{0}) == 0 );
static_assert( utl::popcount(u32{1}) == 1 );
static_assert( utl::popcount(u32{3}) == 2 );
static_assert( utl::popcount(u32{0xffffffff}) == 32 );
static_assert( utl::popcount(u32{0x55555555}) == 16 );
static_assert( utl::popcount(u32{0xaaaaaaaa}) == 16 );
static_assert( utl::popcount(u64{0xffffffffffffffffull}) == 64 );
static_assert( utl::popcount(u8{0xff}) == 8 );
static_assert( utl::popcount(u16{0}) == 0 );

/* ---------------- constexpr contracts : bit_width ---------------- */

static_assert( utl::bit_width(u32{0}) == 0 );             // only zero is 0 wide
static_assert( utl::bit_width(u32{1}) == 1 );
static_assert( utl::bit_width(u32{2}) == 2 );
static_assert( utl::bit_width(u32{3}) == 2 );
static_assert( utl::bit_width(u32{4}) == 3 );
static_assert( utl::bit_width(u32{7}) == 3 );
static_assert( utl::bit_width(u32{0x80000000u}) == 32 );
static_assert( utl::bit_width(u32{0xffffffff}) == 32 );
static_assert( utl::bit_width(u64{1ull << 63}) == 64 );
static_assert( utl::bit_width(u8{0xff}) == 8 );

/* ---------------- constexpr contracts : has_single_bit ---------------- */

static_assert( !utl::has_single_bit(u32{0}) );            // zero is NOT a power of two
static_assert(  utl::has_single_bit(u32{1}) );
static_assert(  utl::has_single_bit(u32{2}) );
static_assert( !utl::has_single_bit(u32{3}) );
static_assert(  utl::has_single_bit(u32{4}) );
static_assert( !utl::has_single_bit(u32{6}) );
static_assert(  utl::has_single_bit(u32{0x80000000u}) );
static_assert( !utl::has_single_bit(u32{0xffffffff}) );
static_assert(  utl::has_single_bit(u64{1ull << 63}) );

/* ---------------- constexpr contracts : bit_floor ---------------- */

static_assert( utl::bit_floor(u32{0}) == 0 );             // only zero floors to 0
static_assert( utl::bit_floor(u32{1}) == 1 );
static_assert( utl::bit_floor(u32{2}) == 2 );
static_assert( utl::bit_floor(u32{3}) == 2 );
static_assert( utl::bit_floor(u32{7}) == 4 );
static_assert( utl::bit_floor(u32{0x80000000u}) == 0x80000000u );
static_assert( utl::bit_floor(u32{0xffffffff}) == 0x80000000u );
static_assert( utl::bit_floor(u64{(1ull << 63) + 1}) == (1ull << 63) );
static_assert( utl::bit_floor(u8{0xff}) == 128 );

/* ---------------- constexpr contracts : bit_ceil ---------------- */

static_assert( utl::bit_ceil(u32{0}) == 1 );              // std : bit_ceil(0) == 1
static_assert( utl::bit_ceil(u32{1}) == 1 );
static_assert( utl::bit_ceil(u32{3}) == 4 );
static_assert( utl::bit_ceil(u32{4}) == 4 );
static_assert( utl::bit_ceil(u32{5}) == 8 );
static_assert( utl::bit_ceil(u32{0xffffffff}) == 0 );     // overflow -> 0 ( documented )
static_assert( utl::bit_ceil(u64{1ull << 63}) == (1ull << 63) );  // exact top power fits
static_assert( utl::bit_ceil(u64{(1ull << 63) + 1}) == 0 );       // overflow -> 0
static_assert( utl::bit_ceil(u8{129}) == 0 );             // u8 : > 128 overflows

/* ---------------- constraints : unsigned integers only ---------------- */

namespace
{
    template <typename X, typename = decltype(utl::countl_zero(std::declval<X>()))>
    constexpr bool has_countl_zero_impl(int) { return true; }
    template <typename>
    constexpr bool has_countl_zero_impl(long) { return false; }
    template <typename X>
    constexpr bool has_countl_zero = has_countl_zero_impl<X>(0);

    static_assert( has_countl_zero<u32>, "unsigned must work" );
    static_assert( !has_countl_zero<int32_t>, "signed must not compile" );
    static_assert( !has_countl_zero<float>, "float must not compile" );
} // anonymous namespace

/* ---------------- runtime sweeps ---------------- */

TEST_CASE("countl_zero(sweep matches builtin)")
{
    // LCG sweep cross-checked against the compiler's own count .
    u64 state = 0x9e3779b97f4a7c15ull;
    for (int i = 0; i < 4096; ++i) {
        state = state*6364136223846793005ull + 1442695040888963407ull;
        auto x = state >> (state & 63);            // bias toward small values too
        if (x == 0) { CHECK( utl::countl_zero(x) == 64 ); continue; }
        CHECK( utl::countl_zero(x) == __builtin_clzll(x) );   // builtin : same width , same count
        auto y = static_cast<u32>(x);
        if (y != 0) { CHECK( utl::countl_zero(y) == __builtin_clz(y) ); }
    }
}

TEST_CASE("countr_zero(sweep matches builtin)")
{
    u64 state = 0xdaee819a80c4601bull;
    for (int i = 0; i < 4096; ++i) {
        state = state*6364136223846793005ull + 1442695040888963407ull;
        auto x = state | (1ull << ((state >> 7) & 63));
        CHECK( utl::countr_zero(x) == __builtin_ctzll(x) );
        auto y = static_cast<u32>(x);   // low word may be zero even when x is not
        CHECK( utl::countr_zero(y) == (y ? __builtin_ctz(y) : 32) );
    }
    CHECK( utl::countr_zero(u64{0}) == 64 );       // builtin would be UB ; we are defined
}

TEST_CASE("popcount(sweep matches builtin)")
{
    u64 state = 0xcafef00dbadf00dull;
    for (int i = 0; i < 4096; ++i) {
        state = state*6364136223846793005ull + 1442695040888963407ull;
        auto x = state ^ (state >> 31);
        CHECK( utl::popcount(x) == __builtin_popcountll(x) );
        CHECK( utl::popcount(static_cast<u32>(x)) == __builtin_popcount(static_cast<u32>(x)) );
    }
}

TEST_CASE("bit functions(invariants over sweep)")
{
    u64 state = 0x1234567812345678ull;
    for (int i = 0; i < 4096; ++i) {
        state = state*6364136223846793005ull + 1442695040888963407ull;
        auto x = state ^ (state >> 29);
        // width identity : bit_width == w - countl_zero
        CHECK( utl::bit_width(x) == 64 - utl::countl_zero(x) );
        // floor <= x < next power ; ceil >= x while representable
        auto f = utl::bit_floor(x);
        CHECK( f <= x );
        if (f == 0 || (f >> 63) == 0) {   // f*2 representable ; top-bit floor wraps
            CHECK_MESSAGE( x < (f ? f << 1 : u64{1}), "floor must be within a factor of 2" );
        }
        auto c = utl::bit_ceil(x);
        if (c != 0) { CHECK( c >= x ); CHECK( utl::has_single_bit(c) ); }
        // has_single_bit agrees with floor equality
        CHECK( utl::has_single_bit(x) == (x != 0 && f == x) );
        // complement popcounts sum to the width
        CHECK( utl::popcount(x) + utl::popcount(~x) == 64 );
        // shifting left by ctz loses exactly those zeros
        CHECK( utl::countr_zero(x) + utl::popcount(x) <= 64 );
    }
}

TEST_CASE("bit functions(powers of two exact)")
{
    for (int k = 0; k < 63; ++k) {
        u64 p = u64{1} << k;
        CHECK( utl::countl_zero(p) == 63 - k );
        CHECK( utl::countr_zero(p) == k );
        CHECK( utl::popcount(p) == 1 );
        CHECK( utl::bit_width(p) == k + 1 );
        CHECK( utl::has_single_bit(p) );
        CHECK( utl::bit_floor(p) == p );
        CHECK( utl::bit_ceil(p) == p );
        if (p > 1) {
            CHECK( utl::bit_width(p - 1) == k );          // just below
            CHECK( utl::bit_width(p + 1) == k + 1 );      // just above
            CHECK( !utl::has_single_bit(p + 1) );
            CHECK( utl::bit_floor(p - 1) == (p >> 1) );
            CHECK( utl::bit_ceil(p + 1) == (p << 1) );    // fits while k < 62
        }
    }
}

#ifdef __SIZEOF_INT128__
TEST_CASE("bit functions(uint128)")
{
    using u128 = __uint128_t;
    static_assert( utl::countl_zero(u128{0}) == 128 );    // constexpr too
    static_assert( utl::popcount(~u128{0}) == 128 );
    static_assert( utl::bit_width(u128{1} << 100) == 101 );
    static_assert( utl::has_single_bit(u128{1} << 100) );
    static_assert( utl::bit_ceil((u128{1} << 127) + 1) == 0 ); // overflow path

    u128 big = (u128{1} << 100) | 0xfffull;
    CHECK( utl::countl_zero(big) == 27 );
    CHECK( utl::countr_zero(big) == 0 );
    CHECK( utl::popcount(big) == 13 );
    CHECK( utl::bit_floor(big) == (u128{1} << 100) );
    CHECK( utl::bit_ceil(big) == (u128{1} << 101) );
    CHECK( !utl::has_single_bit(big) );
}
#endif // __SIZEOF_INT128__

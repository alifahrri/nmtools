#ifndef NMTOOLS_UTL_BIT_HPP
#define NMTOOLS_UTL_BIT_HPP

#include "nmtools/meta/common.hpp"
#include "nmtools/meta/bits/traits/is_unsigned.hpp"
#include "nmtools/meta/bits/traits/is_integer.hpp"

#define nmtools_bit_cast(T,x) \
(__builtin_bit_cast(T,x))

#define nmtools_bit_cast_constexpr constexpr
#define nmtools_has_constexpr_bit_cast (1)

// in clang, at least 20.x, __GNUC__ is defined to 4 when the gcc version is 14
// so skip in clang
#if defined(__GNUC__) && !defined(__clang__)
#if __GNUC__ < 10
// #define STR(x) #x
// #define XSTR(x) STR(x)
// #pragma message("Compiling with GCC Version: " XSTR(__GNUC__) "." XSTR(__GNUC_MINOR__) "." XSTR(__GNUC_PATCHLEVEL__))
// #pragma message "disabling some utl math constexpr"

#undef nmtools_bit_cast
#undef nmtools_bit_cast_constexpr
#undef nmtools_has_constexpr_bit_cast
#define nmtools_bit_cast(T,x) \
(*(T*)&x)
#define nmtools_bit_cast_constexpr
#define nmtools_has_constexpr_bit_cast (0)
#endif // __GNUC__ < 10
#endif // __GNUC__

namespace nmtools::utl
{
    template <typename to_t, typename from_t>
    nmtools_bit_cast_constexpr
    auto bit_cast(const from_t& from) -> to_t
    {
        return nmtools_bit_cast(to_t,from);
    }

    // number of leading zero bits ; countl_zero(0) == sizeof(T)*8
    template <typename T, enable_if_t<is_unsigned_v<T> && (is_integer_v<T> || sizeof(T) > 8), int> = 0>
    constexpr auto countl_zero(T x) -> int
    {
        constexpr int w = sizeof(T)*8;
        if (x == T{0}) { return w; }
        int n = 0;
        while (!(x >> (w-1))) { x <<= 1; ++n; }
        return n;
    }

    // number of trailing zero bits ; countr_zero(0) == sizeof(T)*8
    template <typename T, enable_if_t<is_unsigned_v<T> && (is_integer_v<T> || sizeof(T) > 8), int> = 0>
    constexpr auto countr_zero(T x) -> int
    {
        constexpr int w = sizeof(T)*8;
        if (x == T{0}) { return w; }
        int n = 0;
        while (!(x & T{1})) { x >>= 1; ++n; }
        return n;
    }

    // number of set bits ( Brian Kernighan : clears lowest set bit per step )
    template <typename T, enable_if_t<is_unsigned_v<T> && (is_integer_v<T> || sizeof(T) > 8), int> = 0>
    constexpr auto popcount(T x) -> int
    {
        int n = 0;
        while (x != T{0}) { x &= x - T{1}; ++n; }
        return n;
    }

    // minimal number of bits needed to represent x ; bit_width(0) == 0
    template <typename T, enable_if_t<is_unsigned_v<T> && (is_integer_v<T> || sizeof(T) > 8), int> = 0>
    constexpr auto bit_width(T x) -> int
    {
        constexpr int w = sizeof(T)*8;
        return x == T{0} ? 0 : w - countl_zero(x);
    }

    // true iff x is a power of two ( zero is not )
    template <typename T, enable_if_t<is_unsigned_v<T> && (is_integer_v<T> || sizeof(T) > 8), int> = 0>
    constexpr auto has_single_bit(T x) -> bool
    {
        return x != T{0} && (x & (x - T{1})) == T{0};
    }

    // largest power of two <= x ; bit_floor(0) == 0
    template <typename T, enable_if_t<is_unsigned_v<T> && (is_integer_v<T> || sizeof(T) > 8), int> = 0>
    constexpr auto bit_floor(T x) -> T
    {
        return x == T{0} ? T{0} : static_cast<T>(T{1} << (bit_width(x)-1));
    }

    // smallest power of two >= x ; bit_ceil(0) == 1 ; overflow ( std throws )
    // returns 0 : inputs in ( 2^(w-1) , max ]
    template <typename T, enable_if_t<is_unsigned_v<T> && (is_integer_v<T> || sizeof(T) > 8), int> = 0>
    constexpr auto bit_ceil(T x) -> T
    {
        if (x <= T{1}) { return T{1}; }
        auto w = bit_width(static_cast<T>(x - T{1}));
        return w >= static_cast<int>(sizeof(T)*8) ? T{0} : static_cast<T>(T{1} << w);
    }
}

#endif // NMTOOLS_UTL_BIT_HPP
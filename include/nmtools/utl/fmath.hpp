#ifndef NMTOOLS_UTL_FMATH_HPP
#define NMTOOLS_UTL_FMATH_HPP

#include "nmtools/utl/tuple.hpp"
#include "nmtools/utl/bit.hpp"
#include "nmtools/meta/common.hpp"
#include "nmtools/meta/bits/traits/is_num.hpp"
#include "nmtools/meta/bits/traits/is_signed.hpp"
#include "nmtools/meta/bits/transform/conditional.hpp"
#include "nmtools/meta/bits/transform/get_bias.hpp"
#include "nmtools/meta/bits/transform/num_exponent_bits.hpp"
#include "nmtools/meta/bits/transform/num_mantissa_bits.hpp"

namespace nmtools::meta
{
    namespace detail
    {
        // number of radix digits representable in base 10 without change
        template <typename T>
        constexpr int digits10_of(T m)
        {
            int d = 0;
            while (m >= 10) { m /= 10; d++; }
            return d;
        }

        template <typename T>
        constexpr T int_min()
        {
            if constexpr (is_signed_v<T>) {
                constexpr auto num_bits = sizeof(T) * 8;
                static_assert(num_bits <= 64, "numeric_limits: unsupported integer width");
                return static_cast<T>(uint64_t{1} << (num_bits - 1));
            } else {
                return T(0);
            }
        }

        template <typename T>
        constexpr T int_max()
        {
            constexpr auto t_size = sizeof(T);
            if constexpr (!is_signed_v<T>) {
                if constexpr (t_size == 1) {
                    return static_cast<T>(0xFFu);
                } else if constexpr (t_size == 2) {
                    return static_cast<T>(0xFFFFu);
                } else if constexpr (t_size == 4) {
                    return static_cast<T>(0xFFFFFFFFu);
                } else if constexpr (t_size == 8) {
                    return static_cast<T>(0xFFFFFFFFFFFFFFFFull);
                } else {
                    static_assert(t_size != 16, "numeric_limits: unsupported integer width");
                    return T(0);
                }
            } else {
                if constexpr (t_size == 1) {
                    return static_cast<T>(0x7F);
                } else if constexpr (t_size == 2) {
                    return static_cast<T>(0x7FFF);
                } else if constexpr (t_size == 4) {
                    return static_cast<T>(0x7FFFFFFF);
                } else if constexpr (t_size == 8) {
                    return static_cast<T>(0x7FFFFFFFFFFFFFFFll);
                } else {
                    static_assert(t_size != 16, "numeric_limits: unsupported integer width");
                    return T(0);
                }
            }
        }
    } // detail

    /********************************************************************* */
    /* integers ( and bool/char through the same bit logic )               */
    /********************************************************************* */

    template <typename T>
    struct numeric_limits
    {
        static constexpr bool is_specialized = true;
        static constexpr bool is_signed = is_signed_v<T>;
        static constexpr bool is_integer = true;
        static constexpr bool is_exact = true;
        static constexpr bool is_bounded = true;
        static constexpr bool is_modulo = !is_signed_v<T>;
        static constexpr bool is_iec559 = false;
        static constexpr bool has_infinity = false;
        static constexpr bool has_quiet_NaN = false;
        static constexpr bool has_signaling_NaN = false;
        static constexpr bool traps = false;
        static constexpr bool tininess_before = false;

        static constexpr int radix = 2;
        static constexpr int digits = static_cast<int>(sizeof(T) * 8) - (is_signed_v<T> ? 1 : 0);
        static constexpr int digits10 = detail::digits10_of(detail::int_max<T>());
        // std mandates 0 for exact types
        static constexpr int max_digits10 = 0;
        static constexpr int max_exponent = 0;
        static constexpr int max_exponent10 = 0;
        static constexpr int min_exponent = 0;
        static constexpr int min_exponent10 = 0;

        static constexpr T lowest()
        {
            if constexpr (is_signed_v<T>) {
                return min();
            } else {
                return T(0);
            }
        }

        static constexpr T min() { return detail::int_min<T>(); }
        static constexpr T max() { return detail::int_max<T>(); }
    };
}

namespace nmtools::meta
{
    template <nm_size_t bits>
    struct get_uint;

    template <nm_size_t bits>
    struct get_int;

    /********************************************************************* */

    template <>
    struct get_uint<32>
    {
        using type = uint32_t;
    };

    template <>
    struct get_int<32>
    {
        using type = int32_t;
    };

    /********************************************************************* */

    template <>
    struct get_uint<64>
    {
        using type = uint64_t;
    };

    template <>
    struct get_int<64>
    {
        using type = int64_t;
    };

    template<>
    struct get_uint<16>
    {
        using type = uint16_t;
    };

    template<>
    struct get_int<16>
    {
        using type = int16_t;
    };
    
    /********************************************************************* */

    #ifdef NMTOOLS_HAS_FLOAT16

    template <>
    struct num_exponent_bits<float16_t>
    {
        static constexpr auto value = 5;
    };

    template <>
    struct num_mantissa_bits<float16_t>
    {
        static constexpr auto value = 10;
    };

    template <>
    struct get_bias<float16_t>
    {
        static constexpr auto value = 15;
    };

    #endif // NMTOOLS_HAS_FLOAT16

    /********************************************************************* */

    /*
     * long double format traits , derived from the compiler-predefined
     * __LDBL_MANT_DIG__ . Supported IEEE representations :
     *   53  -> long double == double        ( aarch64 , msvc-style )
     *   64  -> x86/m68k 80-bit extended     ( stored padded in 12/16 bytes )
     *   113 -> IEEE binary128               ( ppc64le , some riscv )
     */
    #if defined(__LDBL_MANT_DIG__) && \
        ( defined(__SIZEOF_INT128__) || __LDBL_MANT_DIG__ == 53 )
        #if __LDBL_MANT_DIG__ == 53 || __LDBL_MANT_DIG__ == 64 || __LDBL_MANT_DIG__ == 113
        template <> struct num_exponent_bits<long double>
        {
            static constexpr auto value = (__LDBL_MANT_DIG__ == 53) ? 11 : 15;
        };

        template <> struct num_mantissa_bits<long double>
        {
            // x86/m68k 80-bit extended stores the integer bit explicitly
            // ( J-bit ) , so stored mantissa bits == __LDBL_MANT_DIG__ ;
            // the hidden-integer formats ( binary64 alias , binary128 )
            // store precision - 1 .
            static constexpr auto value = (__LDBL_MANT_DIG__ == 64)
                ? __LDBL_MANT_DIG__
                : __LDBL_MANT_DIG__ - 1;
        };

        template <> struct get_bias<long double>
        {
            static constexpr auto value = (__LDBL_MANT_DIG__ == 53) ? 1023 : 16383;
        };

        /*
         * long double bit manipulation is usable on this target : its
         * bits fit in an available integer type . targets without it
         * ( e.g. riscv + gcc-9 : binary128 long double but no __int128 )
         * must guard utl:: fpclassify / isnan / … calls on long double
         * with this macro .
         */
        #define NMTOOLS_HAS_LONG_DOUBLE_BITOPS
        #endif // supported long double formats
    #endif // __LDBL_MANT_DIG__ usable

    #ifdef __SIZEOF_INT128__
    template <>
    struct get_uint<128>
    {
        using type = __uint128_t;
    };
    #endif // __SIZEOF_INT128__

    /********************************************************************* */

    template <auto bits>
    using get_uint_t = type_t<get_uint<bits>>;

    template <auto bits>
    using get_int_t = type_t<get_int<bits>>;
}

namespace nmtools
{
    using meta::get_uint_t;
    using meta::get_int_t;
}

namespace nmtools::utl
{
    template <typename T>
    constexpr inline T pi_v = 3.141592653589793238462643383279502884197;

    template <typename T>
    constexpr inline T ln2_v = 0.6931471805599453;

    template <typename T>
    constexpr inline T e_v = 2.718281828459045;

    template <typename T>
    constexpr inline T inv_ln2_v = 1.4426950408889634;

    template <typename T>
    constexpr inline T inv_ln10_v = 0.4342944819032518;

    /********************************************************************* */

    /*
     * Every IEEE-754 binary value falls in exactly one class :
     *   zero      : exponent field all zeroes , mantissa field all zeroes
     *   subnormal : exponent field all zeroes , mantissa field non-zero
     *   normal    : anything with a non-zero , non-all-ones exponent field
     *   infinite  : exponent field all ones , mantissa field all zeroes
     *   nan       : exponent field all ones , mantissa field non-zero
     * Sign is orthogonal to the class ( use signbit for it ) .
     */
    enum class float_class { zero , subnormal , normal , infinite , nan };

    namespace detail {
        /*
         * Number of stored mantissa bits that decide NaN vs Infinity .
         * Usually that is the whole stored mantissa , but x86/m68k 80-bit
         * extended keeps an explicit integer bit ( J-bit ) on top of the
         * 63-bit fraction . Hardware and glibc ignore J when distinguishing
         * NaN from Infinity : all-ones exponent with fraction(63) == 0 is
         * infinity even when J is set , and clang does emit +inf exactly that
         * way ( 7fff80000000000000 ) . So the NaN test must exclude J .
         */
        template <typename T>
        inline constexpr int fp_nan_mantissa_bits_v = num_mantissa_bits_v<T>;

        #if defined(__LDBL_MANT_DIG__) && (__LDBL_MANT_DIG__ == 64)
        template <>
        inline constexpr int fp_nan_mantissa_bits_v<long double> = 63;
        #endif // x86/m68k 80-bit extended long double
    } // namespace detail

    template <typename T , enable_if_t<is_floating_point_v<T>,int> = 0>
    constexpr float_class fpclassify(T x)
    {
        using uint_t = get_uint_t<sizeof(T)*8>;
        auto bits = utl::bit_cast<uint_t>(x);

        constexpr auto mantissa_bits = num_mantissa_bits_v<T>;
        constexpr uint_t mantissa_mask  = (uint_t{1} << mantissa_bits) - 1;
        constexpr uint_t nan_mask       = (uint_t{1} << detail::fp_nan_mantissa_bits_v<T>) - 1;
        constexpr uint_t exponent_mask  = (uint_t{1} << num_exponent_bits_v<T>) - 1;

        auto exponent_field = (bits >> mantissa_bits) & exponent_mask;

        if (exponent_field == exponent_mask) {
            auto nan_field = bits & nan_mask;
            return nan_field ? float_class::nan : float_class::infinite;
        } else if (exponent_field == 0) {
            auto mantissa_field = bits & mantissa_mask;
            return mantissa_field ? float_class::subnormal : float_class::zero;
        } else {
            return float_class::normal;
        }
    }

    template <typename T , enable_if_t<is_floating_point_v<T>,int> = 0>
    constexpr bool isnan(T x)
    {
        return fpclassify(x) == float_class::nan;
    }

    template <typename T , enable_if_t<is_floating_point_v<T>,int> = 0>
    constexpr bool isinf(T x)
    {
        return fpclassify(x) == float_class::infinite;
    }

    template <typename T , enable_if_t<is_floating_point_v<T>,int> = 0>
    constexpr bool isfinite(T x)
    {
        auto c = fpclassify(x);
        return c != float_class::nan && c != float_class::infinite;
    }

    template <typename T , enable_if_t<is_floating_point_v<T>,int> = 0>
    constexpr bool isnormal(T x)
    {
        return fpclassify(x) == float_class::normal;
    }

    template <typename T>
    constexpr auto abs(T t)
    {
        if (t < 0) {
            return -t;
        } else {
            return t;
        }
    }

    template <typename T>
    constexpr
    auto get_exponent_bits(T x)
    {
        using uint_t = get_uint_t<sizeof(T)*8>;
        uint_t bits = utl::bit_cast<uint_t>(x);

        auto shifted_bits = bits >> num_mantissa_bits_v<T>;

        auto exponent_field = shifted_bits & ((1 << num_exponent_bits_v<T>) - 1);

        int32_t actual_exponent = exponent_field - get_bias_v<T>;

        return actual_exponent;
    }

    template <typename T>
    constexpr
    auto signbit(T x)
    {
        using uint_t = get_uint_t<sizeof(T)*8>;

        uint_t bits = utl::bit_cast<uint_t>(x);

        constexpr auto mantissa_shift = num_mantissa_bits_v<T>;
        constexpr auto mantissa_mask  = ((uint_t)1 << mantissa_shift) - 1;
        constexpr auto exponent_mask  = ((uint_t)1 << num_exponent_bits_v<T>) - 1;

        uint_t sign_bit = bits & ~(mantissa_mask | (exponent_mask << mantissa_shift));

        return static_cast<bool>(sign_bit);
    }

    template <typename T>
    constexpr
    auto copysign(T x, T y)
    {
        using uint_t = get_uint_t<sizeof(T)*8>;
        auto x_bits = utl::bit_cast<uint_t>(x);
        auto y_bits = utl::bit_cast<uint_t>(y);

        // sign lives at bit p+e , NOT W-1 : on padded formats ( x86 long
        // double : W=128 but p+e=79 ) a W-1 mask would hit padding .
        constexpr uint_t sign_mask = static_cast<uint_t>(1) << (num_mantissa_bits_v<T> + num_exponent_bits_v<T>);

        auto mag_x = static_cast<uint_t>(x_bits & (~sign_mask));
        auto sgn_y = static_cast<uint_t>(y_bits & sign_mask);

        auto result_bits = static_cast<uint_t>(mag_x | sgn_y);

        return utl::bit_cast<T>(result_bits);
    }

    #ifndef NMTOOLS_FP_ILOGB0
    #define NMTOOLS_FP_ILOGB0 nmtools::meta::numeric_limits<int32_t>::min()
    #endif

    #ifndef NMTOOLS_FP_ILOGBINF
    #define NMTOOLS_FP_ILOGBINF nmtools::meta::numeric_limits<int32_t>::max()
    #endif

    #ifndef NMTOOLS_FP_ILOGBNAN
    #define NMTOOLS_FP_ILOGBNAN nmtools::meta::numeric_limits<int32_t>::min()
    #endif

    template <typename T>
    constexpr
    auto ilogb(T x)
    {
        using uint_t = get_uint_t<sizeof(T)*8>;
        auto cls = fpclassify(x);
        if (cls == float_class::zero) {
            return NMTOOLS_FP_ILOGB0;
        } else if (cls == float_class::infinite) {
            return NMTOOLS_FP_ILOGBINF;
        } else if (cls == float_class::nan) {
            return NMTOOLS_FP_ILOGBNAN;
        }
        auto bits = utl::bit_cast<uint_t>(x);

        constexpr auto mantissa_shift = num_mantissa_bits_v<T>;
        constexpr auto exponent_mask  = ((uint_t)1 << num_exponent_bits_v<T>) - 1;

        uint_t exp_bits = (bits >> mantissa_shift) & exponent_mask;


        [[maybe_unused]]
        uint_t F = bits & ((static_cast<uint_t>(1) << mantissa_shift)-1);
        constexpr auto bias = get_bias_v<T>;

        if (cls == float_class::normal) {
            return static_cast<int32_t>(exp_bits) - bias;
        } else {
            // subnormal
            constexpr auto W = sizeof(T) * 8;
            return static_cast<int32_t>(W - countl_zero(F) - bias - mantissa_shift);
        }
    }

    template <typename T>
    constexpr
    auto trunc(T x)
    {
        using uint_t = get_uint_t<sizeof(T)*8>;
        auto bits = utl::bit_cast<uint_t>(x);

        int raw_exp = (bits >> num_mantissa_bits_v<T>) & (((uint_t)1 << num_exponent_bits_v<T>) - 1);
        int exp = raw_exp - get_bias_v<T>;

        if (exp < 0) {
            uint_t sign_bit = bits & ((uint_t)1 << (sizeof(T)*8 - 1));
            return utl::bit_cast<T>(sign_bit);
        }

        if (exp >= num_mantissa_bits_v<T>) {
            return x;
        }

        int fraction_bits = num_mantissa_bits_v<T> - exp;
        uint_t mask = ~(((uint_t)1 << fraction_bits) - 1);

        auto masked = (bits & mask);
        return utl::bit_cast<T>( masked);
    }

    template <typename T>
    constexpr auto floor(T x)
    {
        if (!utl::isfinite(x)) {
            return x;
        }
        auto t = utl::trunc(x);
        return (x < t) ? static_cast<T>(t-1) : t;
    }

    template <typename T>
    constexpr auto ceil(T x)
    {
        if (!utl::isfinite(x)) {
            return x;
        }
        auto t = utl::trunc(x);
        return (x > t) ? static_cast<T>(t+1) : t;
    }

    template <typename T>
    constexpr auto round(T x)
    {
        return (x >= 0) ? floor(x + T(0.5)) : ceil(x - T(0.5));
    }

    // TODO: generalize pow
    template <typename T>
    constexpr auto pow(T t, nm_size_t k)
    {
        auto res = T{1};
        for (nm_size_t i=0; i<k; i++) {
            res = res * t;
        }
        return res;
    }

    template <typename T>
    constexpr auto frexp(T num, int32_t* exp)
    {
        using uint_t = get_uint_t<sizeof(T)*8>;

        auto bits = utl::bit_cast<uint_t>(num);

        constexpr auto mantissa_shift = num_mantissa_bits_v<T>;
        constexpr auto mantissa_mask  = ((uint_t)1 << mantissa_shift) - 1;
        constexpr auto exponent_mask  = ((uint_t)1 << num_exponent_bits_v<T>) - 1;

        if (num == T(0)) {
            if (exp) {
                *exp = 0;
            }
            return T(0);
        } else if (utl::isnan(num)) {
            if (exp) {
                *exp = 0;
            }
            return num;
        } else if (utl::isinf(num)) {
            if (exp) {
                *exp = 0;
            }
            return num;
        } else if (!utl::isnormal(num)) {
            int32_t m_exp = {};
            auto p = mantissa_shift;
            // cast back to T : on types narrower than int ( e.g. __fp16 )
            // the multiply promotes to float , which would otherwise make
            // this recursion deduce a different auto return type .
            auto m = frexp(static_cast<T>(num * utl::pow(T{2},p)), &m_exp);
            if (exp) {
                *exp = m_exp - p;
            }
            return m;
        }

        int raw_exp = (bits >> mantissa_shift) & exponent_mask;

        // check if inf or nan
        if (raw_exp == exponent_mask) {
            if (exp) {
                *exp = 0;
                return num;
            }
        }

        if (exp) {
            *exp = raw_exp - get_bias_v<T> + 1;
        }
        uint_t new_exp_bits = get_bias_v<T> - 1;
        uint_t mantissa = bits & mantissa_mask;
        uint_t sign_bit = bits & ~(mantissa_mask | (exponent_mask << mantissa_shift));
        bits = sign_bit | (new_exp_bits << num_mantissa_bits_v<T>) | mantissa;

        return utl::bit_cast<T>(bits);
    }

    template <typename T>
    constexpr
    auto ldexp(T x, int32_t exp)
    {
        [[maybe_unused]]
        constexpr auto mantissa_shift = num_mantissa_bits_v<T>;
        constexpr auto W = sizeof(T)*8;

        if (x == T(0) || exp == 0) {
            return x;
        } else if (utl::isinf(x)) {
            return x;
        } else if (utl::isnan(x)) {
            return x;
        } else if (!utl::isnormal(x)) {
            // cast back to T : narrow types promote to float in the
            // multiply , breaking auto return deduction ( see frexp ) .
            return ldexp(static_cast<T>(x * pow(T{2},mantissa_shift)), exp-mantissa_shift);
        }

        using uint_t = get_uint_t<W>;

        uint_t bits = utl::bit_cast<uint_t>(x);

        constexpr auto mask = ((uint_t)1 << num_exponent_bits_v<T>) - 1;
        constexpr auto sign_mask = static_cast<uint_t>(1) << (num_mantissa_bits_v<T> + num_exponent_bits_v<T>);

        int32_t current_exp = (bits >> mantissa_shift) & mask;
        int32_t new_exp = current_exp + exp;

        if (new_exp >= (int32_t)mask) {
            return static_cast<T>(copysign<T>(meta::numeric_limits<T>::infinity(),x));
        } else if (new_exp <= 0) {
            using int_t = get_int_t<W>;
            auto shift = (1 - new_exp);
            if ((int_t)shift >= (int_t)W) {
                return copysign<T>(T{0},x);
            }
            uint_t signbit = bits & sign_mask;
            uint_t F = bits & ((static_cast<uint_t>(1) << mantissa_shift)-1);
            auto F2 = (F | (uint_t{1} << mantissa_shift)) >> shift;
            return (F2 == 0 ? copysign<T>(T{0},x) : utl::bit_cast<T>(static_cast<uint_t>(signbit | F2)));
        }

        bits &= ~(mask << mantissa_shift);
        bits |= (static_cast<uint_t>(new_exp) << mantissa_shift);

        return utl::bit_cast<T>(bits);
    }

    template <typename T>
    constexpr auto frexp(T num)
    {
        int32_t e = {};
        auto m = utl::frexp(num,&e);
        return utl::tuple{m,e};
    }

    template <typename T>
    constexpr
    auto fmod(T x, T y)
    {
        if (utl::isinf(x) || utl::isnan(x)) {
            return meta::numeric_limits<T>::quiet_NaN();
        }

        auto y_cls = fpclassify(y);
        auto x_cls = fpclassify(x);
        if ((y_cls == float_class::zero) || (y_cls == float_class::nan)) {
            return meta::numeric_limits<T>::quiet_NaN();
        } else if ((y_cls == float_class::infinite) && (x_cls != float_class::infinite)) {
            return x;
        }

        auto is_negative = utl::signbit(x);
        x = utl::abs(x);
        y = utl::abs(y);

        if (x < y) {
            return is_negative ? -x : x;
        }
        if (x == y) {
            return is_negative ? -T(0) : T(0);
        }

        auto exp_x = utl::ilogb(x);
        auto exp_y = utl::ilogb(y);
        int n = exp_x - exp_y;

        auto scaled_y = utl::ldexp(y,n);

        for (int i=0; i<=n; i++) {
            if (x >= scaled_y) {
                x -= scaled_y;
            }
            scaled_y *= T(0.5);
        }

        return is_negative ? -x : x;
    }

    template <typename T>
    constexpr
    auto remainder(T x, T y)
    {
        if (utl::isinf(x) || utl::isnan(x)) {
            return meta::numeric_limits<T>::quiet_NaN();
        }

        auto y_cls = fpclassify(y);
        auto x_cls = fpclassify(x);
        if ((y_cls == float_class::zero) || (y_cls == float_class::nan)) {
            return meta::numeric_limits<T>::quiet_NaN();
        } else if ((y_cls == float_class::infinite) && (x_cls != float_class::infinite)) {
            return x;
        }

        auto is_negative = utl::signbit(x);

        x = utl::abs(x);
        y = utl::abs(y);

        auto half_y = y / 2;

        if (x < half_y) {
            return is_negative ? -x : x;
        }

        auto exp_x = utl::ilogb(x);
        auto exp_y = utl::ilogb(y);
        auto n = exp_x - exp_y;

        int parity = 0;
        auto scaled_y = utl::ldexp(y,n);

        for (int i=n; i>=0; i--) {
            if (x >= scaled_y) {
                x -= scaled_y;
                if (i == 0) {
                    parity = 1;
                }
            }
            scaled_y /= 2;
        }

        if (x > half_y) {
            x -= y;
        } else if (x == half_y && parity) {
            x -= y;
        }

        return is_negative ? -x : x;
    }

    template <typename T, typename U=float>
    constexpr auto sqrt(T x, U tol=U{1e-16}, nm_size_t max_iter=25)
    {
        auto cls = fpclassify(x);
        if (cls == float_class::zero) {
            return x;
        }
        if (cls == float_class::infinite) {
            return x;
        }
        if (utl::signbit(x)) {
            return meta::numeric_limits<T>::quiet_NaN();
        }
        auto mk_pair = utl::frexp(x);
        auto m = get<0>(mk_pair);
        auto k = get<1>(mk_pair);
        if (k % 2) {
            m *= 2;
            k -= 1;
        }
        T guess = m * T(0.5);

        for (nm_size_t i=0; (i<max_iter); i++) {
            auto next_guess = T(0.5) * (guess + (m/guess));

            auto done = utl::abs(guess - next_guess) < tol;
            guess = next_guess;

            if (done) {
                break;
            }
        }
        auto result = ldexp(guess,k/2);
        return result;
    }
}

#endif // NMTOOLS_UTL_FMATH_HPP
#include "nmtools/meta/bits/transform/numeric_limits.hpp"
#include "nmtools/testing/doctest.hpp"

#include <limits>
#include <cmath>
#include <type_traits>

template <typename T>
using remove_cvref_t = typename std::remove_cv<typename std::remove_reference<T>::type>::type;

// Every member of nmtools::numeric_limits<T> must agree with
// std::numeric_limits<remove_cvref_t<T>> for the supported types .
// static_asserts check the compile-time contract ; CHECKs re-check at
// runtime so failures name the member instead of vanishing into a
// template error wall .

#define ML numeric_limits
#define STD std::numeric_limits

#define COMPARE_MEMBERS(T) \
    static_assert(ML<T>::is_specialized == STD<remove_cvref_t<T>>::is_specialized, #T " is_specialized"); \
    static_assert(ML<T>::is_signed     == STD<remove_cvref_t<T>>::is_signed, #T " is_signed"); \
    static_assert(ML<T>::is_integer    == STD<remove_cvref_t<T>>::is_integer, #T " is_integer"); \
    static_assert(ML<T>::is_exact      == STD<remove_cvref_t<T>>::is_exact, #T " is_exact"); \
    static_assert(ML<T>::is_bounded    == STD<remove_cvref_t<T>>::is_bounded, #T " is_bounded"); \
    static_assert(ML<T>::is_modulo     == STD<remove_cvref_t<T>>::is_modulo, #T " is_modulo"); \
    static_assert(ML<T>::is_iec559     == STD<remove_cvref_t<T>>::is_iec559, #T " is_iec559"); \
    static_assert(ML<T>::has_infinity  == STD<remove_cvref_t<T>>::has_infinity, #T " has_infinity"); \
    static_assert(ML<T>::has_quiet_NaN == STD<remove_cvref_t<T>>::has_quiet_NaN, #T " has_quiet_NaN"); \
    static_assert(ML<T>::has_signaling_NaN == STD<remove_cvref_t<T>>::has_signaling_NaN, #T " has_signaling_NaN"); \
    static_assert(ML<T>::radix         == STD<remove_cvref_t<T>>::radix, #T " radix"); \
    static_assert(ML<T>::digits        == STD<remove_cvref_t<T>>::digits, #T " digits"); \
    static_assert(ML<T>::digits10      == STD<remove_cvref_t<T>>::digits10, #T " digits10"); \
    static_assert(ML<T>::max_digits10  == STD<remove_cvref_t<T>>::max_digits10, #T " max_digits10"); \
    static_assert(ML<T>::min_exponent  == STD<remove_cvref_t<T>>::min_exponent, #T " min_exponent"); \
    static_assert(ML<T>::min_exponent10 == STD<remove_cvref_t<T>>::min_exponent10, #T " min_exponent10"); \
    static_assert(ML<T>::max_exponent  == STD<remove_cvref_t<T>>::max_exponent, #T " max_exponent"); \
    static_assert(ML<T>::max_exponent10 == STD<remove_cvref_t<T>>::max_exponent10, #T " max_exponent10"); \
    CHECK( ML<T>::lowest() == STD<remove_cvref_t<T>>::lowest() ); \
    CHECK( ML<T>::min()    == STD<remove_cvref_t<T>>::min() ); \
    CHECK( ML<T>::max()    == STD<remove_cvref_t<T>>::max() );

namespace nmtools
{

TEST_CASE("numeric_limits(integers)" * doctest::test_suite("utl::numeric_limits"))
{
    COMPARE_MEMBERS(int8_t)
    COMPARE_MEMBERS(int16_t)
    COMPARE_MEMBERS(int32_t)
    COMPARE_MEMBERS(int64_t)
    COMPARE_MEMBERS(uint8_t)
    COMPARE_MEMBERS(uint16_t)
    COMPARE_MEMBERS(uint32_t)
    COMPARE_MEMBERS(uint64_t)
    COMPARE_MEMBERS(bool)
    COMPARE_MEMBERS(char)
    COMPARE_MEMBERS(signed char)
    COMPARE_MEMBERS(unsigned char)

    // spot values , spelled out for readability
    static_assert(numeric_limits<int8_t>::min() == -128, "int8 min");
    static_assert(numeric_limits<int8_t>::max() == 127, "int8 max");
    static_assert(numeric_limits<uint8_t>::max() == 255, "uint8 max");
    static_assert(numeric_limits<int32_t>::lowest() == (-2147483647 - 1), "int32 lowest");
    static_assert(numeric_limits<uint64_t>::max() == 18446744073709551615ull, "uint64 max");
    static_assert(numeric_limits<bool>::min() == false, "bool min");
    static_assert(numeric_limits<bool>::max() == true, "bool max");
}

TEST_CASE("numeric_limits(float)" * doctest::test_suite("utl::numeric_limits"))
{
    COMPARE_MEMBERS(float)

    // the historical bug : min()/max() used to be -inf/+inf
    CHECK( numeric_limits<float>::min() > 0.0f );
    CHECK( numeric_limits<float>::min() != -numeric_limits<float>::infinity() );
    CHECK( numeric_limits<float>::max() != numeric_limits<float>::infinity() );
    CHECK( std::isfinite(numeric_limits<float>::max()) );
    CHECK( numeric_limits<float>::lowest() == -numeric_limits<float>::max() );

    // exact IEEE binary32 values
    static_assert(numeric_limits<float>::max() == 0x1.fffffep+127f, "float max");
    static_assert(numeric_limits<float>::min() == 0x1.0p-126f, "float min (normalized)");
    static_assert(numeric_limits<float>::denorm_min() == 0x1.0p-149f, "float denorm_min");
    static_assert(numeric_limits<float>::epsilon() == 0x1.0p-23f, "float epsilon");
    static_assert(numeric_limits<float>::digits == 24, "float digits");
}

TEST_CASE("numeric_limits(double)" * doctest::test_suite("utl::numeric_limits"))
{
    COMPARE_MEMBERS(double)

    static_assert(numeric_limits<double>::max() == 0x1.fffffffffffffp+1023, "double max");
    static_assert(numeric_limits<double>::min() == 0x1.0p-1022, "double min (normalized)");
    static_assert(numeric_limits<double>::denorm_min() == 0x1.0p-1074, "double denorm_min");
    static_assert(numeric_limits<double>::epsilon() == 0x1.0p-52, "double epsilon");
    static_assert(numeric_limits<double>::digits == 53, "double digits");

    // the historical bug : double max() returned __builtin_huge_valf , a float
    static_assert(std::is_same<decltype(numeric_limits<double>::max()), double>::value, "double max must return double");
}

TEST_CASE("numeric_limits(long double)" * doctest::test_suite("utl::numeric_limits"))
{
    // the historical bug : long double fell through the integer path and
    // trapped ( no return statement )
    COMPARE_MEMBERS(long double)
}

TEST_CASE("numeric_limits(float16)" * doctest::test_suite("utl::numeric_limits"))
{
#ifdef NMTOOLS_HAS_FLOAT16
    using f16 = nmtools::float16_t;
    CHECK( numeric_limits<f16>::has_infinity );
    CHECK( numeric_limits<f16>::is_iec559 );
    CHECK( numeric_limits<f16>::digits == 11 );   // binary16 precision p = 11
    CHECK( numeric_limits<f16>::digits10 == 3 );  // verified : all 3-digit decimals round-trip
    CHECK( numeric_limits<f16>::max() == 65504.0f );
    CHECK( numeric_limits<f16>::lowest() == -65504.0f );
    CHECK( numeric_limits<f16>::min() > 0.0f );
    CHECK( numeric_limits<f16>::denorm_min() < numeric_limits<f16>::min() );
    CHECK( std::isfinite(static_cast<float>(numeric_limits<f16>::max())) );
    static_assert(numeric_limits<f16>::max() == static_cast<f16>(65504), "half max");
#else
    MESSAGE("float16_t not available on this compiler");
#endif // NMTOOLS_HAS_FLOAT16
}

TEST_CASE("numeric_limits(special values)" * doctest::test_suite("utl::numeric_limits"))
{
    SUBCASE("float")
    {
        CHECK( numeric_limits<float>::infinity() == HUGE_VALF );
        CHECK( std::isnan(numeric_limits<float>::quiet_NaN()) );
        CHECK( std::isnan(numeric_limits<float>::signaling_NaN()) );
        CHECK( -numeric_limits<float>::infinity() == -HUGE_VALF );
        CHECK( numeric_limits<float>::round_error() == 0.5f );
    }
    SUBCASE("double")
    {
        CHECK( numeric_limits<double>::infinity() == HUGE_VAL );
        CHECK( std::isnan(numeric_limits<double>::quiet_NaN()) );
        CHECK( numeric_limits<double>::round_error() == 0.5 );
    }
    SUBCASE("integer special members are absent but bounded flags hold")
    {
        CHECK_FALSE( numeric_limits<int32_t>::has_infinity );
        CHECK_FALSE( numeric_limits<int32_t>::has_quiet_NaN );
        CHECK( numeric_limits<int32_t>::is_bounded );
        CHECK_FALSE( numeric_limits<int32_t>::is_iec559 );
    }
}

TEST_CASE("numeric_limits(constexpr contexts)" * doctest::test_suite("utl::numeric_limits"))
{
    // usable in constant expressions , including NaN/infinity bit patterns
    constexpr auto fmax = numeric_limits<float>::max();
    constexpr auto finf = numeric_limits<float>::infinity();
    constexpr auto fnan = numeric_limits<float>::quiet_NaN();
    static_assert(fmax < finf, "max below infinity");
    static_assert(!(fnan == fnan), "NaN != NaN , even at compile time");

    // non-type template argument round-trip (the reason max() must be finite)
    static_assert(numeric_limits<int16_t>::max() == 32767, "usable as integral constant expression");

    // cv/ref forwarding specializations still work
    static_assert(numeric_limits<const float>::max() == numeric_limits<float>::max(), "const T");
    static_assert(numeric_limits<double&>::digits == 53, "T&");
}

} // namespace nmtools

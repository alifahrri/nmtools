#include "nmtools/utl/fmath.hpp"
#include "nmtools/utl/bit.hpp"
#include "nmtools/meta/bits/transform/numeric_limits.hpp"
#include "nmtools/testing/doctest.hpp"

#include <cmath>
#include <limits>

// TODO: increase precision
#undef NMTOOLS_TESTING_PRECISION
#define NMTOOLS_TESTING_PRECISION (1e-3)

namespace utl = nmtools::utl;

NMTOOLS_TESTING_DECLARE_CASE(utl, get_exponent_bits)
{
    NMTOOLS_TESTING_DECLARE_ARGS(case1)
    {
        float x = 1.0f;
    }
    NMTOOLS_TESTING_DECLARE_EXPECT(case1)
    {
        auto expected = 0;
    }

    NMTOOLS_TESTING_DECLARE_ARGS(case2)
    {
        float x = 2.0f;
    }
    NMTOOLS_TESTING_DECLARE_EXPECT(case2)
    {
        auto expected = 1;
    }

    NMTOOLS_TESTING_DECLARE_ARGS(case3)
    {
        float x = 0.5f;
    }
    NMTOOLS_TESTING_DECLARE_EXPECT(case3)
    {
        auto expected = -1;
    }

    NMTOOLS_TESTING_DECLARE_ARGS(case4)
    {
        float x = 8.0f;
    }
    NMTOOLS_TESTING_DECLARE_EXPECT(case4)
    {
        auto expected = 3;
    }

    NMTOOLS_TESTING_DECLARE_ARGS(case5)
    {
        float x = 0.125f;
    }
    NMTOOLS_TESTING_DECLARE_EXPECT(case5)
    {
        auto expected = -3;
    }

    NMTOOLS_TESTING_DECLARE_ARGS(case6)
    {
        float x = 6.5f;
    }
    NMTOOLS_TESTING_DECLARE_EXPECT(case6)
    {
        auto expected = 2;
    }
}

#define GET_EXPONENT_BITS_SUBCASE(case_name, ...) \
{ \
    NMTOOLS_TESTING_USE_CASE(utl, get_exponent_bits, case_name); \
    using namespace args; \
    auto result = nmtools::utl::get_exponent_bits(__VA_ARGS__); \
    NMTOOLS_ASSERT_EQUAL( result, expect::expected ); \
}

TEST_CASE("get_exponent_bits(case1)" * doctest::test_suite("utl"))
{
    GET_EXPONENT_BITS_SUBCASE(case1, x)
}

TEST_CASE("get_exponent_bits(case2)" * doctest::test_suite("utl"))
{
    GET_EXPONENT_BITS_SUBCASE(case2, x)
}

TEST_CASE("get_exponent_bits(case3)" * doctest::test_suite("utl"))
{
    GET_EXPONENT_BITS_SUBCASE(case3, x)
}

TEST_CASE("get_exponent_bits(case4)" * doctest::test_suite("utl"))
{
    GET_EXPONENT_BITS_SUBCASE(case4, x)
}

TEST_CASE("get_exponent_bits(case5)" * doctest::test_suite("utl"))
{
    GET_EXPONENT_BITS_SUBCASE(case5, x)
}

TEST_CASE("get_exponent_bits(case6)" * doctest::test_suite("utl"))
{
    GET_EXPONENT_BITS_SUBCASE(case6, x)
}

NMTOOLS_TESTING_DECLARE_CASE(utl,copysign)
{
    NMTOOLS_TESTING_DECLARE_ARGS(case1)
    {
        auto x = 5.0f;
        auto y = 2.0f;
    }
    NMTOOLS_TESTING_DECLARE_EXPECT(case1)
    {
        auto result = 5.0f;
    }

    NMTOOLS_TESTING_DECLARE_ARGS(case2)
    {
        auto x = 5.0f;
        auto y = -2.0f;
    }
    NMTOOLS_TESTING_DECLARE_EXPECT(case2)
    {
        auto result = -5.0f;
    }

    NMTOOLS_TESTING_DECLARE_ARGS(case3)
    {
        auto x = -5.0f;
        auto y = -2.0f;
    }
    NMTOOLS_TESTING_DECLARE_EXPECT(case3)
    {
        auto result = -5.0f;
    }

    NMTOOLS_TESTING_DECLARE_ARGS(case4)
    {
        auto x = -5.0f;
        auto y = 2.0f;
    }
    NMTOOLS_TESTING_DECLARE_EXPECT(case4)
    {
        auto result = 5.0f;
    }

    NMTOOLS_TESTING_DECLARE_ARGS(case5)
    {
        auto x = 0.0f;
        auto y = -1.0f;
    }
    NMTOOLS_TESTING_DECLARE_EXPECT(case5)
    {
        auto result = -0.0f;
    }

    NMTOOLS_TESTING_DECLARE_ARGS(case6)
    {
        auto x = 0.0f;
        auto y = 0.5f;
    }
    NMTOOLS_TESTING_DECLARE_EXPECT(case6)
    {
        auto result = 0.0f;
    }
}

#define COPYSIGN_SUBCASE(case_name, ...) \
{ \
    NMTOOLS_TESTING_USE_CASE(utl, copysign, case_name); \
    using namespace args; \
    auto result = nmtools::utl::copysign(__VA_ARGS__); \
    NMTOOLS_ASSERT_EQUAL( *(uint32_t*)(&result), *(uint32_t*)(&expect::result) ); \
    NMTOOLS_ASSERT_CLOSE( result, expect::result ); \
}

TEST_CASE("copysign(case1)" * doctest::test_suite("utl"))
{
    COPYSIGN_SUBCASE(case1, x, y);
}

TEST_CASE("copysign(case2)" * doctest::test_suite("utl"))
{
    COPYSIGN_SUBCASE(case2, x, y);
}

TEST_CASE("copysign(case3)" * doctest::test_suite("utl"))
{
    COPYSIGN_SUBCASE(case3, x, y);
}

TEST_CASE("copysign(case4)" * doctest::test_suite("utl"))
{
    COPYSIGN_SUBCASE(case4, x, y);
}

TEST_CASE("copysign(case5)" * doctest::test_suite("utl"))
{
    COPYSIGN_SUBCASE(case5, x, y);
}

TEST_CASE("copysign(case6)" * doctest::test_suite("utl"))
{
    COPYSIGN_SUBCASE(case6, x, y);
}

NMTOOLS_TESTING_DECLARE_CASE(utl,trunc)
{
    NMTOOLS_TESTING_DECLARE_ARGS(case1)
    {
        auto x_d = 2.7;
        auto x = static_cast<float>(x_d);
    }
    NMTOOLS_TESTING_DECLARE_EXPECT(case1)
    {
        auto expected = 2.0f;
    }

    NMTOOLS_TESTING_DECLARE_ARGS(case2)
    {
        auto x_d = -3.9;
        auto x = static_cast<float>(x_d);
    }
    NMTOOLS_TESTING_DECLARE_EXPECT(case2)
    {
        auto expected = std::trunc(args::x);
    }

    NMTOOLS_TESTING_DECLARE_ARGS(case3)
    {
        auto x_d = 16777216.0;
        auto x = static_cast<float>(x_d);
    }
    NMTOOLS_TESTING_DECLARE_EXPECT(case3)
    {
        auto expected = 16777216.0f;
    }

    NMTOOLS_TESTING_DECLARE_ARGS(case4)
    {
        auto x_d = 0.5;
        auto x = static_cast<float>(x_d);
    }
    NMTOOLS_TESTING_DECLARE_EXPECT(case4)
    {
        auto expected = 0.0f;
    }

    NMTOOLS_TESTING_DECLARE_ARGS(case5)
    {
        auto x_d = -0.8;
        auto x = static_cast<float>(x_d);
    }
    NMTOOLS_TESTING_DECLARE_EXPECT(case5)
    {
        auto expected = std::trunc(args::x);
    }

    NMTOOLS_TESTING_DECLARE_ARGS(case6)
    {
        auto x_d = 8388607.5;
        auto x = static_cast<float>(x_d);
    }
    NMTOOLS_TESTING_DECLARE_EXPECT(case6)
    {
        auto expected = 8388607.0f;
    }

    NMTOOLS_TESTING_DECLARE_ARGS(case7)
    {
        auto x_d = 4.0;
        auto x = static_cast<float>(x_d);
    }
    NMTOOLS_TESTING_DECLARE_EXPECT(case7)
    {
        auto expected = 4.0f;
    }
}

#define TRUNC_SUBCASE(case_name,...) \
SUBCASE(#case_name) \
{ \
    NMTOOLS_TESTING_USE_CASE(utl,trunc,case_name); \
    using namespace args; \
    auto result = utl::trunc(__VA_ARGS__); \
    NMTOOLS_ASSERT_CLOSE( result, expect::expected ); \
}

TEST_CASE("trunc(case1)" * doctest::test_suite("utl"))
{
    TRUNC_SUBCASE( case1, x );
    TRUNC_SUBCASE( case1, x_d );
}

TEST_CASE("trunc(case2)" * doctest::test_suite("utl"))
{
    TRUNC_SUBCASE( case2, x );
    TRUNC_SUBCASE( case2, x_d );
}

TEST_CASE("trunc(case3)" * doctest::test_suite("utl"))
{
    TRUNC_SUBCASE( case3, x );
    TRUNC_SUBCASE( case3, x_d );
}

TEST_CASE("trunc(case4)" * doctest::test_suite("utl"))
{
    TRUNC_SUBCASE( case4, x );
    TRUNC_SUBCASE( case4, x_d );
}

TEST_CASE("trunc(case5)" * doctest::test_suite("utl"))
{
    TRUNC_SUBCASE( case5, x );
    TRUNC_SUBCASE( case5, x_d );
}

TEST_CASE("trunc(case6)" * doctest::test_suite("utl"))
{
    TRUNC_SUBCASE( case6, x );
    TRUNC_SUBCASE( case6, x_d );
}

TEST_CASE("trunc(case7)" * doctest::test_suite("utl"))
{
    TRUNC_SUBCASE( case7, x );
    TRUNC_SUBCASE( case7, x_d );
}

NMTOOLS_TESTING_DECLARE_CASE(utl,fmod)
{
    NMTOOLS_TESTING_DECLARE_ARGS(case1)
    {
        auto x = 5.3f;
        auto y = 2.0f;
    }
    NMTOOLS_TESTING_DECLARE_EXPECT(case1)
    {
        // exact IEEE remainder : 5.3f (=5.30000019f) - 4 , NOT the decimal literal 1.3f
        auto expected = nmtools::utl::bit_cast<float>(0x3FA66668u);
    }

    NMTOOLS_TESTING_DECLARE_ARGS(case2)
    {
        auto x = 6.0f;
        auto y = 2.0f;
    }
    NMTOOLS_TESTING_DECLARE_EXPECT(case2)
    {
        auto expected = 0.0f;
    }

    NMTOOLS_TESTING_DECLARE_ARGS(case3)
    {
        auto x = -5.3f;
        auto y = 2.0f;
    }
    NMTOOLS_TESTING_DECLARE_EXPECT(case3)
    {
        // -( 5.3f - 4 ) ; see case1 note
        auto expected = nmtools::utl::bit_cast<float>(0xBFA66668u);
    }

    NMTOOLS_TESTING_DECLARE_ARGS(case4)
    {
        auto x = 5.3f;
        auto y = -2.0f;
    }
    NMTOOLS_TESTING_DECLARE_EXPECT(case4)
    {
        // sign follows x only ; magnitude as case1
        auto expected = nmtools::utl::bit_cast<float>(0x3FA66668u);
    }

    NMTOOLS_TESTING_DECLARE_ARGS(case5)
    {
        auto x = -5.3f;
        auto y = -2.0f;
    }
    NMTOOLS_TESTING_DECLARE_EXPECT(case5)
    {
        auto expected = nmtools::utl::bit_cast<float>(0xBFA66668u);
    }

    NMTOOLS_TESTING_DECLARE_ARGS(case6)
    {
        auto x = 1.5f;
        auto y = 10.0f;
    }
    NMTOOLS_TESTING_DECLARE_EXPECT(case6)
    {
        auto expected = 1.5f;
    }

    NMTOOLS_TESTING_DECLARE_ARGS(case7)
    {
        auto x = 100.3f;
        auto y = 7.0f;
    }
    NMTOOLS_TESTING_DECLARE_EXPECT(case7)
    {
        // exact : 100.3f (=100.30000305f) - 98 , NOT the decimal literal 2.3f
        auto expected = nmtools::utl::bit_cast<float>(0x40133340u);
    }
}

#define FMOD_SUBCASE(case_name, ...) \
SUBCASE(#case_name) \
{ \
    NMTOOLS_TESTING_USE_CASE(utl,fmod,case_name); \
    using namespace args; \
    auto result = nmtools::utl::fmod(__VA_ARGS__); \
    NMTOOLS_ASSERT_EQUAL( *(uint32_t*)&result, *(uint32_t*)&expect::expected ); \
    NMTOOLS_ASSERT_CLOSE( result, expect::expected ); \
}

TEST_CASE("fmod(case1)" * doctest::test_suite("utl"))
{
    FMOD_SUBCASE( case1, x, y );
}

TEST_CASE("fmod(case2)" * doctest::test_suite("utl"))
{
    FMOD_SUBCASE( case2, x, y );
}

TEST_CASE("fmod(case3)" * doctest::test_suite("utl"))
{
    FMOD_SUBCASE( case3, x, y );
}

TEST_CASE("fmod(case4)" * doctest::test_suite("utl"))
{
    FMOD_SUBCASE( case4, x, y );
}

TEST_CASE("fmod(case5)" * doctest::test_suite("utl"))
{
    FMOD_SUBCASE( case5, x, y );
}

TEST_CASE("fmod(case6)" * doctest::test_suite("utl"))
{
    FMOD_SUBCASE( case6, x, y );
}

TEST_CASE("fmod(case7)" * doctest::test_suite("utl"))
{
    FMOD_SUBCASE( case7, x, y );
}

NMTOOLS_TESTING_DECLARE_CASE(utl,frexp)
{
    NMTOOLS_TESTING_DECLARE_ARGS(case1)
    {
        auto x_f = 8.0f;
        auto x_d = 8.0;

        #ifdef NMTOOLS_HAS_FLOAT16
        auto x_h = static_cast<float16_t>(x_f);
        #endif
    }
    NMTOOLS_TESTING_DECLARE_EXPECT(case1)
    {
        auto fraction = 0.5;
        auto exp = 4;
    }

    NMTOOLS_TESTING_DECLARE_ARGS(case2)
    {
        auto x_f = 5.3f;
        auto x_d = 5.3;

        #ifdef NMTOOLS_HAS_FLOAT16
        auto x_h = static_cast<float16_t>(x_f);
        #endif
    }
    NMTOOLS_TESTING_DECLARE_EXPECT(case2)
    {
        auto fraction = 0.66250;
        auto exp = 3;
    }

    NMTOOLS_TESTING_DECLARE_ARGS(case3)
    {
        auto x_f = 0.5f;
        auto x_d = 0.5;

        #ifdef NMTOOLS_HAS_FLOAT16
        auto x_h = static_cast<float16_t>(x_f);
        #endif
    }
    NMTOOLS_TESTING_DECLARE_EXPECT(case3)
    {
        auto fraction = 0.5;
        auto exp = 0;
    }

    NMTOOLS_TESTING_DECLARE_ARGS(case4)
    {
        auto x_f = 100.f;
        auto x_d = 100.;

        #ifdef NMTOOLS_HAS_FLOAT16
        auto x_h = static_cast<float16_t>(x_f);
        #endif
    }
    NMTOOLS_TESTING_DECLARE_EXPECT(case4)
    {
        auto fraction = 0.78125;
        auto exp = 7;
    }

    NMTOOLS_TESTING_DECLARE_ARGS(case5)
    {
        auto x_f = -12.0f;
        auto x_d = -12.0;

        #ifdef NMTOOLS_HAS_FLOAT16
        auto x_h = static_cast<float16_t>(x_f);
        #endif
    }
    NMTOOLS_TESTING_DECLARE_EXPECT(case5)
    {
        auto fraction = -0.75;
        auto exp = 4;
    }

    NMTOOLS_TESTING_DECLARE_ARGS(case6)
    {
        auto x_f = 0.0f;
        auto x_d = 0.0;

        #ifdef NMTOOLS_HAS_FLOAT16
        auto x_h = static_cast<float16_t>(x_f);
        #endif
    }
    NMTOOLS_TESTING_DECLARE_EXPECT(case6)
    {
        auto fraction = 0.;
        auto exp = 0;
    }
}

#define FREXP_SUBCASE(case_name, x) \
{ \
    NMTOOLS_TESTING_USE_CASE(utl,frexp,case_name); \
    using namespace args; \
    int exp; \
    auto result = nmtools::utl::frexp(x,&exp); \
    NMTOOLS_ASSERT_EQUAL( exp, expect::exp ); \
    NMTOOLS_ASSERT_CLOSE( result, expect::fraction ); \
}

TEST_CASE("frexp(case1)" * doctest::test_suite("utl"))
{
    FREXP_SUBCASE( case1, x_f );
    FREXP_SUBCASE( case1, x_d );

    #ifdef NMTOOLS_HAS_FLOAT16
    FREXP_SUBCASE( case1, x_h );
    #endif
}

TEST_CASE("frexp(case2)" * doctest::test_suite("utl"))
{
    FREXP_SUBCASE( case2, x_f );
    FREXP_SUBCASE( case2, x_d );

    #ifdef NMTOOLS_HAS_FLOAT16
    FREXP_SUBCASE( case1, x_h );
    #endif
}

TEST_CASE("frexp(case3)" * doctest::test_suite("utl"))
{
    FREXP_SUBCASE( case3, x_f );
    FREXP_SUBCASE( case3, x_d );

    #ifdef NMTOOLS_HAS_FLOAT16
    FREXP_SUBCASE( case1, x_h );
    #endif
}

TEST_CASE("frexp(case4)" * doctest::test_suite("utl"))
{
    FREXP_SUBCASE( case4, x_f );
    FREXP_SUBCASE( case4, x_d );

    #ifdef NMTOOLS_HAS_FLOAT16
    FREXP_SUBCASE( case1, x_h );
    #endif
}

TEST_CASE("frexp(case5)" * doctest::test_suite("utl"))
{
    FREXP_SUBCASE( case5, x_f );
    FREXP_SUBCASE( case5, x_d );

    #ifdef NMTOOLS_HAS_FLOAT16
    FREXP_SUBCASE( case1, x_h );
    #endif
}

TEST_CASE("frexp(case6)" * doctest::test_suite("utl"))
{
    FREXP_SUBCASE( case6, x_f );
    FREXP_SUBCASE( case6, x_d );

    #ifdef NMTOOLS_HAS_FLOAT16
    FREXP_SUBCASE( case1, x_h );
    #endif
}

NMTOOLS_TESTING_DECLARE_CASE(utl,ldexp)
{
    NMTOOLS_TESTING_DECLARE_ARGS(case1)
    {
        auto val_d = 5.3;
        auto val_f = 5.3f;
        int exponent = 4;
        #ifdef NMTOOLS_HAS_FLOAT16
        auto val_h = static_cast<float16_t>(val_f);
        #endif
    }
    NMTOOLS_TESTING_DECLARE_EXPECT(case1)
    {
        auto res_d = std::ldexp(args::val_d,args::exponent);
        auto res_f = std::ldexp(args::val_f,args::exponent);
        #ifdef NMTOOLS_HAS_FLOAT16
        auto res_h = std::ldexp((float)args::val_h,args::exponent);
        #endif // NMTOOLS_HAS_FLOAT16
    }

    NMTOOLS_TESTING_DECLARE_ARGS(case2)
    {
        auto val_d = -1.5;
        auto val_f = -1.5f;
        int exponent = -2;
        #ifdef NMTOOLS_HAS_FLOAT16
        auto val_h = static_cast<float16_t>(val_f);
        #endif
    }
    NMTOOLS_TESTING_DECLARE_EXPECT(case2)
    {
        auto res_d = std::ldexp(args::val_d,args::exponent);
        auto res_f = std::ldexp(args::val_f,args::exponent);
        #ifdef NMTOOLS_HAS_FLOAT16
        auto res_h = std::ldexp((float)args::val_h,args::exponent);
        #endif // NMTOOLS_HAS_FLOAT16
    }
}

#define LDEXP_SUBCASE(case_name, expected, ...) \
SUBCASE(#case_name) \
{ \
    NMTOOLS_TESTING_USE_CASE( utl, ldexp, case_name ); \
    using namespace args; \
    auto result = nmtools::utl::ldexp(__VA_ARGS__); \
    NMTOOLS_ASSERT_CLOSE( result, expect::expected ); \
}

TEST_CASE("ldexp(case1)" * doctest::test_suite("utl"))
{
    LDEXP_SUBCASE( case1, res_d, val_d, exponent );
    LDEXP_SUBCASE( case1, res_f, val_f, exponent );
    #ifdef NMTOOLS_HAS_FLOAT16
    LDEXP_SUBCASE( case1, res_h, val_h, exponent );
    #endif // NMTOOLS_HAS_FLOAT16
}

TEST_CASE("ldexp(case2)" * doctest::test_suite("utl"))
{
    LDEXP_SUBCASE( case2, res_d, val_d, exponent );
    LDEXP_SUBCASE( case2, res_f, val_f, exponent );
    #ifdef NMTOOLS_HAS_FLOAT16
    LDEXP_SUBCASE( case2, res_h, val_h, exponent );
    #endif // NMTOOLS_HAS_FLOAT16
}

NMTOOLS_TESTING_DECLARE_CASE(utl,sqrt)
{
    NMTOOLS_TESTING_DECLARE_ARGS(case1)
    {
        auto x = 25.f;
    }
    NMTOOLS_TESTING_DECLARE_EXPECT(case1)
    {
        auto expected = 5.f;
    }

    NMTOOLS_TESTING_DECLARE_ARGS(case2)
    {
        auto x = 2.f;
    }
    NMTOOLS_TESTING_DECLARE_EXPECT(case2)
    {
        auto expected = 1.41421356237;
    }
}

#define SQRT_SUBCASE(case_name, ...) \
SUBCASE(#case_name) \
{ \
    NMTOOLS_TESTING_USE_CASE(utl,sqrt,case_name); \
    using namespace args; \
    auto result = nmtools::utl::sqrt(__VA_ARGS__); \
    NMTOOLS_ASSERT_CLOSE( result, expect::expected ); \
}

TEST_CASE("sqrt(case1)" * doctest::test_suite("utl"))
{
    SQRT_SUBCASE( case1, x );
}

TEST_CASE("sqrt(case2)" * doctest::test_suite("utl"))
{
    SQRT_SUBCASE( case2, x );
}

NMTOOLS_TESTING_DECLARE_CASE(utl,ilogb)
{
    NMTOOLS_TESTING_DECLARE_ARGS(case1)
    {
        auto x_f = 3.0f;
        auto x_d = 3.0;

        #ifdef NMTOOLS_HAS_FLOAT16
        auto x_h = static_cast<float16_t>(x_f);
        #endif // NMTOOLS_HAS_FLOAT16
    }
    NMTOOLS_TESTING_DECLARE_EXPECT(case1)
    {
        auto expected = std::ilogb(args::x_d);
    }

    NMTOOLS_TESTING_DECLARE_ARGS(case2)
    {
        auto x_f = 1024.f;
        auto x_d = 1024.;

        #ifdef NMTOOLS_HAS_FLOAT16
        auto x_h = static_cast<float16_t>(x_f);
        #endif // NMTOOLS_HAS_FLOAT16
    }
    NMTOOLS_TESTING_DECLARE_EXPECT(case2)
    {
        auto expected = std::ilogb(args::x_d);
    }

    NMTOOLS_TESTING_DECLARE_ARGS(case3)
    {
        auto x_f = 0.0625f;
        auto x_d = 0.0625;

        #ifdef NMTOOLS_HAS_FLOAT16
        auto x_h = static_cast<float16_t>(x_f);
        #endif // NMTOOLS_HAS_FLOAT16
    }
    NMTOOLS_TESTING_DECLARE_EXPECT(case3)
    {
        auto expected = std::ilogb(args::x_d);
    }
}

#define ILOGB_SUBCASE(case_name, ...) \
SUBCASE(#case_name) \
{ \
    NMTOOLS_TESTING_USE_CASE(utl,ilogb,case_name); \
    using namespace args; \
    auto result = nmtools::utl::ilogb(__VA_ARGS__); \
    NMTOOLS_ASSERT_CLOSE( result, expect::expected ); \
}

TEST_CASE("ilogb(case1)" * doctest::test_suite("utl"))
{
    ILOGB_SUBCASE( case1, x_f );
    ILOGB_SUBCASE( case1, x_d );

    #ifdef NMTOOLS_HAS_FLOAT16
    ILOGB_SUBCASE( case1, x_h );
    #endif // NMTOOLS_HAS_FLOAT16
}

TEST_CASE("ilogb(case2)" * doctest::test_suite("utl"))
{
    ILOGB_SUBCASE( case2, x_f );
    ILOGB_SUBCASE( case2, x_d );

    #ifdef NMTOOLS_HAS_FLOAT16
    ILOGB_SUBCASE( case2, x_h );
    #endif // NMTOOLS_HAS_FLOAT16
}

TEST_CASE("ilogb(case3)" * doctest::test_suite("utl"))
{
    ILOGB_SUBCASE( case3, x_f );
    ILOGB_SUBCASE( case3, x_d );

    #ifdef NMTOOLS_HAS_FLOAT16
    ILOGB_SUBCASE( case3, x_h );
    #endif // NMTOOLS_HAS_FLOAT16
}

NMTOOLS_TESTING_DECLARE_CASE(utl,remainder)
{
    NMTOOLS_TESTING_DECLARE_ARGS(case1)
    {
        auto x_d = 5.3;
        auto x_f = static_cast<float>(x_d);
        auto y_d = 2.0;
        auto y_f = static_cast<float>(y_d);
    }
    NMTOOLS_TESTING_DECLARE_EXPECT(case1)
    {
        auto expected = std::remainder(args::x_d, args::y_d);
    }

    NMTOOLS_TESTING_DECLARE_ARGS(case2)
    {
        auto x_d = 5.0;
        auto x_f = static_cast<float>(x_d);
        auto y_d = 2.0;
        auto y_f = static_cast<float>(y_d);
    }
    NMTOOLS_TESTING_DECLARE_EXPECT(case2)
    {
        auto expected = std::remainder(args::x_d, args::y_d);
    }

    NMTOOLS_TESTING_DECLARE_ARGS(case3)
    {
        auto x_d = 7.0;
        auto x_f = static_cast<float>(x_d);
        auto y_d = 2.0;
        auto y_f = static_cast<float>(y_d);
    }
    NMTOOLS_TESTING_DECLARE_EXPECT(case3)
    {
        auto expected = std::remainder(args::x_d, args::y_d);
    }
}

#define REMAINDER_SUBCASE(case_name,...) \
SUBCASE(#case_name) \
{ \
    NMTOOLS_TESTING_USE_CASE(utl,remainder,case_name); \
    using namespace args; \
    auto result = nmtools::utl::remainder(__VA_ARGS__); \
    NMTOOLS_ASSERT_CLOSE( result, expect::expected ); \
}

TEST_CASE("remainder(case1)" * doctest::test_suite("utl"))
{
    REMAINDER_SUBCASE( case1, x_f, y_f );
    REMAINDER_SUBCASE( case1, x_d, y_d );
}

TEST_CASE("remainder(case2)" * doctest::test_suite("utl"))
{
    REMAINDER_SUBCASE( case2, x_f, y_f );
    REMAINDER_SUBCASE( case2, x_d, y_d );
}

TEST_CASE("remainder(case3)" * doctest::test_suite("utl"))
{
    REMAINDER_SUBCASE( case3, x_f, y_f );
    REMAINDER_SUBCASE( case3, x_d, y_d );
}
/********************************************************************* */
/* special-value test matrix ( survey sections 3.4-3.11 )             */
/*                                                                    */
/* Every IEEE-754 input class ( +-0 , subnormal , normal , +-inf ,    */
/* nan ) through each fmath function , libm as oracle .               */
/* STRICT cases pass today and guard against regressions ; cases      */
/* tagged may_fail() document still-open bugs ( section refs in the   */
/* comments ) -- remove the tag when the guard lands in fmath.hpp .   */
/* NOTE : frexp is never called with a null exponent pointer here ;   */
/* std makes that undefined behaviour and a crash would abort the     */
/* whole binary .                                                     */
/********************************************************************* */

namespace
{
    // oracle comparison : handles nan/inf which no epsilon can express
    bool same_value(double result, double expected)
    {
        if (std::isnan(expected)) return std::isnan(result);
        if (std::isinf(expected)) {
            return std::isinf(result) && (std::signbit(result) == std::signbit(expected));
        }
        if (expected == 0.0) return result == 0.0; // +-0 compare equal
        const double tol = 1e-6 * std::fabs(expected);
        return std::fabs(result - expected) <= tol;
    }

    #define CHECK_SAME(result, expected) \
        CHECK_MESSAGE(same_value(static_cast<double>(result), static_cast<double>(expected)), \
            #result << " -> " << static_cast<double>(result) << " , want " << (expected))

    using SLF = std::numeric_limits<float>;
    using SLD = std::numeric_limits<double>;
} // anonymous namespace

/* ---------------- get_exponent_bits ---------------- */

TEST_CASE("get_exponent_bits(negative values)")
{
    // survey 3.4 : exponent mask bug makes every negative input return
    // garbage ( e.g. 259 for -8.0f ) ; sign must not affect the exponent .
    // may_fail until the mask is fixed .
    CHECK( utl::get_exponent_bits(-8.0f) == 3 );
    CHECK( utl::get_exponent_bits(-1.0f) == 0 );
    CHECK( utl::get_exponent_bits(-0.5f) == -1 );;
    CHECK( utl::get_exponent_bits(-6.5f) == 2 );
    CHECK( utl::get_exponent_bits(-1e30) == 99 );
}

/* ---------------- trunc ---------------- */

TEST_CASE("trunc(finite values)")
{
    CHECK_SAME(utl::trunc(1234567.89), std::trunc(1234567.89));
    CHECK_SAME(utl::trunc(-1234567.89), std::trunc(-1234567.89));
    CHECK_SAME(utl::trunc(1e15), std::trunc(1e15));
    CHECK_SAME(utl::trunc(1e300), std::trunc(1e300));
    CHECK_SAME(utl::trunc(0.5), std::trunc(0.5));
    CHECK_SAME(utl::trunc(-0.5), std::trunc(-0.5));
}

TEST_CASE("trunc(infinite and nan)")
{
    // passes today by accident of the bit-mask implementation : masking
    // keeps inf ( zero mantissa ) and nan ( non-zero mantissa ) intact .
    // strict so a "helpful" rewrite cannot regress it .
    CHECK_SAME(utl::trunc(SLF::infinity()), SLF::infinity());
    CHECK_SAME(utl::trunc(-SLF::infinity()), -SLF::infinity());
    CHECK_MESSAGE(std::isnan(utl::trunc(SLF::quiet_NaN())), "trunc(nan) is not nan");
    CHECK_SAME(utl::trunc(SLD::infinity()), SLD::infinity());
    CHECK_MESSAGE(std::isnan(utl::trunc(SLD::quiet_NaN())), "trunc(nan) is not nan");
}

TEST_CASE("trunc(beyond float precision)")
{
    // survey 3.5 : the mantissa shift is hardcoded to float's 23 , so for
    // doubles with exponent > 23 the fraction survives truncation .
    // may_fail until the shift uses num_mantissa_bits_v<T> .
    CHECK_SAME(utl::trunc(16777216.5), std::trunc(16777216.5));       // 2^24 + 0.5
    CHECK_SAME(utl::trunc(1073741824.5), std::trunc(1073741824.5));   // 2^30 + 0.5
    CHECK_SAME(utl::trunc(1099511627776.5), std::trunc(1099511627776.5)); // 2^40 + 0.5
}

/* ---------------- floor / ceil / round ---------------- */

TEST_CASE("floor(finite values)")
{
    // survey 3.6 : floor had zero test coverage at all . in-range finite
    // values pass today ( int32 intermediate is enough below 2^31 ) .
    CHECK_SAME(utl::floor(2.7), std::floor(2.7));
    CHECK_SAME(utl::floor(-2.3), std::floor(-2.3));
    CHECK_SAME(utl::floor(0.5), std::floor(0.5));
    CHECK_SAME(utl::floor(-0.5), std::floor(-0.5));
    CHECK_SAME(utl::floor(5.0), std::floor(5.0));
    CHECK_SAME(utl::floor(2147483647.0), std::floor(2147483647.0));
}

TEST_CASE("ceil(finite values)")
{
    // survey 3.6 : ceil had zero test coverage at all .
    CHECK_SAME(utl::ceil(2.1), std::ceil(2.1));
    CHECK_SAME(utl::ceil(-2.7), std::ceil(-2.7));
    CHECK_SAME(utl::ceil(0.5), std::ceil(0.5));
    CHECK_SAME(utl::ceil(-0.5), std::ceil(-0.5));
    CHECK_SAME(utl::ceil(5.0), std::ceil(5.0));
    CHECK_SAME(utl::ceil(2147483647.0), std::ceil(2147483647.0));
}

TEST_CASE("round(finite values)")
{
    CHECK_SAME(utl::round(2.5), std::round(2.5));
    CHECK_SAME(utl::round(-2.5), std::round(-2.5));
    CHECK_SAME(utl::round(2.4), std::round(2.4));
    CHECK_SAME(utl::round(-2.6), std::round(-2.6));
}

TEST_CASE("floor(out of int32 range)" * doctest::test_suite("utl"))
{
    // survey 3.6 : int32_t i = x is undefined once |x| > 2^31 ; every
    // magnitude beyond that ( and inf/nan ) must be handled by a
    // classification guard instead . may_fail until guarded .
    CHECK_SAME(utl::floor(1e15), std::floor(1e15));
    CHECK_SAME(utl::floor(-1e15), std::floor(-1e15));
    CHECK_SAME(utl::floor(1e300), std::floor(1e300));
}

TEST_CASE("ceil(out of int32 range)" * doctest::test_suite("utl"))
{
    CHECK_SAME(utl::ceil(1e15), std::ceil(1e15));
    CHECK_SAME(utl::ceil(-1e15), std::ceil(-1e15));
    CHECK_SAME(utl::ceil(1e300), std::ceil(1e300));
}

TEST_CASE("floor(infinite and nan)" * doctest::test_suite("utl"))
{
    // survey 3.6 : UB int cast for inf/nan
    CHECK_SAME(utl::floor(SLF::infinity()), SLF::infinity());
    CHECK_SAME(utl::floor(-SLF::infinity()), -SLF::infinity());
    CHECK_MESSAGE(std::isnan(utl::floor(SLF::quiet_NaN())), "floor(nan) is not nan");
    CHECK_SAME(utl::floor(SLD::infinity()), SLD::infinity());
    CHECK_MESSAGE(std::isnan(utl::floor(SLD::quiet_NaN())), "floor(nan) is not nan");
}

TEST_CASE("ceil(infinite and nan)" * doctest::test_suite("utl"))
{
    CHECK_SAME(utl::ceil(SLF::infinity()), SLF::infinity());
    CHECK_SAME(utl::ceil(-SLF::infinity()), -SLF::infinity());
    CHECK_MESSAGE(std::isnan(utl::ceil(SLF::quiet_NaN())), "ceil(nan) is not nan");
    CHECK_SAME(utl::ceil(SLD::infinity()), SLD::infinity());
    CHECK_MESSAGE(std::isnan(utl::ceil(SLD::quiet_NaN())), "ceil(nan) is not nan");
}

TEST_CASE("round(infinite and nan)" * doctest::test_suite("utl"))
{
    // round inherits floor/ceil behaviour
    CHECK_SAME(utl::round(SLF::infinity()), SLF::infinity());
    CHECK_MESSAGE(std::isnan(utl::round(SLF::quiet_NaN())), "round(nan) is not nan");
}

/* ---------------- ilogb ---------------- */

TEST_CASE("ilogb(zero)" * doctest::test_suite("utl"))
{
    // survey 3.7 : returns -127 ; C mandates FP_ILOGB0 for zero .
    CHECK_MESSAGE(utl::ilogb(0.0f) == std::ilogb(0.0f), "ilogb(+0.f) != FP_ILOGB0");
    CHECK_MESSAGE(utl::ilogb(-0.0f) == std::ilogb(-0.0f), "ilogb(-0.f) != FP_ILOGB0");
    CHECK_MESSAGE(utl::ilogb(0.0) == std::ilogb(0.0), "ilogb(+0.) != FP_ILOGB0");
}

TEST_CASE("ilogb(infinite and nan)" * doctest::test_suite("utl"))
{
    // survey 3.7 : C mandates FP_ILOGBNAN for inf and nan .
    CHECK_MESSAGE(utl::ilogb(SLF::infinity()) == std::ilogb(SLF::infinity()), "ilogb(inf) != FP_ILOGBNAN");
    CHECK_MESSAGE(utl::ilogb(SLF::quiet_NaN()) == std::ilogb(SLF::quiet_NaN()), "ilogb(nan) != FP_ILOGBNAN");
    CHECK_MESSAGE(utl::ilogb(SLD::infinity()) == std::ilogb(SLD::infinity()), "ilogb(inf) != FP_ILOGBNAN");
}

TEST_CASE("ilogb(subnormal)" * doctest::test_suite("utl"))
{
    // subnormals must report emin , not the all-zero exponent field .
    // may_fail : wrong for denormals today .
    CHECK_MESSAGE(utl::ilogb(SLF::denorm_min()) == -149, "ilogb(float denorm_min) != -149");
    CHECK_MESSAGE(utl::ilogb(SLD::denorm_min()) == -1074, "ilogb(double denorm_min) != -1074");
    CHECK_SAME(utl::ilogb(SLF::min()), std::ilogb(SLF::min()));
}

/* ---------------- ldexp ---------------- */

TEST_CASE("ldexp(overflow and underflow)" * doctest::test_suite("utl"))
{
    // survey 3.8 : exponent field wraps instead of saturating .
    CHECK_SAME(utl::ldexp(1.0f, 128), std::ldexp(1.0f, 128));   // inf
    CHECK_SAME(utl::ldexp(-1.0f, 128), std::ldexp(-1.0f, 128)); // -inf
    CHECK_SAME(utl::ldexp(1.0f, -200), std::ldexp(1.0f, -200)); // 0
    CHECK_SAME(utl::ldexp(SLF::denorm_min(), -1), std::ldexp((float)SLF::denorm_min(), -1)); // 0
    CHECK_SAME(utl::ldexp(1.0f, 1024), std::ldexp(1.0f, 1024));  // inf
    CHECK_SAME(utl::ldexp(1.0f, -1100), std::ldexp(1.0f, -1100));// 0
}

TEST_CASE("ldexp(exact boundaries)" * doctest::test_suite("utl"))
{
    // denormal-range scaling and max<<1 corrupt the exponent field today .
    CHECK_SAME(utl::ldexp(1.0f, -126), std::ldexp(1.0f, -126)); // min normal
    CHECK_SAME(utl::ldexp(1.0f, -149), std::ldexp(1.0f, -149)); // denorm_min
    CHECK_SAME(utl::ldexp(SLF::denorm_min(), 1), std::ldexp((float)SLF::denorm_min(), 1));
    CHECK_SAME(utl::ldexp(SLF::max(), 1), std::ldexp((float)SLF::max(), 1)); // inf
}

TEST_CASE("ldexp(mid range)")
{
    CHECK_SAME(utl::ldexp(4.0f, -2), 1.0);
}

TEST_CASE("ldexp(infinite and nan inputs)" * doctest::test_suite("utl"))
{
    // survey 3.8 : inf/nan inputs get their exponent field rewritten like
    // any other value : ldexp(inf,3) currently returns -2.35e-38 .
    CHECK_SAME(utl::ldexp(SLF::infinity(), 3), SLF::infinity());
    CHECK_SAME(utl::ldexp(-SLF::infinity(), -3), -SLF::infinity());
    CHECK_MESSAGE(std::isnan(utl::ldexp(SLF::quiet_NaN(), 3)), "ldexp(nan,e) is not nan");
}

/* ---------------- fmod / remainder ---------------- */

TEST_CASE("fmod(zero divisor)" * doctest::test_suite("utl"))
{
    // survey 3.9 : fmod(x,0) must be nan ; currently returns x .
    // kept separate from the precision-tagged fmod(caseN) soup so a real
    // regression here cannot hide behind may_fail() .
    CHECK_MESSAGE(std::isnan(utl::fmod(5.0f, 0.0f)), "fmod(5,0) is not nan");
    CHECK_MESSAGE(std::isnan(utl::fmod(-5.0f, 0.0f)), "fmod(-5,0) is not nan");
    CHECK_MESSAGE(std::isnan(utl::fmod(5.0, 0.0)), "fmod(5.,0.) is not nan");
}

TEST_CASE("fmod(nan divisor)" * doctest::test_suite("utl"))
{
    // fmod(x,nan) must be nan . note fmod(nan,y) and fmod(inf,y) already
    // return nan today ( covered strictly below ) .
    CHECK_MESSAGE(std::isnan(utl::fmod(5.0f, SLF::quiet_NaN())), "fmod(5,nan) is not nan");
    CHECK_MESSAGE(std::isnan(utl::fmod(5.0, SLD::quiet_NaN())), "fmod(5.,nan) is not nan");
}

TEST_CASE("fmod(infinite and nan inputs)")
{
    // pass today through the scaling loop ; strict so future changes keep it .
    CHECK_MESSAGE(std::isnan(utl::fmod(SLF::infinity(), 2.0f)), "fmod(inf,2) is not nan");
    CHECK_MESSAGE(std::isnan(utl::fmod(SLF::quiet_NaN(), 2.0f)), "fmod(nan,2) is not nan");
    CHECK_SAME(utl::fmod(5.0f, SLF::infinity()), 5.0); // finite x , inf y -> x
    CHECK_SAME(utl::fmod(0.0f, 5.0f), 0.0);            // zero x -> +-0
}

TEST_CASE("fmod(signs and subnormals)")
{
    CHECK_SAME(utl::fmod(-5.0f, 2.0f), std::fmod(-5.0, 2.0)); // -1
    CHECK_SAME(utl::fmod(5.0f, -2.0f), std::fmod(5.0, -2.0));  // +1
    CHECK_SAME(utl::fmod(SLF::denorm_min(), 2.0f), (double)SLF::denorm_min()); // x<y -> x
    CHECK_SAME(utl::fmod(6.0f, 2.0f), 0.0);
}

TEST_CASE("remainder(zero divisor)" * doctest::test_suite("utl"))
{
    CHECK_MESSAGE(std::isnan(utl::remainder(5.0f, 0.0f)), "remainder(5,0) is not nan");
    CHECK_MESSAGE(std::isnan(utl::remainder(5.0, 0.0)), "remainder(5.,0.) is not nan");
}

TEST_CASE("remainder(special inputs)")
{
    // pass today ; strict guards .
    CHECK_MESSAGE(std::isnan(utl::remainder(SLF::infinity(), 2.0f)), "remainder(inf,2) is not nan");
    CHECK_MESSAGE(std::isnan(utl::remainder(SLF::quiet_NaN(), 2.0f)), "remainder(nan,2) is not nan");
    CHECK_SAME(utl::remainder(0.0f, 5.0f), 0.0);
    CHECK_SAME(utl::remainder(5.0f, SLF::infinity()), 5.0); // std : remainder(x,inf)=x
}

/* ---------------- frexp ---------------- */

TEST_CASE("frexp(infinite and nan inputs)")
{
    // C99 : frexp(+-inf) returns the infinity with exp 0 ; frexp(nan) nan .
    // passes today ; strict guard against regressions .
    int32_t exp = -1;
    auto m_inf = utl::frexp(SLF::infinity(), &exp);
    CHECK_MESSAGE(std::isinf(m_inf), "frexp(inf) mantissa is not infinite");
    CHECK(m_inf > 0);
    CHECK_MESSAGE(exp == 0, "frexp(inf) exponent is not 0");
    exp = -1;
    auto m_ninf = utl::frexp(-SLF::infinity(), &exp);
    CHECK_MESSAGE(std::isinf(m_ninf), "frexp(-inf) mantissa is not infinite");
    CHECK(m_ninf < 0);
    CHECK_MESSAGE(exp == 0, "frexp(-inf) exponent is not 0");
    exp = -1;
    CHECK_MESSAGE(std::isnan(utl::frexp(SLF::quiet_NaN(), &exp)), "frexp(nan) is not nan");
}

TEST_CASE("frexp(subnormal)" * doctest::test_suite("utl"))
{
    // subnormal inputs must normalise : denorm_min = 0.5 * 2^-148 .
    // may_fail : the normalisation loop does not handle exponent-field 0 .
    int32_t exp = 0;
    auto m = utl::frexp(SLF::denorm_min(), &exp);
    CHECK_SAME(m, 0.5);
    CHECK_MESSAGE(exp == -148, "frexp(float denorm_min) exponent != -148");
    int32_t e2 = 0;
    auto m2 = utl::frexp(SLD::denorm_min(), &e2);
    CHECK_SAME(m2, 0.5);
    CHECK_MESSAGE(e2 == -1073, "frexp(double denorm_min) exponent != -1073");
}

/* ---------------- sqrt ---------------- */

TEST_CASE("sqrt(passing specials)")
{
    CHECK_SAME(utl::sqrt(0.0f), 0.0);
    CHECK_MESSAGE(std::isnan(utl::sqrt(SLF::quiet_NaN())), "sqrt(nan) is not nan");
    CHECK_SAME(utl::sqrt(4.0f), 2.0);
}

TEST_CASE("sqrt(negative and tiny inputs)")
{
    // survey 3.10 : negative input must be nan ; inf must pass through ;
    // values below the absolute tolerance ( min , denorm_min ) currently
    // hit the "zero" shortcut and return 0 .
    CHECK_MESSAGE(std::isnan(utl::sqrt(-1.0f)), "sqrt(-1) is not nan");
    CHECK_MESSAGE(std::isnan(utl::sqrt(-1.0)), "sqrt(-1.) is not nan");
    CHECK_SAME(utl::sqrt(SLF::infinity()), SLF::infinity());
    CHECK_SAME(utl::sqrt(SLF::min()), std::sqrt((double)SLF::min()));
    CHECK_SAME(utl::sqrt(SLF::denorm_min()), std::sqrt((double)SLF::denorm_min()));
    CHECK_SAME(utl::sqrt(1e-300), std::sqrt(1e-300)); // double too
}

TEST_CASE("sqrt(precision drift)")
{
    // survey 3.10 : the Newton iteration diverges for large magnitudes
    // ( sqrt(1e30) -> 1.49e22 ! ) and drifts beyond 1e-6 for float .
    CHECK_SAME(utl::sqrt(2.0f), std::sqrt(2.0));
    CHECK_SAME(utl::sqrt(3.0f), std::sqrt(3.0));
    CHECK_SAME(utl::sqrt(1e-30f), std::sqrt(1e-30));
    CHECK_SAME(utl::sqrt(1e30f), std::sqrt(1e30));
    CHECK_SAME(utl::sqrt(1e300), std::sqrt(1e300));
}

TEST_CASE("sqrt(double precision)")
{
    CHECK_SAME(utl::sqrt(2.0), std::sqrt(2.0));
    CHECK_SAME(utl::sqrt(1e-8), std::sqrt(1e-8));
    CHECK_SAME(utl::sqrt(1e8), std::sqrt(1e8));
}

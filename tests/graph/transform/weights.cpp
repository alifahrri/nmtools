#include "nmtools/core/transform/weights.hpp"
#include "nmtools/testing/data/transform/weights.hpp"
#include "nmtools/context/default.hpp"
#include "nmtools/testing/doctest.hpp"

namespace
{
    using nmtools::at;
    using nmtools::len;

    // every weight >= 1 ; leaves weigh exactly 1 ; the rule
    // w(v) >= w(operand_j) + j holds for every operand slot
    template <typename weights_t, typename edges_t>
    auto weights_hold(const weights_t& w, const edges_t& edges, nm_size_t n)
    {
        bool result_ok = ((nm_size_t)len(w) == n);
        for (nm_size_t v=0; result_ok && v<n; v++) {
            auto wv = (nm_size_t)at(w,v);
            result_ok = wv >= 1;
            nm_size_t arity = (nm_size_t)len(at(edges,v));
            if (arity == 0) {
                result_ok = result_ok && (wv == 1);
            }
            for (nm_size_t j=0; result_ok && j<arity; j++) {
                auto o = (nm_size_t)at(at(edges,v),j);
                result_ok = o < n;
                result_ok = result_ok && (wv >= (nm_size_t)at(w,o) + j);
            }
        }
        return result_ok;
    }
}

#define WEIGHTS_SUBCASE(case_name, ...) \
SUBCASE(#case_name) \
{ \
    NMTOOLS_TESTING_USE_CASE(transform, weights, case_name); \
    using namespace args; \
    auto result = nmtools::functional::weights(__VA_ARGS__); \
    REQUIRE( nmtools::has_value(result) ); \
    NMTOOLS_ASSERT_EQUAL( nmtools::unwrap(result), expect::weights ); \
}

#define CONSTEXPR_WEIGHTS_SUBCASE(case_name, ...) \
SUBCASE(#case_name) \
{ \
    NMTOOLS_TESTING_USE_CASE(transform, weights, case_name); \
    using namespace args; \
    constexpr auto result = nmtools::functional::weights(__VA_ARGS__); \
    REQUIRE( nmtools::has_value(result) ); \
    constexpr auto w = nmtools::unwrap(result); \
    NMTOOLS_ASSERT_EQUAL( w, expect::weights ); \
}

#define WEIGHTS_INVALID_SUBCASE(case_name, ...) \
SUBCASE(#case_name) \
{ \
    NMTOOLS_TESTING_USE_CASE(transform, weights, case_name); \
    using namespace args; \
    auto result = nmtools::functional::weights(__VA_ARGS__); \
    CHECK( !nmtools::has_value(result) ); \
}

// constant inputs fold : an invalid graph yields the WEIGHTS_INVALID fail
// type at compile time instead of a runtime meta::Nothing
#define WEIGHTS_COMPILE_INVALID_SUBCASE(case_name, edges) \
SUBCASE(#case_name) \
{ \
    NMTOOLS_TESTING_USE_CASE(transform, weights, case_name); \
    using namespace args; \
    static_assert(nmtools::meta::is_same_v< \
        decltype(nmtools::functional::weights(edges)) \
        , nmtools::meta::error::WEIGHTS_INVALID<std::remove_const_t<decltype(edges)>> > \
        ,"constant invalid graph must fold to WEIGHTS_INVALID"); \
    CHECK( true ); \
}

#define WEIGHTS_INVARIANT_SUBCASE(case_name, edges, n) \
SUBCASE(#case_name) \
{ \
    NMTOOLS_TESTING_USE_CASE(transform, weights, case_name); \
    using namespace args; \
    auto result = nmtools::functional::weights(edges); \
    REQUIRE( nmtools::has_value(result) ); \
    auto w = nmtools::unwrap(result); \
    CHECK_MESSAGE( (weights_hold(w, edges, (nm_size_t)n)) \
        ,"w>=1, leaves==1 and w(v) >= w(op_j)+j for every operand slot" ); \
}

TEST_CASE("weights(case1)" * doctest::test_suite("transform::weights"))
{
    WEIGHTS_SUBCASE( case1, edges );
    WEIGHTS_SUBCASE( case1, edges_a_a );
    WEIGHTS_SUBCASE( case1, edges_sv_sv );
    WEIGHTS_SUBCASE( case1, edges_v_v );
}

TEST_CASE("constexpr_weights(case1)" * doctest::test_suite("transform::weights"))
{
    CONSTEXPR_WEIGHTS_SUBCASE( case1, edges );
}

TEST_CASE("weights(case2)" * doctest::test_suite("transform::weights"))
{
    WEIGHTS_SUBCASE( case2, edges );
    WEIGHTS_SUBCASE( case2, edges_a_a );
    WEIGHTS_SUBCASE( case2, edges_v_v );
}

TEST_CASE("constexpr_weights(case2)" * doctest::test_suite("transform::weights"))
{
    CONSTEXPR_WEIGHTS_SUBCASE( case2, edges );
}

TEST_CASE("weights(case3)" * doctest::test_suite("transform::weights"))
{
    WEIGHTS_SUBCASE( case3, edges );
    WEIGHTS_SUBCASE( case3, edges_a_v );
    WEIGHTS_SUBCASE( case3, edges_v_sv );
}

TEST_CASE("constexpr_weights(case3)" * doctest::test_suite("transform::weights"))
{
    CONSTEXPR_WEIGHTS_SUBCASE( case3, edges );
}

TEST_CASE("weights(case4)" * doctest::test_suite("transform::weights"))
{
    WEIGHTS_SUBCASE( case4, edges );
    WEIGHTS_SUBCASE( case4, edges_sv_v );
    WEIGHTS_SUBCASE( case4, edges_v_v );
}

TEST_CASE("constexpr_weights(case4)" * doctest::test_suite("transform::weights"))
{
    CONSTEXPR_WEIGHTS_SUBCASE( case4, edges );
}

TEST_CASE("weights(case5)" * doctest::test_suite("transform::weights"))
{
    WEIGHTS_SUBCASE( case5, edges );
    WEIGHTS_SUBCASE( case5, edges_a_a );
    WEIGHTS_SUBCASE( case5, edges_v_v );
}

TEST_CASE("constexpr_weights(case5)" * doctest::test_suite("transform::weights"))
{
    CONSTEXPR_WEIGHTS_SUBCASE( case5, edges );
}

TEST_CASE("weights(case6)" * doctest::test_suite("transform::weights"))
{
    WEIGHTS_SUBCASE( case6, edges );
}

TEST_CASE("weights(case7)" * doctest::test_suite("transform::weights"))
{
    WEIGHTS_SUBCASE( case7, edges );
    WEIGHTS_SUBCASE( case7, edges_v_v );
}

// the ternary row pins the general rule max_j(w(op_j) + j)
TEST_CASE("weights(case8)" * doctest::test_suite("transform::weights"))
{
    WEIGHTS_SUBCASE( case8, edges );
    WEIGHTS_SUBCASE( case8, edges_v_v );
}

TEST_CASE("weights_invariants" * doctest::test_suite("transform::weights"))
{
    WEIGHTS_INVARIANT_SUBCASE( case2, edges_v_v, 8 );
    WEIGHTS_INVARIANT_SUBCASE( case3, edges_v_v, 7 );
    WEIGHTS_INVARIANT_SUBCASE( case4, edges_v_v, 11 );
    WEIGHTS_INVARIANT_SUBCASE( case5, edges_v_v, 5 );
    WEIGHTS_INVARIANT_SUBCASE( case7, edges_v_v, 1 );
    WEIGHTS_INVARIANT_SUBCASE( case8, edges_v_v, 4 );
    WEIGHTS_INVARIANT_SUBCASE( case4, edges_sv_sv, 11 );
}

// cycle and out of range operand : constant inputs fold to the
// WEIGHTS_INVALID fail type, dynamic containers yield Nothing at runtime
TEST_CASE("weights_rejects_invalid_input" * doctest::test_suite("transform::weights"))
{
    WEIGHTS_COMPILE_INVALID_SUBCASE( case9, edges );
    WEIGHTS_INVALID_SUBCASE( case9, edges_a_a );
    WEIGHTS_INVALID_SUBCASE( case9, edges_v_v );
    WEIGHTS_COMPILE_INVALID_SUBCASE( case10, edges );
    WEIGHTS_INVALID_SUBCASE( case10, edges_v_v );
}

#include "nmtools/core/transform/spilled.hpp"
#include "nmtools/testing/data/transform/spilled.hpp"
#include "nmtools/context/default.hpp"
#include "nmtools/testing/doctest.hpp"

namespace
{
    using nmtools::at;
    using nmtools::len;

    // flags are binary and match an independent recount of the rule :
    // multiplicity inside rows counts, root occurrences count
    template <typename flags_t, typename edges_t, typename roots_t>
    bool spilled_hold(const flags_t& f, const edges_t& edges, const roots_t& roots, nm_size_t n)
    {
        if ((nm_size_t)len(f) != n) { return false; }
        for (nm_size_t u=0; u<n; u++) {
            nm_size_t deg = (nm_size_t)len(at(edges,u));
            for (nm_size_t i=0; i<(nm_size_t)len(roots); i++) {
                if ((nm_size_t)at(roots,i) == u) { deg += 1; }
            }
            auto expect = deg > 1 ? 1 : 0;
            if ((nm_size_t)at(f,u) != (nm_size_t)expect) { return false; }
        }
        return true;
    }
}

#define SPILLED_SUBCASE(case_name, ...) \
SUBCASE(#case_name) \
{ \
    NMTOOLS_TESTING_USE_CASE(transform, spilled, case_name); \
    using namespace args; \
    auto result = nmtools::functional::spilled(__VA_ARGS__); \
    REQUIRE( nmtools::has_value(result) ); \
    NMTOOLS_ASSERT_EQUAL( nmtools::unwrap(result), expect::spilled ); \
}

#define CONSTEXPR_SPILLED_SUBCASE(case_name, ...) \
SUBCASE(#case_name) \
{ \
    NMTOOLS_TESTING_USE_CASE(transform, spilled, case_name); \
    using namespace args; \
    constexpr auto result = nmtools::functional::spilled(__VA_ARGS__); \
    REQUIRE( nmtools::has_value(result) ); \
    constexpr auto f = nmtools::unwrap(result); \
    NMTOOLS_ASSERT_EQUAL( f, expect::spilled ); \
}

#define SPILLED_INVALID_SUBCASE(case_name, ...) \
SUBCASE(#case_name) \
{ \
    NMTOOLS_TESTING_USE_CASE(transform, spilled, case_name); \
    using namespace args; \
    auto result = nmtools::functional::spilled(__VA_ARGS__); \
    CHECK( !nmtools::has_value(result) ); \
}

// constant inputs fold : an invalid call yields the SPILLED_INVALID fail
// type at compile time instead of a runtime meta::Nothing ; checked as a
// runtime bool so the red baseline still compiles
#define SPILLED_COMPILE_INVALID_SUBCASE(case_name, edges, roots) \
SUBCASE(#case_name) \
{ \
    NMTOOLS_TESTING_USE_CASE(transform, spilled, case_name); \
    using namespace args; \
    CHECK((nmtools::meta::is_same_v< \
        decltype(nmtools::functional::spilled(edges, roots)) \
        , nmtools::meta::error::SPILLED_INVALID< \
            std::remove_const_t<decltype(edges)> \
            ,std::remove_const_t<decltype(roots)>> >)); \
}

#define SPILLED_INVARIANT_SUBCASE(case_name, edges, roots, n) \
SUBCASE(#case_name) \
{ \
    NMTOOLS_TESTING_USE_CASE(transform, spilled, case_name); \
    using namespace args; \
    auto result = nmtools::functional::spilled(edges, roots); \
    REQUIRE( nmtools::has_value(result) ); \
    auto f = nmtools::unwrap(result); \
    CHECK_MESSAGE( (spilled_hold(f, edges, roots, (nm_size_t)n)) \
        ,"binary flags matching len(row) + roots.count multiplicity" ); \
}

TEST_CASE("spilled(case1)" * doctest::test_suite("transform::spilled"))
{
    SPILLED_SUBCASE( case1, edges, roots );
    SPILLED_SUBCASE( case1, edges, roots_rt );
    SPILLED_SUBCASE( case1, edges_v_v, roots_rt );
    SPILLED_SUBCASE( case1, edges_a_a, roots_rt );
}

TEST_CASE("constexpr_spilled(case1)" * doctest::test_suite("transform::spilled"))
{
    CONSTEXPR_SPILLED_SUBCASE( case1, edges, roots );
}

TEST_CASE("spilled(case2)" * doctest::test_suite("transform::spilled"))
{
    SPILLED_SUBCASE( case2, edges, roots );
    SPILLED_SUBCASE( case2, edges_v_v, roots_rt );
    SPILLED_SUBCASE( case2, edges_sv_sv, roots_rt );
}

TEST_CASE("constexpr_spilled(case2)" * doctest::test_suite("transform::spilled"))
{
    CONSTEXPR_SPILLED_SUBCASE( case2, edges, roots );
}

TEST_CASE("spilled(case3)" * doctest::test_suite("transform::spilled"))
{
    SPILLED_SUBCASE( case3, edges, roots );
    SPILLED_SUBCASE( case3, edges_v_v, roots_rt );
}

TEST_CASE("constexpr_spilled(case3)" * doctest::test_suite("transform::spilled"))
{
    CONSTEXPR_SPILLED_SUBCASE( case3, edges, roots );
}

TEST_CASE("spilled(case4)" * doctest::test_suite("transform::spilled"))
{
    SPILLED_SUBCASE( case4, edges, roots );
    SPILLED_SUBCASE( case4, edges_v_v, roots_rt );
}

TEST_CASE("constexpr_spilled(case4)" * doctest::test_suite("transform::spilled"))
{
    CONSTEXPR_SPILLED_SUBCASE( case4, edges, roots );
}

// t1 is a root AND heavily consumed ; sq single-consumer does not spill
TEST_CASE("spilled(case5)" * doctest::test_suite("transform::spilled"))
{
    SPILLED_SUBCASE( case5, edges, roots );
    SPILLED_SUBCASE( case5, edges_v_v, roots_rt );
}

TEST_CASE("constexpr_spilled(case5)" * doctest::test_suite("transform::spilled"))
{
    CONSTEXPR_SPILLED_SUBCASE( case5, edges, roots );
}

TEST_CASE("spilled(case6)" * doctest::test_suite("transform::spilled"))
{
    SPILLED_SUBCASE( case6, edges, roots );
}

// one need (root only) is not enough to spill
TEST_CASE("spilled(case7)" * doctest::test_suite("transform::spilled"))
{
    SPILLED_SUBCASE( case7, edges, roots );
    SPILLED_SUBCASE( case7, edges_v_v, roots_rt );
}

// two arg slots of the same consumer still spill a
TEST_CASE("spilled(case8)" * doctest::test_suite("transform::spilled"))
{
    SPILLED_SUBCASE( case8, edges, roots );
    SPILLED_SUBCASE( case8, edges_v_v, roots_rt );
}

// roots.count multiplicity alone spills
TEST_CASE("spilled(case9)" * doctest::test_suite("transform::spilled"))
{
    SPILLED_SUBCASE( case9, edges, roots );
    SPILLED_SUBCASE( case9, edges_v_v, roots_rt );
}

// a*a with no roots still spills ; regression for the flag assignment
// living inside the roots-counting loop
TEST_CASE("spilled(case11)" * doctest::test_suite("transform::spilled"))
{
    SPILLED_SUBCASE( case11, edges, roots );
    SPILLED_SUBCASE( case11, edges_v_v, roots_rt );
    CONSTEXPR_SPILLED_SUBCASE( case11, edges, roots );
}

TEST_CASE("spilled_invariants" * doctest::test_suite("transform::spilled"))
{
    SPILLED_INVARIANT_SUBCASE( case2, edges_v_v, roots_rt, 8 );
    SPILLED_INVARIANT_SUBCASE( case3, edges_v_v, roots_rt, 7 );
    SPILLED_INVARIANT_SUBCASE( case4, edges_v_v, roots_rt, 11 );
    SPILLED_INVARIANT_SUBCASE( case5, edges_v_v, roots_rt, 5 );
    SPILLED_INVARIANT_SUBCASE( case7, edges_v_v, roots_rt, 1 );
    SPILLED_INVARIANT_SUBCASE( case8, edges_sv_sv, roots_rt, 3 );
    SPILLED_INVARIANT_SUBCASE( case9, edges_v_v, roots_rt, 1 );
    SPILLED_INVARIANT_SUBCASE( case11, edges_v_v, roots_rt, 3 );
}

// root id out of range : constant calls fold to the SPILLED_INVALID fail
// type, dynamic containers yield Nothing at runtime
TEST_CASE("spilled_rejects_invalid_input" * doctest::test_suite("transform::spilled"))
{
    SPILLED_COMPILE_INVALID_SUBCASE( case10, edges, roots );
    SPILLED_INVALID_SUBCASE( case10, edges_v_v, roots_rt );
}

#include "nmtools/core/transform/schedule.hpp"
#include "nmtools/testing/data/transform/schedule.hpp"
#include "nmtools/context/default.hpp"
#include "nmtools/testing/doctest.hpp"

#include <vector>

namespace
{
    using nmtools::at;
    using nmtools::len;

    // ids unique and within range ; every scheduled operand appears in the
    // schedule strictly before its consumer (postorder discipline)
    template <typename sched_t, typename edges_t>
    bool schedule_hold(const sched_t& s, const edges_t& edges, nm_size_t n)
    {
        nm_size_t m = (nm_size_t)len(s);
        if (m > n) { return false; }
        std::vector<nm_index_t> pos(n, -1);
        for (nm_size_t i=0; i<m; i++) {
            auto v = (nm_size_t)at(s,i);
            if (v >= n || pos[v] != -1) { return false; }
            pos[v] = (nm_index_t)i;
        }
        for (nm_size_t v=0; v<n; v++) {
            if (pos[v] == -1) { continue; }
            nm_size_t k = (nm_size_t)len(at(edges,v));
            for (nm_size_t j=0; j<k; j++) {
                auto o = (nm_size_t)at(at(edges,v),j);
                if (o >= n) { return false; }
                if (pos[o] != -1 && !(pos[o] < pos[v])) { return false; }
            }
        }
        return true;
    }
}

#define SCHEDULE_SUBCASE(case_name, ...) \
SUBCASE(#case_name) \
{ \
    NMTOOLS_TESTING_USE_CASE(transform, schedule, case_name); \
    using namespace args; \
    auto result = nmtools::functional::schedule(__VA_ARGS__); \
    REQUIRE( nmtools::has_value(result) ); \
    NMTOOLS_ASSERT_EQUAL( nmtools::unwrap(result), expect::schedule ); \
}

#define CONSTEXPR_SCHEDULE_SUBCASE(case_name, ...) \
SUBCASE(#case_name) \
{ \
    NMTOOLS_TESTING_USE_CASE(transform, schedule, case_name); \
    using namespace args; \
    constexpr auto result = nmtools::functional::schedule(__VA_ARGS__); \
    REQUIRE( nmtools::has_value(result) ); \
    constexpr auto s = nmtools::unwrap(result); \
    NMTOOLS_ASSERT_EQUAL( s, expect::schedule ); \
}

#define SCHEDULE_INVALID_SUBCASE(case_name, ...) \
SUBCASE(#case_name) \
{ \
    NMTOOLS_TESTING_USE_CASE(transform, schedule, case_name); \
    using namespace args; \
    auto result = nmtools::functional::schedule(__VA_ARGS__); \
    CHECK( !nmtools::has_value(result) ); \
}

// constant inputs fold : an invalid call yields the SCHEDULE_INVALID fail
// type at compile time instead of a runtime meta::Nothing ; checked as a
// runtime bool so the red baseline still compiles
#define SCHEDULE_COMPILE_INVALID_SUBCASE(case_name, edges, weights, roots) \
SUBCASE(#case_name) \
{ \
    NMTOOLS_TESTING_USE_CASE(transform, schedule, case_name); \
    using namespace args; \
    CHECK((nmtools::meta::is_same_v< \
        decltype(nmtools::functional::schedule(edges, weights, roots)) \
        , nmtools::meta::error::SCHEDULE_INVALID< \
            std::remove_const_t<decltype(edges)> \
            ,std::remove_const_t<decltype(weights)> \
            ,std::remove_const_t<decltype(roots)>> >)); \
}

#define SCHEDULE_INVARIANT_SUBCASE(case_name, edges, weights, roots, n) \
SUBCASE(#case_name) \
{ \
    NMTOOLS_TESTING_USE_CASE(transform, schedule, case_name); \
    using namespace args; \
    auto result = nmtools::functional::schedule(edges, weights, roots); \
    REQUIRE( nmtools::has_value(result) ); \
    auto s = nmtools::unwrap(result); \
    CHECK_MESSAGE( (schedule_hold(s, edges, (nm_size_t)n)) \
        ,"unique ids and every scheduled operand emitted before its consumer" ); \
}

TEST_CASE("schedule(case1)" * doctest::test_suite("transform::schedule"))
{
    SCHEDULE_SUBCASE( case1, edges, weights, roots );
    SCHEDULE_SUBCASE( case1, edges, weights_rt, roots_rt );
    SCHEDULE_SUBCASE( case1, edges_v_v, weights_rt, roots_rt );
    SCHEDULE_SUBCASE( case1, edges_a_a, weights_rt, roots_rt );
}

TEST_CASE("constexpr_schedule(case1)" * doctest::test_suite("transform::schedule"))
{
    CONSTEXPR_SCHEDULE_SUBCASE( case1, edges, weights, roots );
}

TEST_CASE("schedule(case2)" * doctest::test_suite("transform::schedule"))
{
    SCHEDULE_SUBCASE( case2, edges, weights, roots );
    SCHEDULE_SUBCASE( case2, edges_v_v, weights_rt, roots_rt );
    SCHEDULE_SUBCASE( case2, edges_sv_sv, weights_rt, roots_rt );
}

TEST_CASE("constexpr_schedule(case2)" * doctest::test_suite("transform::schedule"))
{
    CONSTEXPR_SCHEDULE_SUBCASE( case2, edges, weights, roots );
}

TEST_CASE("schedule(case3)" * doctest::test_suite("transform::schedule"))
{
    SCHEDULE_SUBCASE( case3, edges, weights, roots );
    SCHEDULE_SUBCASE( case3, edges_v_v, weights_rt, roots_rt );
}

TEST_CASE("constexpr_schedule(case3)" * doctest::test_suite("transform::schedule"))
{
    CONSTEXPR_SCHEDULE_SUBCASE( case3, edges, weights, roots );
}

// the strict determinism test : heaviest-first at every fork
TEST_CASE("schedule(case4)" * doctest::test_suite("transform::schedule"))
{
    SCHEDULE_SUBCASE( case4, edges, weights, roots );
    SCHEDULE_SUBCASE( case4, edges_v_v, weights_rt, roots_rt );
}

TEST_CASE("constexpr_schedule(case4)" * doctest::test_suite("transform::schedule"))
{
    CONSTEXPR_SCHEDULE_SUBCASE( case4, edges, weights, roots );
}

// second root already seen : schedule must not grow
TEST_CASE("schedule(case5)" * doctest::test_suite("transform::schedule"))
{
    SCHEDULE_SUBCASE( case5, edges, weights, roots );
    SCHEDULE_SUBCASE( case5, edges_v_v, weights_rt, roots_rt );
}

TEST_CASE("constexpr_schedule(case5)" * doctest::test_suite("transform::schedule"))
{
    CONSTEXPR_SCHEDULE_SUBCASE( case5, edges, weights, roots );
}

TEST_CASE("schedule(case6)" * doctest::test_suite("transform::schedule"))
{
    SCHEDULE_SUBCASE( case6, edges, weights, roots );
}

TEST_CASE("schedule(case7)" * doctest::test_suite("transform::schedule"))
{
    SCHEDULE_SUBCASE( case7, edges, weights, roots );
    SCHEDULE_SUBCASE( case7, edges_v_v, weights_rt, roots_rt );
}

// dead node 3 unreachable : absent from the schedule
TEST_CASE("schedule(case8)" * doctest::test_suite("transform::schedule"))
{
    SCHEDULE_SUBCASE( case8, edges, weights, roots );
    SCHEDULE_SUBCASE( case8, edges_v_v, weights_rt, roots_rt );
}

// heaviest-first beats arg order : [1,2,3,0,4], not [0,1,2,3,4]
TEST_CASE("schedule(case9)" * doctest::test_suite("transform::schedule"))
{
    SCHEDULE_SUBCASE( case9, edges, weights, roots );
    SCHEDULE_SUBCASE( case9, edges_v_v, weights_rt, roots_rt );
}

TEST_CASE("schedule_invariants" * doctest::test_suite("transform::schedule"))
{
    SCHEDULE_INVARIANT_SUBCASE( case2, edges_v_v, weights_rt, roots_rt, 8 );
    SCHEDULE_INVARIANT_SUBCASE( case3, edges_v_v, weights_rt, roots_rt, 7 );
    SCHEDULE_INVARIANT_SUBCASE( case4, edges_v_v, weights_rt, roots_rt, 11 );
    SCHEDULE_INVARIANT_SUBCASE( case5, edges_v_v, weights_rt, roots_rt, 5 );
    SCHEDULE_INVARIANT_SUBCASE( case8, edges_v_v, weights_rt, roots_rt, 4 );
    SCHEDULE_INVARIANT_SUBCASE( case9, edges_sv_sv, weights_rt, roots_rt, 5 );
}

// root id out of range : constant calls fold to the SCHEDULE_INVALID fail
// type, dynamic containers yield Nothing at runtime
TEST_CASE("schedule_rejects_invalid_input" * doctest::test_suite("transform::schedule"))
{
    SCHEDULE_COMPILE_INVALID_SUBCASE( case10, edges, weights, roots );
    SCHEDULE_INVALID_SUBCASE( case10, edges_v_v, weights_rt, roots_rt );
}

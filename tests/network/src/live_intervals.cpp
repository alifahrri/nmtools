#include "nmtools/core/transform/live_intervals.hpp"
#include "nmtools/testing/data/transform/live_intervals.hpp"
#include "nmtools/context/default.hpp"
#include "nmtools/testing/doctest.hpp"

namespace
{
    using nmtools::at;
    using nmtools::len;

    // ids index nodes with starts==position[id], well formed half open
    // intervals end<=len(position), unique ids in strictly ascending schedule
    // order, and exactly one entry per spilled node
    template <typename triple_t, typename position_t, typename spilled_t>
    auto live_intervals_hold(const triple_t& result, const position_t& position
        , const spilled_t& spilled, nm_size_t n)
    {
        auto const& ids    = nmtools::get<0>(result);
        auto const& starts = nmtools::get<1>(result);
        auto const& ends   = nmtools::get<2>(result);
        bool result_ok = true;
        auto k = (nm_size_t)len(ids);
        result_ok = result_ok && ((nm_size_t)len(starts) == k) && ((nm_size_t)len(ends) == k);
        nm_size_t num_spilled = 0;
        for (nm_size_t u=0; u<n; u++) {
            num_spilled += ((nm_size_t)at(spilled,u) != 0);
        }
        result_ok = result_ok && (k == num_spilled);
        for (nm_size_t i=0; result_ok && i<k; i++) {
            auto u = (nm_size_t)at(ids,i);
            result_ok = u < n;
            result_ok = result_ok && ((nm_size_t)at(starts,i) == (nm_size_t)at(position,u));
            result_ok = result_ok && ((nm_size_t)at(ends,i) >= (nm_size_t)at(starts,i));
            result_ok = result_ok && ((nm_size_t)at(ends,i) <= n);
            for (nm_size_t j=0; result_ok && j<i; j++) {
                // unique ids, strictly ascending schedule positions
                result_ok = ((nm_size_t)at(ids,j) != u)
                    && ((nm_size_t)at(starts,j) < (nm_size_t)at(starts,i));
            }
        }
        return result_ok;
    }
}

#define LIVE_INTERVALS_SUBCASE(case_name, ...) \
SUBCASE(#case_name) \
{ \
    NMTOOLS_TESTING_USE_CASE(transform, live_intervals, case_name); \
    using namespace args; \
    auto result = nmtools::functional::live_intervals(__VA_ARGS__); \
    REQUIRE( nmtools::has_value(result) ); \
    auto triple = nmtools::unwrap(result); \
    NMTOOLS_ASSERT_EQUAL( nmtools::get<0>(triple), expect::ids ); \
    NMTOOLS_ASSERT_EQUAL( nmtools::get<1>(triple), expect::starts ); \
    NMTOOLS_ASSERT_EQUAL( nmtools::get<2>(triple), expect::ends ); \
}

#define CONSTEXPR_LIVE_INTERVALS_SUBCASE(case_name, ...) \
SUBCASE(#case_name) \
{ \
    NMTOOLS_TESTING_USE_CASE(transform, live_intervals, case_name); \
    using namespace args; \
    constexpr auto result = nmtools::functional::live_intervals(__VA_ARGS__); \
    REQUIRE( nmtools::has_value(result) ); \
    constexpr auto triple = nmtools::unwrap(result); \
    NMTOOLS_ASSERT_EQUAL( nmtools::get<0>(triple), expect::ids ); \
    NMTOOLS_ASSERT_EQUAL( nmtools::get<1>(triple), expect::starts ); \
    NMTOOLS_ASSERT_EQUAL( nmtools::get<2>(triple), expect::ends ); \
}

#define LIVE_INTERVALS_INVALID_SUBCASE(case_name, ...) \
SUBCASE(#case_name) \
{ \
    NMTOOLS_TESTING_USE_CASE(transform, live_intervals, case_name); \
    using namespace args; \
    auto result = nmtools::functional::live_intervals(__VA_ARGS__); \
    CHECK( !nmtools::has_value(result) ); \
}

#define LIVE_INTERVALS_INVARIANT_SUBCASE(case_name, edges, position, spilled) \
SUBCASE(#case_name) \
{ \
    NMTOOLS_TESTING_USE_CASE(transform, live_intervals, case_name); \
    using namespace args; \
    auto result = nmtools::functional::live_intervals(edges, position, spilled, roots); \
    REQUIRE( nmtools::has_value(result) ); \
    auto triple = nmtools::unwrap(result); \
    CHECK_MESSAGE( (live_intervals_hold(triple, position, spilled, (nm_size_t)len(position))) \
        ,"ids must index nodes with starts==position[id], ends well formed and ascending" ); \
}

TEST_CASE("live_intervals(case1)" * doctest::test_suite("transform::live_intervals"))
{
    LIVE_INTERVALS_SUBCASE( case1, edges, position, spilled, roots );
    LIVE_INTERVALS_SUBCASE( case1, edges_a_a, position_a, spilled_a, roots );
    LIVE_INTERVALS_SUBCASE( case1, edges_sv_sv, position_sv, spilled_sv, roots );
    LIVE_INTERVALS_SUBCASE( case1, edges_v_v, position_v, spilled_v, roots );
}

TEST_CASE("constexpr_live_intervals(case1)" * doctest::test_suite("transform::live_intervals"))
{
    CONSTEXPR_LIVE_INTERVALS_SUBCASE( case1, edges, position_ct, spilled_ct, roots );
}

TEST_CASE("live_intervals(case2)" * doctest::test_suite("transform::live_intervals"))
{
    LIVE_INTERVALS_SUBCASE( case2, edges, position, spilled, roots );
    LIVE_INTERVALS_SUBCASE( case2, edges_a_a, position_a, spilled_a, roots );
    LIVE_INTERVALS_SUBCASE( case2, edges_sv_sv, position, spilled, roots );
    LIVE_INTERVALS_SUBCASE( case2, edges_v_v, position_v, spilled_v, roots );
    LIVE_INTERVALS_SUBCASE( case2, edges_a_sv, position_h, spilled_h, roots );
}

TEST_CASE("constexpr_live_intervals(case2)" * doctest::test_suite("transform::live_intervals"))
{
    CONSTEXPR_LIVE_INTERVALS_SUBCASE( case2, edges, position_ct, spilled_ct, roots );
}

TEST_CASE("live_intervals(case3)" * doctest::test_suite("transform::live_intervals"))
{
    LIVE_INTERVALS_SUBCASE( case3, edges, position, spilled, roots );
    LIVE_INTERVALS_SUBCASE( case3, edges_a_v, position_a, spilled_a, roots );
    LIVE_INTERVALS_SUBCASE( case3, edges_v_sv, position_v, spilled_v, roots );
}

TEST_CASE("constexpr_live_intervals(case3)" * doctest::test_suite("transform::live_intervals"))
{
    CONSTEXPR_LIVE_INTERVALS_SUBCASE( case3, edges, position_ct, spilled_ct, roots );
}

TEST_CASE("live_intervals(case4)" * doctest::test_suite("transform::live_intervals"))
{
    LIVE_INTERVALS_SUBCASE( case4, edges, position, spilled, roots );
    LIVE_INTERVALS_SUBCASE( case4, edges_sv_v, position_sv, spilled_sv, roots );
    LIVE_INTERVALS_SUBCASE( case4, edges_v_v, position_v, spilled_v, roots );
}

TEST_CASE("constexpr_live_intervals(case4)" * doctest::test_suite("transform::live_intervals"))
{
    CONSTEXPR_LIVE_INTERVALS_SUBCASE( case4, edges, position_ct, spilled_ct, roots );
}

// the root rule: t1 is a root and ends at len(position), not at its last
// consumer
TEST_CASE("live_intervals(case5)" * doctest::test_suite("transform::live_intervals"))
{
    LIVE_INTERVALS_SUBCASE( case5, edges, position, spilled, roots );
    LIVE_INTERVALS_SUBCASE( case5, edges_a_a, position_a, spilled_a, roots );
    LIVE_INTERVALS_SUBCASE( case5, edges_v_v, position_v, spilled_v, roots );
}

TEST_CASE("constexpr_live_intervals(case5)" * doctest::test_suite("transform::live_intervals"))
{
    CONSTEXPR_LIVE_INTERVALS_SUBCASE( case5, edges, position_ct, spilled_ct, roots );
}

TEST_CASE("live_intervals(case6)" * doctest::test_suite("transform::live_intervals"))
{
    LIVE_INTERVALS_SUBCASE( case6, edges, position, spilled, roots );
}

// zero length interval for a consumerless spilled value
TEST_CASE("live_intervals(case7)" * doctest::test_suite("transform::live_intervals"))
{
    LIVE_INTERVALS_SUBCASE( case7, edges, position, spilled, roots );
    LIVE_INTERVALS_SUBCASE( case7, edges_v_v, position_v, spilled_v, roots );
}

TEST_CASE("live_intervals_invariants" * doctest::test_suite("transform::live_intervals"))
{
    LIVE_INTERVALS_INVARIANT_SUBCASE( case2, edges, position, spilled );
    LIVE_INTERVALS_INVARIANT_SUBCASE( case3, edges, position, spilled );
    LIVE_INTERVALS_INVARIANT_SUBCASE( case4, edges, position, spilled );
    LIVE_INTERVALS_INVARIANT_SUBCASE( case5, edges, position, spilled );
    LIVE_INTERVALS_INVARIANT_SUBCASE( case7, edges, position, spilled );
    LIVE_INTERVALS_INVARIANT_SUBCASE( case2, edges_v_v, position_v, spilled_v );
    LIVE_INTERVALS_INVARIANT_SUBCASE( case4, edges_v_v, position_v, spilled_v );
}

// position not a permutation, and root id out of range: Nothing at runtime
TEST_CASE("live_intervals_rejects_invalid_input" * doctest::test_suite("transform::live_intervals"))
{
    LIVE_INTERVALS_INVALID_SUBCASE( case8, edges, position, spilled, roots );
    LIVE_INTERVALS_INVALID_SUBCASE( case8, edges_a_a, position_a, spilled_a, roots );
    LIVE_INTERVALS_INVALID_SUBCASE( case8, edges_v_v, position_v, spilled_v, roots );
    LIVE_INTERVALS_INVALID_SUBCASE( case10, edges, position, spilled, roots );
    LIVE_INTERVALS_INVALID_SUBCASE( case10, edges_v_v, position_v, spilled_v, roots );
}

// len(position) != node count: the dynamic lengths hit the runtime guard...
TEST_CASE("live_intervals_rejects_mismatched_length" * doctest::test_suite("transform::live_intervals"))
{
    LIVE_INTERVALS_INVALID_SUBCASE( case9, edges_v_v, position_v, spilled_v, roots );
    LIVE_INTERVALS_INVALID_SUBCASE( case9, edges_v_v, position_h, spilled_v, roots );
}

// ...while fixed sizes are rejected at compile time
TEST_CASE("live_intervals_rejects_constant_mismatched_length" * doctest::test_suite("transform::live_intervals"))
{
    NMTOOLS_TESTING_USE_CASE(transform, live_intervals, case9);
    using namespace args;
    static_assert(nmtools::meta::is_fail_v<
        decltype(nmtools::functional::live_intervals(edges, position, spilled, roots))>
        ,"fixed len(position) != node count must be a fail type");
    CHECK( true );
}

// all inputs constant : a non-permutation position folds to the
// LIVE_INTERVALS_INVALID fail type at compile time
TEST_CASE("live_intervals_rejects_constant_invalid" * doctest::test_suite("transform::live_intervals"))
{
    using namespace nmtools::literals;
    constexpr auto edges    = nmtools_tuple{nmtools_tuple{}, nmtools_tuple{}, nmtools_tuple{}};
    constexpr auto position = nmtools_tuple{0_ct, 1_ct, 1_ct};
    constexpr auto spilled  = nmtools_tuple{1_ct, 1_ct, 0_ct};
    constexpr auto roots    = nmtools_tuple{};
    static_assert(nmtools::meta::is_same_v<
        decltype(nmtools::functional::live_intervals(edges, position, spilled, roots))
        , nmtools::meta::error::LIVE_INTERVALS_INVALID<
            std::remove_const_t<decltype(edges)>
            ,std::remove_const_t<decltype(position)>
            ,std::remove_const_t<decltype(spilled)>
            ,std::remove_const_t<decltype(roots)>> >
        ,"constant non-permutation must fold to LIVE_INTERVALS_INVALID");
    CHECK( true );
}

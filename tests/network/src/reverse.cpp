#include "nmtools/network/reverse.hpp"
#include "nmtools/testing/data/network/reverse.hpp"
#include "nmtools/context/default.hpp"
#include "nmtools/testing/doctest.hpp"

namespace
{
    // multiset check : edge (u -> v) appears in adj exactly as often as
    // edge (v -> u) appears in rev , parallel edges included
    template <typename row_t, typename index_t>
    nm_size_t count_in(const row_t& row, index_t x)
    {
        nm_size_t n = 0;
        for (nm_size_t j=0; j<(nm_size_t)nmtools::len(row); j++) {
            if ((nm_size_t)nmtools::at(row,j) == (nm_size_t)x) {
                n++;
            }
        }
        return n;
    }

    template <typename rev_t, typename adj_t>
    bool is_reverse_of(const rev_t& rev, const adj_t& adj)
    {
        auto num_nodes = nmtools::len(adj);
        if ((nm_size_t)nmtools::len(rev) != (nm_size_t)num_nodes) {
            return false;
        }
        for (nm_size_t u=0; u<(nm_size_t)num_nodes; u++) {
            const auto& neighbors = nmtools::at(adj,u);
            for (nm_size_t j=0; j<(nm_size_t)nmtools::len(neighbors); j++) {
                auto v = (nm_size_t)nmtools::at(neighbors,j);
                if (v >= (nm_size_t)num_nodes) {
                    return false;
                }
                if (count_in(nmtools::at(adj,u),v) != count_in(nmtools::at(rev,v),u)) {
                    return false;
                }
            }
        }
        return true;
    }

    // sources are appended in ascending node order : rows are non-decreasing
    // (equal neighbours mean parallel edges)
    template <typename adjacency_list_t>
    bool has_non_decreasing_rows(const adjacency_list_t& adj)
    {
        auto num_nodes = nmtools::len(adj);
        for (nm_size_t u=0; u<(nm_size_t)num_nodes; u++) {
            const auto& neighbors = nmtools::at(adj,u);
            auto num_neighbors = (nm_size_t)nmtools::len(neighbors);
            for (nm_size_t j=1; j<num_neighbors; j++) {
                if (!((nm_size_t)nmtools::at(neighbors,j-1) <= (nm_size_t)nmtools::at(neighbors,j))) {
                    return false;
                }
            }
        }
        return true;
    }
}

using nmtools::has_value, nmtools::unwrap;

#define REVERSE_SUBCASE(case_name, ...) \
SUBCASE(#case_name) \
{ \
    NMTOOLS_TESTING_USE_CASE(network, reverse, case_name); \
    using namespace args; \
    auto result = nmtools::network::reverse(__VA_ARGS__); \
    NMTOOLS_ASSERT_EQUAL( result, expect::reversed ); \
}

#define CONSTEXPR_REVERSE_SUBCASE(case_name, ...) \
SUBCASE(#case_name) \
{ \
    NMTOOLS_TESTING_USE_CASE(network, reverse, case_name); \
    using namespace args; \
    constexpr auto result = nmtools::network::reverse(__VA_ARGS__); \
    NMTOOLS_ASSERT_EQUAL( result, expect::reversed ); \
}

// NOTE: the invariants are checked on runtime containers only, constant ones
// cannot be indexed with a runtime index
#define REVERSE_INVARIANTS_SUBCASE(case_name, adj_list) \
SUBCASE(#case_name) \
{ \
    NMTOOLS_TESTING_USE_CASE(network, reverse, case_name); \
    using namespace args; \
    auto result = nmtools::network::reverse(adj_list); \
    REQUIRE_MESSAGE( has_value(result), "expected an adjacency list instead of Nothing" ); \
    auto reversed = unwrap(result); \
    CHECK_MESSAGE( is_reverse_of(reversed, adj_list), "edges do not match the forward graph" ); \
    CHECK_MESSAGE( has_non_decreasing_rows(reversed), "rows are not non-decreasing" ); \
    NMTOOLS_ASSERT_EQUAL( nmtools::len(reversed), nmtools::len(adj_list) ); \
}

// reversing twice must return the original adjacency list ; compared against
// the input container itself , which lists its neighbours ascending , so the
// multiset equality is a full element-wise equality
#define REVERSE_INVOLUTION_SUBCASE(case_name, adj_list) \
SUBCASE(#case_name) \
{ \
    NMTOOLS_TESTING_USE_CASE(network, reverse, case_name); \
    using namespace args; \
    auto once = nmtools::network::reverse(adj_list); \
    auto twice = nmtools::network::reverse(once); \
    NMTOOLS_ASSERT_EQUAL( twice, adj_list ); \
}

#define REVERSE_ALL_VARIANTS(case_name) \
    REVERSE_SUBCASE( case_name, list_a_a ); \
    REVERSE_SUBCASE( case_name, list_a_sv ); \
    REVERSE_SUBCASE( case_name, list_a_v ); \
    REVERSE_SUBCASE( case_name, list_sv_sv ); \
    REVERSE_SUBCASE( case_name, list_sv_v ); \
    REVERSE_SUBCASE( case_name, list_v_sv ); \
    REVERSE_SUBCASE( case_name, list_v_v ); \
    REVERSE_SUBCASE( case_name, list );

#define CONSTEXPR_REVERSE_ALL_VARIANTS(case_name) \
    CONSTEXPR_REVERSE_SUBCASE( case_name, list_a_a_ct ); \
    CONSTEXPR_REVERSE_SUBCASE( case_name, list_a_sv_ct ); \
    CONSTEXPR_REVERSE_SUBCASE( case_name, list_sv_sv_ct ); \
    CONSTEXPR_REVERSE_SUBCASE( case_name, list );

TEST_CASE("reverse(case1)" * doctest::test_suite("network::reverse"))
{
    REVERSE_ALL_VARIANTS( case1 );
}

TEST_CASE("constexpr_reverse(case1)" * doctest::test_suite("network::reverse"))
{
    CONSTEXPR_REVERSE_ALL_VARIANTS( case1 );
}

TEST_CASE("reverse(case2)" * doctest::test_suite("network::reverse"))
{
    REVERSE_ALL_VARIANTS( case2 );
}

TEST_CASE("constexpr_reverse(case2)" * doctest::test_suite("network::reverse"))
{
    CONSTEXPR_REVERSE_ALL_VARIANTS( case2 );
}

TEST_CASE("reverse(case3)" * doctest::test_suite("network::reverse"))
{
    REVERSE_ALL_VARIANTS( case3 );
}

TEST_CASE("constexpr_reverse(case3)" * doctest::test_suite("network::reverse"))
{
    CONSTEXPR_REVERSE_ALL_VARIANTS( case3 );
}

TEST_CASE("reverse(case4)" * doctest::test_suite("network::reverse"))
{
    REVERSE_ALL_VARIANTS( case4 );
}

TEST_CASE("constexpr_reverse(case4)" * doctest::test_suite("network::reverse"))
{
    CONSTEXPR_REVERSE_ALL_VARIANTS( case4 );
}

TEST_CASE("reverse(case5)" * doctest::test_suite("network::reverse"))
{
    REVERSE_ALL_VARIANTS( case5 );
}

TEST_CASE("constexpr_reverse(case5)" * doctest::test_suite("network::reverse"))
{
    CONSTEXPR_REVERSE_ALL_VARIANTS( case5 );
}

TEST_CASE("reverse(case6)" * doctest::test_suite("network::reverse"))
{
    REVERSE_ALL_VARIANTS( case6 );
}

TEST_CASE("constexpr_reverse(case6)" * doctest::test_suite("network::reverse"))
{
    CONSTEXPR_REVERSE_ALL_VARIANTS( case6 );
}

TEST_CASE("reverse(case7)" * doctest::test_suite("network::reverse"))
{
    REVERSE_ALL_VARIANTS( case7 );
}

TEST_CASE("constexpr_reverse(case7)" * doctest::test_suite("network::reverse"))
{
    CONSTEXPR_REVERSE_ALL_VARIANTS( case7 );
}

TEST_CASE("reverse(case8)" * doctest::test_suite("network::reverse"))
{
    REVERSE_ALL_VARIANTS( case8 );
}

TEST_CASE("constexpr_reverse(case8)" * doctest::test_suite("network::reverse"))
{
    CONSTEXPR_REVERSE_ALL_VARIANTS( case8 );
}

TEST_CASE("reverse(case9)" * doctest::test_suite("network::reverse"))
{
    REVERSE_ALL_VARIANTS( case9 );
}

TEST_CASE("constexpr_reverse(case9)" * doctest::test_suite("network::reverse"))
{
    CONSTEXPR_REVERSE_ALL_VARIANTS( case9 );
}

TEST_CASE("reverse_invariants" * doctest::test_suite("network::reverse"))
{
    REVERSE_INVARIANTS_SUBCASE( case1, list_a_sv );
    REVERSE_INVARIANTS_SUBCASE( case2, list_a_sv );
    REVERSE_INVARIANTS_SUBCASE( case3, list_a_sv );
    REVERSE_INVARIANTS_SUBCASE( case4, list_a_sv );
    REVERSE_INVARIANTS_SUBCASE( case5, list_a_sv );
    REVERSE_INVARIANTS_SUBCASE( case6, list_a_sv );
    REVERSE_INVARIANTS_SUBCASE( case7, list_a_sv );
    REVERSE_INVARIANTS_SUBCASE( case8, list_a_sv );
    REVERSE_INVARIANTS_SUBCASE( case9, list_a_sv );

    REVERSE_INVARIANTS_SUBCASE( case2, list_v_v );
    REVERSE_INVARIANTS_SUBCASE( case6, list_v_v );
    REVERSE_INVARIANTS_SUBCASE( case9, list_v_v );
}

TEST_CASE("reverse_involution" * doctest::test_suite("network::reverse"))
{
    REVERSE_INVOLUTION_SUBCASE( case1, list_a_sv );
    REVERSE_INVOLUTION_SUBCASE( case2, list_a_sv );
    REVERSE_INVOLUTION_SUBCASE( case3, list_a_sv );
    REVERSE_INVOLUTION_SUBCASE( case4, list_a_sv );
    REVERSE_INVOLUTION_SUBCASE( case5, list_a_sv );
    REVERSE_INVOLUTION_SUBCASE( case6, list_a_sv );
    REVERSE_INVOLUTION_SUBCASE( case7, list_a_sv );
    REVERSE_INVOLUTION_SUBCASE( case8, list_a_sv );
    REVERSE_INVOLUTION_SUBCASE( case9, list_a_sv );
}

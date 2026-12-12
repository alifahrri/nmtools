#include "nmtools/network/multi_source_dijkstra.hpp"
#include "nmtools/testing/data/network/multi_source_dijkstra.hpp"
#include "nmtools/context/default.hpp"
#include "nmtools/testing/doctest.hpp"

// NOTE: only adjacency-list variants are tested (no digraph/map_ids ones) ,
// matching bfs_edges / bfs_layers scope . Edge weights arrive as a separate
// container parallel to the adjacency rows ; the weight container type does
// not need to mirror the adjacency container type , so every runtime variant
// shares weights_rt .
//
// Subcase label conventions inside each TEST_CASE:
//   caseN        runtime adjacency list + runtime sources + runtime weights
//   caseN_ct     constant adjacency list + sources + weights , folded
//
// Sources are a scalar index for most cases and an index array
// ( nx.multi_source_dijkstra accepts any non-empty collection ) for
// case5/case7 . Cases 8-10 are invalid inputs : runtime yields Nothing ;
// constant folds yield a fail type , asserted via static_assert in dedicated
// TEST_CASEs because NMTOOLS_ASSERT_EQUAL cannot stringify fail types .
//
// WARNING: `#name##suffix` is undefined preprocessor behaviour (gcc parses it
// as a string-literal UDL), so every subcase label below is passed explicitly.

#define MSD_SUBCASE(label, case_name, ...) \
SUBCASE(#label) \
{ \
    NMTOOLS_TESTING_USE_CASE(network, multi_source_dijkstra, case_name); \
    using namespace args; \
    auto result = nmtools::network::multi_source_dijkstra(__VA_ARGS__); \
    NMTOOLS_ASSERT_EQUAL( result, expect::result ); \
}

TEST_CASE("multi_source_dijkstra(case1)" * doctest::test_suite("network::multi_source_dijkstra"))
{
    MSD_SUBCASE( case1, case1, list_a_sv, node_idx, weights_rt );
    MSD_SUBCASE( case1_a_v, case1, list_a_v, node_idx, weights_rt );
    MSD_SUBCASE( case1_sv_sv, case1, list_sv_sv, node_idx, weights_rt );
    MSD_SUBCASE( case1_sv_v, case1, list_sv_v, node_idx, weights_rt );
    MSD_SUBCASE( case1_v_sv, case1, list_v_sv, node_idx, weights_rt );
    MSD_SUBCASE( case1_v_v, case1, list_v_v, node_idx, weights_rt );

    MSD_SUBCASE( case1_ct, case1, list, node_idx_ct, weights );
}

TEST_CASE("multi_source_dijkstra(case2)" * doctest::test_suite("network::multi_source_dijkstra"))
{
    MSD_SUBCASE( case2, case2, list_a_sv, node_idx, weights_rt );
    MSD_SUBCASE( case2_a_v, case2, list_a_v, node_idx, weights_rt );
    MSD_SUBCASE( case2_sv_sv, case2, list_sv_sv, node_idx, weights_rt );
    MSD_SUBCASE( case2_sv_v, case2, list_sv_v, node_idx, weights_rt );
    MSD_SUBCASE( case2_v_sv, case2, list_v_sv, node_idx, weights_rt );
    MSD_SUBCASE( case2_v_v, case2, list_v_v, node_idx, weights_rt );

    MSD_SUBCASE( case2_ct, case2, list, node_idx_ct, weights );
}

TEST_CASE("multi_source_dijkstra(case3)" * doctest::test_suite("network::multi_source_dijkstra"))
{
    MSD_SUBCASE( case3, case3, list_a_sv, node_idx, weights_rt );
    MSD_SUBCASE( case3_a_v, case3, list_a_v, node_idx, weights_rt );
    MSD_SUBCASE( case3_sv_sv, case3, list_sv_sv, node_idx, weights_rt );
    MSD_SUBCASE( case3_sv_v, case3, list_sv_v, node_idx, weights_rt );
    MSD_SUBCASE( case3_v_sv, case3, list_v_sv, node_idx, weights_rt );
    MSD_SUBCASE( case3_v_v, case3, list_v_v, node_idx, weights_rt );

    MSD_SUBCASE( case3_ct, case3, list, node_idx_ct, weights );
}

TEST_CASE("multi_source_dijkstra(case4)" * doctest::test_suite("network::multi_source_dijkstra"))
{
    MSD_SUBCASE( case4, case4, list_a_sv, node_idx, weights_rt );
    MSD_SUBCASE( case4_a_v, case4, list_a_v, node_idx, weights_rt );
    MSD_SUBCASE( case4_sv_sv, case4, list_sv_sv, node_idx, weights_rt );
    MSD_SUBCASE( case4_sv_v, case4, list_sv_v, node_idx, weights_rt );
    MSD_SUBCASE( case4_v_sv, case4, list_v_sv, node_idx, weights_rt );
    MSD_SUBCASE( case4_v_v, case4, list_v_v, node_idx, weights_rt );

    MSD_SUBCASE( case4_ct, case4, list, node_idx_ct, weights );
}

// multi-source ; node 2 reached cheaper via 1 than via the direct edge
TEST_CASE("multi_source_dijkstra(case5)" * doctest::test_suite("network::multi_source_dijkstra"))
{
    MSD_SUBCASE( case5, case5, list_a_sv, sources, weights_rt );
    MSD_SUBCASE( case5_a_v, case5, list_a_v, sources, weights_rt );
    MSD_SUBCASE( case5_sv_sv, case5, list_sv_sv, sources, weights_rt );
    MSD_SUBCASE( case5_sv_v, case5, list_sv_v, sources, weights_rt );
    MSD_SUBCASE( case5_v_sv, case5, list_v_sv, sources, weights_rt );
    MSD_SUBCASE( case5_v_v, case5, list_v_v, sources, weights_rt );

    MSD_SUBCASE( case5_ct, case5, list, sources_ct, weights );
}

TEST_CASE("multi_source_dijkstra(case6)" * doctest::test_suite("network::multi_source_dijkstra"))
{
    MSD_SUBCASE( case6, case6, list_a_sv, node_idx, weights_rt );
    MSD_SUBCASE( case6_a_v, case6, list_a_v, node_idx, weights_rt );
    MSD_SUBCASE( case6_sv_sv, case6, list_sv_sv, node_idx, weights_rt );
    MSD_SUBCASE( case6_sv_v, case6, list_sv_v, node_idx, weights_rt );
    MSD_SUBCASE( case6_v_sv, case6, list_v_sv, node_idx, weights_rt );
    MSD_SUBCASE( case6_v_v, case6, list_v_v, node_idx, weights_rt );

    MSD_SUBCASE( case6_ct, case6, list, node_idx_ct, weights );
}

// duplicate sources deduplicate ; upstream node stays unreachable
TEST_CASE("multi_source_dijkstra(case7)" * doctest::test_suite("network::multi_source_dijkstra"))
{
    MSD_SUBCASE( case7, case7, list_a_sv, sources, weights_rt );
    MSD_SUBCASE( case7_a_v, case7, list_a_v, sources, weights_rt );
    MSD_SUBCASE( case7_sv_sv, case7, list_sv_sv, sources, weights_rt );
    MSD_SUBCASE( case7_sv_v, case7, list_sv_v, sources, weights_rt );
    MSD_SUBCASE( case7_v_sv, case7, list_v_sv, sources, weights_rt );
    MSD_SUBCASE( case7_v_v, case7, list_v_v, sources, weights_rt );

    MSD_SUBCASE( case7_ct, case7, list, sources_ct, weights );
}

// negative weight -> Nothing at runtime ...
TEST_CASE("multi_source_dijkstra(case8)" * doctest::test_suite("network::multi_source_dijkstra"))
{
    MSD_SUBCASE( case8, case8, list_a_sv, node_idx, weights_rt );
    MSD_SUBCASE( case8_a_v, case8, list_a_v, node_idx, weights_rt );
    MSD_SUBCASE( case8_sv_sv, case8, list_sv_sv, node_idx, weights_rt );
    MSD_SUBCASE( case8_sv_v, case8, list_sv_v, node_idx, weights_rt );
    MSD_SUBCASE( case8_v_sv, case8, list_v_sv, node_idx, weights_rt );
    MSD_SUBCASE( case8_v_v, case8, list_v_v, node_idx, weights_rt );
}

// ... and a fail type when folded
TEST_CASE("multi_source_dijkstra(case8)_rejects_constant_negative_weight" * doctest::test_suite("network::multi_source_dijkstra"))
{
    NMTOOLS_TESTING_USE_CASE(network, multi_source_dijkstra, case8);
    using namespace args;
    static_assert(nmtools::meta::is_fail_v<decltype(nmtools::network::multi_source_dijkstra(list, node_idx_ct, weights))>
        ,"negative edge weight must be rejected with a fail type");
    CHECK( true );
}

// source out of range -> Nothing at runtime ...
TEST_CASE("multi_source_dijkstra(case9)" * doctest::test_suite("network::multi_source_dijkstra"))
{
    MSD_SUBCASE( case9, case9, list_a_sv, node_idx, weights_rt );
    MSD_SUBCASE( case9_a_v, case9, list_a_v, node_idx, weights_rt );
    MSD_SUBCASE( case9_sv_sv, case9, list_sv_sv, node_idx, weights_rt );
    MSD_SUBCASE( case9_sv_v, case9, list_sv_v, node_idx, weights_rt );
    MSD_SUBCASE( case9_v_sv, case9, list_v_sv, node_idx, weights_rt );
    MSD_SUBCASE( case9_v_v, case9, list_v_v, node_idx, weights_rt );
}

// ... and a fail type when folded
TEST_CASE("multi_source_dijkstra(case9)_rejects_constant_out_of_range" * doctest::test_suite("network::multi_source_dijkstra"))
{
    NMTOOLS_TESTING_USE_CASE(network, multi_source_dijkstra, case9);
    using namespace args;
    static_assert(nmtools::meta::is_fail_v<decltype(nmtools::network::multi_source_dijkstra(list, node_idx_ct, weights))>
        ,"constant out-of-range source must be rejected with a fail type");
    CHECK( true );
}

// empty graph -> Nothing
TEST_CASE("multi_source_dijkstra(case10)" * doctest::test_suite("network::multi_source_dijkstra"))
{
    MSD_SUBCASE( case10, case10, list, node_idx, weights_rt );
}

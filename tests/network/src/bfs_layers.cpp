#include "nmtools/network/bfs_layers.hpp"
#include "nmtools/testing/data/network/bfs_layers.hpp"
#include "nmtools/context/default.hpp"
#include "nmtools/testing/doctest.hpp"

// NOTE: only adjacency-list variants are tested (no digraph/map_ids ones) :
// map_ids over nested row containers is not part of the contract yet ,
// matching bfs_edges' scope.
//
// Subcase label conventions inside each TEST_CASE:
//   caseN        runtime adjacency list + runtime source(s)
//   caseN_ct     constant adjacency list + constant source(s) , folded
//
// Sources are a scalar index for most cases and an index array (multi-
// source BFS , nx.bfs_layers accepts both) for case6/case7.
//
// WARNING: `#name##suffix` is undefined preprocessor behaviour (gcc parses it
// as a string-literal UDL), so every subcase label below is passed explicitly.

#define BFS_LAYERS_SUBCASE(label, case_name, ...) \
SUBCASE(#label) \
{ \
    NMTOOLS_TESTING_USE_CASE(network, bfs_layers, case_name); \
    using namespace args; \
    auto result = nmtools::network::bfs_layers(__VA_ARGS__); \
    NMTOOLS_ASSERT_EQUAL( result, expect::layers ); \
}

TEST_CASE("bfs_layers(case1)" * doctest::test_suite("network::bfs_layers"))
{
    BFS_LAYERS_SUBCASE( case1, case1, list_a_sv, node_idx );
    BFS_LAYERS_SUBCASE( case1_a_v, case1, list_a_v, node_idx );
    BFS_LAYERS_SUBCASE( case1_sv_sv, case1, list_sv_sv, node_idx );
    BFS_LAYERS_SUBCASE( case1_sv_v, case1, list_sv_v, node_idx );
    BFS_LAYERS_SUBCASE( case1_v_sv, case1, list_v_sv, node_idx );
    BFS_LAYERS_SUBCASE( case1_v_v, case1, list_v_v, node_idx );

    BFS_LAYERS_SUBCASE( case1_ct, case1, list, node_idx_ct );

}

TEST_CASE("bfs_layers(case2)" * doctest::test_suite("network::bfs_layers"))
{
    BFS_LAYERS_SUBCASE( case2, case2, list_a_sv, node_idx );
    BFS_LAYERS_SUBCASE( case2_a_v, case2, list_a_v, node_idx );
    BFS_LAYERS_SUBCASE( case2_sv_sv, case2, list_sv_sv, node_idx );
    BFS_LAYERS_SUBCASE( case2_sv_v, case2, list_sv_v, node_idx );
    BFS_LAYERS_SUBCASE( case2_v_sv, case2, list_v_sv, node_idx );
    BFS_LAYERS_SUBCASE( case2_v_v, case2, list_v_v, node_idx );

    BFS_LAYERS_SUBCASE( case2_ct, case2, list, node_idx_ct );

}

TEST_CASE("bfs_layers(case3)" * doctest::test_suite("network::bfs_layers"))
{
    BFS_LAYERS_SUBCASE( case3, case3, list_a_sv, node_idx );
    BFS_LAYERS_SUBCASE( case3_a_v, case3, list_a_v, node_idx );
    BFS_LAYERS_SUBCASE( case3_sv_sv, case3, list_sv_sv, node_idx );
    BFS_LAYERS_SUBCASE( case3_sv_v, case3, list_sv_v, node_idx );
    BFS_LAYERS_SUBCASE( case3_v_sv, case3, list_v_sv, node_idx );
    BFS_LAYERS_SUBCASE( case3_v_v, case3, list_v_v, node_idx );

    BFS_LAYERS_SUBCASE( case3_ct, case3, list, node_idx_ct );

}

TEST_CASE("bfs_layers(case4)" * doctest::test_suite("network::bfs_layers"))
{
    BFS_LAYERS_SUBCASE( case4, case4, list_a_sv, node_idx );
    BFS_LAYERS_SUBCASE( case4_a_v, case4, list_a_v, node_idx );
    BFS_LAYERS_SUBCASE( case4_sv_sv, case4, list_sv_sv, node_idx );
    BFS_LAYERS_SUBCASE( case4_sv_v, case4, list_sv_v, node_idx );
    BFS_LAYERS_SUBCASE( case4_v_sv, case4, list_v_sv, node_idx );
    BFS_LAYERS_SUBCASE( case4_v_v, case4, list_v_v, node_idx );

    BFS_LAYERS_SUBCASE( case4_ct, case4, list, node_idx_ct );

}

TEST_CASE("bfs_layers(case5)" * doctest::test_suite("network::bfs_layers"))
{
    BFS_LAYERS_SUBCASE( case5, case5, list_a_sv, node_idx );
    BFS_LAYERS_SUBCASE( case5_a_v, case5, list_a_v, node_idx );
    BFS_LAYERS_SUBCASE( case5_sv_sv, case5, list_sv_sv, node_idx );
    BFS_LAYERS_SUBCASE( case5_sv_v, case5, list_sv_v, node_idx );
    BFS_LAYERS_SUBCASE( case5_v_sv, case5, list_v_sv, node_idx );
    BFS_LAYERS_SUBCASE( case5_v_v, case5, list_v_v, node_idx );

    BFS_LAYERS_SUBCASE( case5_ct, case5, list, node_idx_ct );

}

// multi-source from both ends of a chain ; sources share level 0
TEST_CASE("bfs_layers(case6)" * doctest::test_suite("network::bfs_layers"))
{
    BFS_LAYERS_SUBCASE( case6, case6, list_a_sv, sources );
    BFS_LAYERS_SUBCASE( case6_a_v, case6, list_a_v, sources );
    BFS_LAYERS_SUBCASE( case6_sv_sv, case6, list_sv_sv, sources );
    BFS_LAYERS_SUBCASE( case6_sv_v, case6, list_sv_v, sources );
    BFS_LAYERS_SUBCASE( case6_v_sv, case6, list_v_sv, sources );
    BFS_LAYERS_SUBCASE( case6_v_v, case6, list_v_v, sources );

    BFS_LAYERS_SUBCASE( case6_ct, case6, list, sources_ct );

}

// duplicate sources deduplicate on level 0
TEST_CASE("bfs_layers(case7)" * doctest::test_suite("network::bfs_layers"))
{
    BFS_LAYERS_SUBCASE( case7, case7, list_a_sv, sources );
    BFS_LAYERS_SUBCASE( case7_a_v, case7, list_a_v, sources );
    BFS_LAYERS_SUBCASE( case7_sv_sv, case7, list_sv_sv, sources );
    BFS_LAYERS_SUBCASE( case7_sv_v, case7, list_sv_v, sources );
    BFS_LAYERS_SUBCASE( case7_v_sv, case7, list_v_sv, sources );
    BFS_LAYERS_SUBCASE( case7_v_v, case7, list_v_v, sources );

    BFS_LAYERS_SUBCASE( case7_ct, case7, list, sources_ct );

}

// single node ; one layer holding the source
TEST_CASE("bfs_layers(case8)" * doctest::test_suite("network::bfs_layers"))
{
    BFS_LAYERS_SUBCASE( case8, case8, list_a_sv, node_idx );
    BFS_LAYERS_SUBCASE( case8_a_v, case8, list_a_v, node_idx );
    BFS_LAYERS_SUBCASE( case8_sv_sv, case8, list_sv_sv, node_idx );
    BFS_LAYERS_SUBCASE( case8_sv_v, case8, list_sv_v, node_idx );
    BFS_LAYERS_SUBCASE( case8_v_sv, case8, list_v_sv, node_idx );
    BFS_LAYERS_SUBCASE( case8_v_v, case8, list_v_v, node_idx );

    BFS_LAYERS_SUBCASE( case8_ct, case8, list, node_idx_ct );

}

// source out of range -> Nothing
TEST_CASE("bfs_layers(case9)" * doctest::test_suite("network::bfs_layers"))
{
    BFS_LAYERS_SUBCASE( case9, case9, list_a_sv, node_idx );
    BFS_LAYERS_SUBCASE( case9_a_v, case9, list_a_v, node_idx );
    BFS_LAYERS_SUBCASE( case9_sv_sv, case9, list_sv_sv, node_idx );
    BFS_LAYERS_SUBCASE( case9_sv_v, case9, list_sv_v, node_idx );
    BFS_LAYERS_SUBCASE( case9_v_sv, case9, list_v_sv, node_idx );
    BFS_LAYERS_SUBCASE( case9_v_v, case9, list_v_v, node_idx );

}

// a constant out-of-range source must fold to a fail type instead of a
// value ; NMTOOLS_ASSERT_EQUAL cannot stringify or compare fail types
TEST_CASE("bfs_layers(case9)_rejects_constant_out_of_range" * doctest::test_suite("network::bfs_layers"))
{
    NMTOOLS_TESTING_USE_CASE(network, bfs_layers, case9);
    using namespace args;
    static_assert(nmtools::meta::is_fail_v<decltype(nmtools::network::bfs_layers(list, node_idx_ct))>
        ,"constant out-of-range source must be rejected with a fail type");
    CHECK( true );
}
// empty graph -> Nothing
TEST_CASE("bfs_layers(case10)" * doctest::test_suite("network::bfs_layers"))
{
    BFS_LAYERS_SUBCASE( case10, case10, list, node_idx );

}

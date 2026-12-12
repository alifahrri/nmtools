#ifndef NMTOOLS_TESTING_DATA_NETWORK_MULTI_SOURCE_DIJKSTRA_HPP
#define NMTOOLS_TESTING_DATA_NETWORK_MULTI_SOURCE_DIJKSTRA_HPP

#include "nmtools/testing/testing.hpp"
#include "nmtools/testing/network_cast.hpp"

// Mirrors nx.multi_source_dijkstra : shortest distances from a set of
// sources over weighted edges
// Distances and weights are integers here
NMTOOLS_TESTING_DECLARE_CASE(network, multi_source_dijkstra)
{
    using nmtools_array;
    using nmtools_tuple;
    using namespace literals;

    // sentinel for unreachable nodes and source predecessors
    static constexpr nm_size_t INF = std::numeric_limits<nm_size_t>::max();

    // path 0->1->2->3 with growing costs
    NMTOOLS_TESTING_DECLARE_ARGS(case1)
    {
        constexpr inline auto list = nmtools_tuple{
            nmtools_tuple{1_ct},
            nmtools_tuple{2_ct},
            nmtools_tuple{3_ct},
            nmtools_tuple{}
        };
        constexpr inline auto weights = nmtools_tuple{
            nmtools_tuple{1_ct},
            nmtools_tuple{2_ct},
            nmtools_tuple{3_ct},
            nmtools_tuple{}
        };
        inline const auto weights_rt = nmtools_list<nmtools_list<int>>{
            {1}, {2}, {3}, {}
        };
        constexpr inline auto node_idx = 0;
        inline auto node_idx_ct = 0_ct;

        NMTOOLS_CAST_NETWORK(list)
        NMTOOLS_CONSTEXPR_CAST_NETWORK(list)
    }
    NMTOOLS_TESTING_DECLARE_EXPECT(case1)
    {
        constexpr inline auto result = nmtools_tuple{
            nmtools_array<nm_size_t,4>{0, 1, 3, 6},
            nmtools_array<nm_size_t,4>{INF, 0, 1, 2}
        };
    }

    // diamond ; the cheap long-way-around must lose to the short path
    NMTOOLS_TESTING_DECLARE_ARGS(case2)
    {
        constexpr inline auto list = nmtools_tuple{
            nmtools_tuple{1_ct, 2_ct},
            nmtools_tuple{3_ct},
            nmtools_tuple{3_ct},
            nmtools_tuple{}
        };
        constexpr inline auto weights = nmtools_tuple{
            nmtools_tuple{1_ct, 4_ct},
            nmtools_tuple{2_ct},
            nmtools_tuple{1_ct},
            nmtools_tuple{}
        };
        inline const auto weights_rt = nmtools_list<nmtools_list<int>>{
            {1, 4}, {2}, {1}, {}
        };
        constexpr inline auto node_idx = 0;
        inline auto node_idx_ct = 0_ct;

        NMTOOLS_CAST_NETWORK(list)
        NMTOOLS_CONSTEXPR_CAST_NETWORK(list)
    }
    NMTOOLS_TESTING_DECLARE_EXPECT(case2)
    {
        constexpr inline auto result = nmtools_tuple{
            nmtools_array<nm_size_t,4>{0, 1, 4, 3},
            nmtools_array<nm_size_t,4>{INF, 0, 0, 1}
        };
    }

    // detour ; the direct edge must be relaxed away after first settlement
    NMTOOLS_TESTING_DECLARE_ARGS(case3)
    {
        constexpr inline auto list = nmtools_tuple{
            nmtools_tuple{1_ct, 2_ct},
            nmtools_tuple{},
            nmtools_tuple{1_ct}
        };
        constexpr inline auto weights = nmtools_tuple{
            nmtools_tuple{5_ct, 1_ct},
            nmtools_tuple{},
            nmtools_tuple{1_ct}
        };
        inline const auto weights_rt = nmtools_list<nmtools_list<int>>{
            {5, 1}, {}, {1}};
        constexpr inline auto node_idx = 0;
        inline auto node_idx_ct = 0_ct;

        NMTOOLS_CAST_NETWORK(list)
        NMTOOLS_CONSTEXPR_CAST_NETWORK(list)
    }
    NMTOOLS_TESTING_DECLARE_EXPECT(case3)
    {
        // 0->1 costs 5 directly but only 1+1 through 2
        constexpr inline auto result = nmtools_tuple{
            nmtools_array<nm_size_t,3>{0, 2, 1},
            nmtools_array<nm_size_t,3>{INF, 2, 0}
        };
    }

    // disconnected ; unreached nodes keep INF distance and predecessor
    NMTOOLS_TESTING_DECLARE_ARGS(case4)
    {
        constexpr inline auto list = nmtools_tuple{
            nmtools_tuple{1_ct},
            nmtools_tuple{},
            nmtools_tuple{}
        };
        constexpr inline auto weights = nmtools_tuple{
            nmtools_tuple{7_ct},
            nmtools_tuple{},
            nmtools_tuple{}
        };
        inline const auto weights_rt = nmtools_list<nmtools_list<int>>{
            {7}, {}, {}
        };
        constexpr inline auto node_idx = 0;
        inline auto node_idx_ct = 0_ct;

        NMTOOLS_CAST_NETWORK(list)
        NMTOOLS_CONSTEXPR_CAST_NETWORK(list)
    }
    NMTOOLS_TESTING_DECLARE_EXPECT(case4)
    {
        constexpr inline auto result = nmtools_tuple{
            nmtools_array<nm_size_t,3>{0, 7, INF},
            nmtools_array<nm_size_t,3>{INF, 0, INF}
        };
    }

    // multi-source from both ends of a chain ; node 2 is cheaper via 1
    // than the direct 3->2 edge ( 0+2+1 < 0+4 )
    NMTOOLS_TESTING_DECLARE_ARGS(case5)
    {
        constexpr inline auto list = nmtools_tuple{
            nmtools_tuple{1_ct},
            nmtools_tuple{2_ct},
            nmtools_tuple{},
            nmtools_tuple{2_ct}
        };
        constexpr inline auto weights = nmtools_tuple{
            nmtools_tuple{2_ct},
            nmtools_tuple{1_ct},
            nmtools_tuple{},
            nmtools_tuple{4_ct}
        };
        inline const auto weights_rt = nmtools_list<nmtools_list<int>>{
            {2}, {1}, {}, {4}};
        constexpr inline auto sources = nmtools_array{0, 3};
        inline auto sources_ct = nmtools_tuple{0_ct, 3_ct};

        NMTOOLS_CAST_NETWORK(list)
        NMTOOLS_CONSTEXPR_CAST_NETWORK(list)
    }
    NMTOOLS_TESTING_DECLARE_EXPECT(case5)
    {
        constexpr inline auto result = nmtools_tuple{
            nmtools_array<nm_size_t,4>{0, 2, 3, 0},
            nmtools_array<nm_size_t,4>{INF, 0, 1, INF}
        };
    }

    // relaxation ; settling 1 then relaxing through it must not improve
    // on the direct 0->2 edge , and 3 inherits 2 's distance
    NMTOOLS_TESTING_DECLARE_ARGS(case6)
    {
        constexpr inline auto list = nmtools_tuple{
            nmtools_tuple{1_ct, 2_ct},
            nmtools_tuple{2_ct},
            nmtools_tuple{3_ct},
            nmtools_tuple{}
        };
        constexpr inline auto weights = nmtools_tuple{
            nmtools_tuple{1_ct, 5_ct},
            nmtools_tuple{10_ct},
            nmtools_tuple{1_ct},
            nmtools_tuple{}
        };
        inline const auto weights_rt = nmtools_list<nmtools_list<int>>{
            {1, 5}, {10}, {1}, {}
        };
        constexpr inline auto node_idx = 0;
        inline auto node_idx_ct = 0_ct;

        NMTOOLS_CAST_NETWORK(list)
        NMTOOLS_CONSTEXPR_CAST_NETWORK(list)
    }
    NMTOOLS_TESTING_DECLARE_EXPECT(case6)
    {
        constexpr inline auto result = nmtools_tuple{
            nmtools_array<nm_size_t,4>{0, 1, 5, 6},
            nmtools_array<nm_size_t,4>{INF, 0, 0, 2}
        };
    }

    // duplicate sources deduplicate ; node 0 lies upstream of source 1
    NMTOOLS_TESTING_DECLARE_ARGS(case7)
    {
        constexpr inline auto list = nmtools_tuple{
            nmtools_tuple{1_ct},
            nmtools_tuple{2_ct},
            nmtools_tuple{}
        };
        constexpr inline auto weights = nmtools_tuple{
            nmtools_tuple{3_ct},
            nmtools_tuple{4_ct},
            nmtools_tuple{}
        };
        inline const auto weights_rt = nmtools_list<nmtools_list<int>>{
            {3}, {4}, {}
        };
        constexpr inline auto sources = nmtools_array{1, 1};
        inline auto sources_ct = nmtools_tuple{1_ct, 1_ct};

        NMTOOLS_CAST_NETWORK(list)
        NMTOOLS_CONSTEXPR_CAST_NETWORK(list)
    }
    NMTOOLS_TESTING_DECLARE_EXPECT(case7)
    {
        constexpr inline auto result = nmtools_tuple{
            nmtools_array<nm_size_t,3>{INF, 0, 4},
            nmtools_array<nm_size_t,3>{INF, INF, 1}
        };
    }

    // negative weight -> Nothing / fail type ( dijkstra precondition )
    NMTOOLS_TESTING_DECLARE_ARGS(case8)
    {
        constexpr inline auto list = nmtools_tuple{
            nmtools_tuple{1_ct},
            nmtools_tuple{}
        };
        constexpr inline auto weights = nmtools_tuple{
            nmtools_tuple{-2_ct},
            nmtools_tuple{}
        };
        inline const auto weights_rt = nmtools_list<nmtools_list<int>>{
            {-2}, {}
        };
        constexpr inline auto node_idx = 0;
        inline auto node_idx_ct = 0_ct;

        NMTOOLS_CAST_NETWORK(list)
        NMTOOLS_CONSTEXPR_CAST_NETWORK(list)
    }
    NMTOOLS_TESTING_DECLARE_EXPECT(case8)
    {
        constexpr inline auto result = meta::Nothing;
    }

    // source out of range -> Nothing / fail type
    NMTOOLS_TESTING_DECLARE_ARGS(case9)
    {
        constexpr inline auto list = nmtools_tuple{
            nmtools_tuple{1_ct},
            nmtools_tuple{}
        };
        constexpr inline auto weights = nmtools_tuple{
            nmtools_tuple{1_ct},
            nmtools_tuple{}
        };
        inline const auto weights_rt = nmtools_list<nmtools_list<int>>{
            {1}, {}
        };
        constexpr inline auto node_idx = 5;
        inline auto node_idx_ct = 5_ct;

        NMTOOLS_CAST_NETWORK(list)
        NMTOOLS_CONSTEXPR_CAST_NETWORK(list)
    }
    NMTOOLS_TESTING_DECLARE_EXPECT(case9)
    {
        constexpr inline auto result = meta::Nothing;
    }

    // empty graph -> Nothing
    NMTOOLS_TESTING_DECLARE_ARGS(case10)
    {
        constexpr inline auto list = nmtools_tuple{};
        inline const auto weights_rt = nmtools_list<nmtools_list<int>>{};
        constexpr inline auto node_idx = 0;
    }
    NMTOOLS_TESTING_DECLARE_EXPECT(case10)
    {
        constexpr inline auto result = meta::Nothing;
    }

} // NMTOOLS_TESTING_DECLARE_CASE

#endif // NMTOOLS_TESTING_DATA_NETWORK_MULTI_SOURCE_DIJKSTRA_HPP

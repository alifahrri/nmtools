#ifndef NMTOOLS_TESTING_DATA_NETWORK_BFS_LAYERS_HPP
#define NMTOOLS_TESTING_DATA_NETWORK_BFS_LAYERS_HPP

#include "nmtools/testing/testing.hpp"
#include "nmtools/testing/network_cast.hpp"

// Mirrors nx.bfs_layers : levels of nodes discovered at each BFS depth ,
// starting with [source]
NMTOOLS_TESTING_DECLARE_CASE(network, bfs_layers)
{
    using nmtools_array;
    using nmtools_tuple;
    using namespace literals;

    // path 0->1->2->3 ; one node per layer
    NMTOOLS_TESTING_DECLARE_ARGS(case1)
    {
        constexpr inline auto list = nmtools_tuple{
            nmtools_tuple{1_ct},
            nmtools_tuple{2_ct},
            nmtools_tuple{3_ct},
            nmtools_tuple{}
        };
        constexpr inline auto node_idx = 0;
        constexpr inline auto src_node_ids = nmtools_array{100,200,300,400};

        inline auto node_idx_ct = 0_ct;
        inline auto src_node_ids_ct = nmtools_tuple{100_ct,200_ct,300_ct,400_ct};

        NMTOOLS_CAST_NETWORK(list)
        NMTOOLS_CONSTEXPR_CAST_NETWORK(list)
    }
    NMTOOLS_TESTING_DECLARE_EXPECT(case1)
    {
        constexpr inline auto layers = nmtools_tuple{
            nmtools_tuple{0_ct},
            nmtools_tuple{1_ct},
            nmtools_tuple{2_ct},
            nmtools_tuple{3_ct}
        };
    }

    // diamond 0->1,0->2,1->3,2->3 ; two nodes share a layer
    NMTOOLS_TESTING_DECLARE_ARGS(case2)
    {
        constexpr inline auto list = nmtools_tuple{
            nmtools_tuple{1_ct, 2_ct},
            nmtools_tuple{3_ct},
            nmtools_tuple{3_ct},
            nmtools_tuple{}
        };
        constexpr inline auto node_idx = 0;
        constexpr inline auto src_node_ids = nmtools_array{100,200,300,400};

        inline auto node_idx_ct = 0_ct;
        inline auto src_node_ids_ct = nmtools_tuple{100_ct,200_ct,300_ct,400_ct};

        NMTOOLS_CAST_NETWORK(list)
        NMTOOLS_CONSTEXPR_CAST_NETWORK(list)
    }
    NMTOOLS_TESTING_DECLARE_EXPECT(case2)
    {
        constexpr inline auto layers = nmtools_tuple{
            nmtools_tuple{0_ct},
            nmtools_tuple{1_ct, 2_ct},
            nmtools_tuple{3_ct}
        };
    }

    // forward star ; every leaf on one layer
    NMTOOLS_TESTING_DECLARE_ARGS(case3)
    {
        constexpr inline auto list = nmtools_tuple{
            nmtools_tuple{1_ct, 2_ct, 3_ct},
            nmtools_tuple{},
            nmtools_tuple{},
            nmtools_tuple{}
        };
        constexpr inline auto node_idx = 0;
        constexpr inline auto src_node_ids = nmtools_array{100,200,300,400};

        inline auto node_idx_ct = 0_ct;
        inline auto src_node_ids_ct = nmtools_tuple{100_ct,200_ct,300_ct,400_ct};

        NMTOOLS_CAST_NETWORK(list)
        NMTOOLS_CONSTEXPR_CAST_NETWORK(list)
    }
    NMTOOLS_TESTING_DECLARE_EXPECT(case3)
    {
        constexpr inline auto layers = nmtools_tuple{
            nmtools_tuple{0_ct},
            nmtools_tuple{1_ct, 2_ct, 3_ct}
        };
    }

    // disconnected 0->1 , 2->3 ; only the source component is reached
    NMTOOLS_TESTING_DECLARE_ARGS(case4)
    {
        constexpr inline auto list = nmtools_tuple{
            nmtools_tuple{1_ct},
            nmtools_tuple{},
            nmtools_tuple{3_ct},
            nmtools_tuple{}
        };
        constexpr inline auto node_idx = 0;
        constexpr inline auto src_node_ids = nmtools_array{100,200,300,400};

        inline auto node_idx_ct = 0_ct;
        inline auto src_node_ids_ct = nmtools_tuple{100_ct,200_ct,300_ct,400_ct};

        NMTOOLS_CAST_NETWORK(list)
        NMTOOLS_CONSTEXPR_CAST_NETWORK(list)
    }
    NMTOOLS_TESTING_DECLARE_EXPECT(case4)
    {
        constexpr inline auto layers = nmtools_tuple{
            nmtools_tuple{0_ct},
            nmtools_tuple{1_ct}
        };
    }

    // cycle 0->1->2->0 ; the back edge must not reopen level 0
    NMTOOLS_TESTING_DECLARE_ARGS(case5)
    {
        constexpr inline auto list = nmtools_tuple{
            nmtools_tuple{1_ct},
            nmtools_tuple{2_ct},
            nmtools_tuple{0_ct}
        };
        constexpr inline auto node_idx = 0;
        constexpr inline auto src_node_ids = nmtools_array{100,200,300};

        inline auto node_idx_ct = 0_ct;
        inline auto src_node_ids_ct = nmtools_tuple{100_ct,200_ct,300_ct};

        NMTOOLS_CAST_NETWORK(list)
        NMTOOLS_CONSTEXPR_CAST_NETWORK(list)
    }
    NMTOOLS_TESTING_DECLARE_EXPECT(case5)
    {
        constexpr inline auto layers = nmtools_tuple{
            nmtools_tuple{0_ct},
            nmtools_tuple{1_ct},
            nmtools_tuple{2_ct}
        };
    }

    // multi-source from both ends of an undirected-style chain ;
    // sources share level 0 and meet in the middle
    NMTOOLS_TESTING_DECLARE_ARGS(case6)
    {
        constexpr inline auto list = nmtools_tuple{
            nmtools_tuple{1_ct},
            nmtools_tuple{0_ct, 2_ct},
            nmtools_tuple{1_ct, 3_ct},
            nmtools_tuple{2_ct}
        };
        constexpr inline auto sources = nmtools_array{0, 3};
        constexpr inline auto src_node_ids = nmtools_array{100,200,300,400};

        inline auto sources_ct = nmtools_tuple{0_ct, 3_ct};
        inline auto src_node_ids_ct = nmtools_tuple{100_ct,200_ct,300_ct,400_ct};

        NMTOOLS_CAST_NETWORK(list)
        NMTOOLS_CONSTEXPR_CAST_NETWORK(list)
    }
    NMTOOLS_TESTING_DECLARE_EXPECT(case6)
    {
        constexpr inline auto layers = nmtools_tuple{
            nmtools_tuple{0_ct, 3_ct},
            nmtools_tuple{1_ct, 2_ct}
        };
    }

    // duplicate sources ; level 0 must deduplicate to [1]
    NMTOOLS_TESTING_DECLARE_ARGS(case7)
    {
        constexpr inline auto list = nmtools_tuple{
            nmtools_tuple{1_ct},
            nmtools_tuple{2_ct},
            nmtools_tuple{}
        };
        constexpr inline auto sources = nmtools_array{1, 1};
        constexpr inline auto src_node_ids = nmtools_array{100,200,300};

        inline auto sources_ct = nmtools_tuple{1_ct, 1_ct};
        inline auto src_node_ids_ct = nmtools_tuple{100_ct,200_ct,300_ct};

        NMTOOLS_CAST_NETWORK(list)
        NMTOOLS_CONSTEXPR_CAST_NETWORK(list)
    }
    NMTOOLS_TESTING_DECLARE_EXPECT(case7)
    {
        // forward from 1 : 2 then 3? no -- 3 is unreachable (edges point
        // right only) ; layers stop at 2
        constexpr inline auto layers = nmtools_tuple{
            nmtools_tuple{1_ct},
            nmtools_tuple{2_ct}
        };
    }

    // single node ; one layer holding the source
    NMTOOLS_TESTING_DECLARE_ARGS(case8)
    {
        constexpr inline auto list = nmtools_tuple<nmtools_tuple<>>{nmtools_tuple<>{}}; // explicit type : CTAD would collapse a single tuple argument
        constexpr inline auto node_idx = 0;

        inline auto node_idx_ct = 0_ct;

        NMTOOLS_CAST_NETWORK(list)
        NMTOOLS_CONSTEXPR_CAST_NETWORK(list)
    }
    NMTOOLS_TESTING_DECLARE_EXPECT(case8)
    {
        // explicit type : CTAD would collapse the single tuple argument
        constexpr inline auto layers = nmtools_tuple<nmtools_tuple<decltype(0_ct)>>{
            nmtools_tuple{0_ct}
        };
    }

    // source out of range -> Nothing
    NMTOOLS_TESTING_DECLARE_ARGS(case9)
    {
        constexpr inline auto list = nmtools_tuple{
            nmtools_tuple{1_ct},
            nmtools_tuple{}
        };
        constexpr inline auto node_idx = 5;

        inline auto node_idx_ct = 5_ct;

        NMTOOLS_CAST_NETWORK(list)
        NMTOOLS_CONSTEXPR_CAST_NETWORK(list)
    }
    NMTOOLS_TESTING_DECLARE_EXPECT(case9)
    {
        constexpr inline auto layers = meta::Nothing;
    }

    // empty graph -> Nothing
    NMTOOLS_TESTING_DECLARE_ARGS(case10)
    {
        constexpr inline auto list = nmtools_tuple{};
        constexpr inline auto node_idx = 0;
    }
    NMTOOLS_TESTING_DECLARE_EXPECT(case10)
    {
        constexpr inline auto layers = meta::Nothing;
    }

} // NMTOOLS_TESTING_DECLARE_CASE

#endif // NMTOOLS_TESTING_DATA_NETWORK_BFS_LAYERS_HPP

#ifndef NMTOOLS_TESTING_DATA_NETWORK_REVERSE_HPP
#define NMTOOLS_TESTING_DATA_NETWORK_REVERSE_HPP

#include "nmtools/testing/testing.hpp"
#include "nmtools/testing/network_cast.hpp"

// Reverses every edge direction
NMTOOLS_TESTING_DECLARE_CASE(network, reverse)
{
    using nmtools_array;
    using nmtools_tuple;

    using namespace literals;

    // networkx doc example : G = nx.DiGraph([(0, 1)])
    NMTOOLS_TESTING_DECLARE_ARGS(case1)
    {
        constexpr inline auto list = nmtools_tuple{
            nmtools_tuple{1_ct},
            nmtools_tuple{}
        };

        NMTOOLS_CAST_NETWORK(list)
        NMTOOLS_CONSTEXPR_CAST_NETWORK(list)
    }
    NMTOOLS_TESTING_DECLARE_EXPECT(case1)
    {
        constexpr inline auto reversed = nmtools_tuple{
            nmtools_array<int,0>{},
            nmtools_array{0}
        };
    }

    // directed 3-cycle 0->1->2->0 ; reversal walks the cycle backwards
    NMTOOLS_TESTING_DECLARE_ARGS(case2)
    {
        constexpr inline auto list = nmtools_tuple{
            nmtools_tuple{1_ct},
            nmtools_tuple{2_ct},
            nmtools_tuple{0_ct}
        };

        NMTOOLS_CAST_NETWORK(list)
        NMTOOLS_CONSTEXPR_CAST_NETWORK(list)
    }
    NMTOOLS_TESTING_DECLARE_EXPECT(case2)
    {
        constexpr inline auto reversed = nmtools_tuple{
            nmtools_array{2},
            nmtools_array{0},
            nmtools_array{1}
        };
    }

    // diamond : 0->{1,2}, {1,2}->3 ; fan out becomes fan in and vice versa
    NMTOOLS_TESTING_DECLARE_ARGS(case3)
    {
        constexpr inline auto list = nmtools_tuple{
            nmtools_tuple{1_ct, 2_ct},
            nmtools_tuple{3_ct},
            nmtools_tuple{3_ct},
            nmtools_tuple{}
        };

        NMTOOLS_CAST_NETWORK(list)
        NMTOOLS_CONSTEXPR_CAST_NETWORK(list)
    }
    NMTOOLS_TESTING_DECLARE_EXPECT(case3)
    {
        constexpr inline auto reversed = nmtools_tuple{
            nmtools_array<int,0>{},
            nmtools_array{0},
            nmtools_array{0},
            nmtools_array{1, 2}
        };
    }

    // self loop stays on its own node ; plain edge reverses as usual
    NMTOOLS_TESTING_DECLARE_ARGS(case4)
    {
        constexpr inline auto list = nmtools_tuple{
            nmtools_tuple{0_ct, 1_ct},
            nmtools_tuple{}
        };

        NMTOOLS_CAST_NETWORK(list)
        NMTOOLS_CONSTEXPR_CAST_NETWORK(list)
    }
    NMTOOLS_TESTING_DECLARE_EXPECT(case4)
    {
        constexpr inline auto reversed = nmtools_tuple{
            nmtools_array{0},
            nmtools_array{0}
        };
    }

    // graph without edges is its own reverse
    NMTOOLS_TESTING_DECLARE_ARGS(case5)
    {
        constexpr inline auto list = nmtools_tuple{
            nmtools_tuple{},
            nmtools_tuple{},
            nmtools_tuple{}
        };

        NMTOOLS_CAST_NETWORK(list)
        NMTOOLS_CONSTEXPR_CAST_NETWORK(list)
    }
    NMTOOLS_TESTING_DECLARE_EXPECT(case5)
    {
        constexpr inline auto reversed = nmtools_tuple{
            nmtools_array<int,0>{},
            nmtools_array<int,0>{},
            nmtools_array<int,0>{}
        };
    }

    // parallel entries 0->1 twice stay two entries 1->0 (MultiDiGraph semantics)
    NMTOOLS_TESTING_DECLARE_ARGS(case6)
    {
        constexpr inline auto list = nmtools_tuple{
            nmtools_tuple{1_ct, 1_ct},
            nmtools_tuple{}
        };

        NMTOOLS_CAST_NETWORK(list)
        NMTOOLS_CONSTEXPR_CAST_NETWORK(list)
    }
    NMTOOLS_TESTING_DECLARE_EXPECT(case6)
    {
        constexpr inline auto reversed = nmtools_tuple{
            nmtools_array<int,0>{},
            nmtools_array{0, 0}
        };
    }

    // three consumers of node 2 ; sources listed in ascending order
    NMTOOLS_TESTING_DECLARE_ARGS(case7)
    {
        constexpr inline auto list = nmtools_tuple{
            nmtools_tuple{2_ct},
            nmtools_tuple{2_ct},
            nmtools_tuple{},
            nmtools_tuple{2_ct}
        };

        NMTOOLS_CAST_NETWORK(list)
        NMTOOLS_CONSTEXPR_CAST_NETWORK(list)
    }
    NMTOOLS_TESTING_DECLARE_EXPECT(case7)
    {
        constexpr inline auto reversed = nmtools_tuple{
            nmtools_array<int,0>{},
            nmtools_array<int,0>{},
            nmtools_array{0, 1, 3},
            nmtools_array<int,0>{}
        };
    }

    // two chains merging : 0->2->4 and 1->2 , 3->4
    NMTOOLS_TESTING_DECLARE_ARGS(case8)
    {
        constexpr inline auto list = nmtools_tuple{
            nmtools_tuple{2_ct},
            nmtools_tuple{2_ct},
            nmtools_tuple{4_ct},
            nmtools_tuple{4_ct},
            nmtools_tuple{}
        };

        NMTOOLS_CAST_NETWORK(list)
        NMTOOLS_CONSTEXPR_CAST_NETWORK(list)
    }
    NMTOOLS_TESTING_DECLARE_EXPECT(case8)
    {
        constexpr inline auto reversed = nmtools_tuple{
            nmtools_array<int,0>{},
            nmtools_array<int,0>{},
            nmtools_array{0, 1},
            nmtools_array<int,0>{},
            nmtools_array{2, 3}
        };
    }

    // edges pointing to lower indices : reverse does not care about order ;
    // this is also reverse(reverse(g)) == g for case1 shape
    NMTOOLS_TESTING_DECLARE_ARGS(case9)
    {
        constexpr inline auto list = nmtools_tuple{
            nmtools_tuple{},
            nmtools_tuple{0_ct},
            nmtools_tuple{1_ct}
        };

        NMTOOLS_CAST_NETWORK(list)
        NMTOOLS_CONSTEXPR_CAST_NETWORK(list)
    }
    NMTOOLS_TESTING_DECLARE_EXPECT(case9)
    {
        constexpr inline auto reversed = nmtools_tuple{
            nmtools_array{1},
            nmtools_array{2},
            nmtools_array<int,0>{}
        };
    }
}

#endif // NMTOOLS_TESTING_DATA_NETWORK_REVERSE_HPP

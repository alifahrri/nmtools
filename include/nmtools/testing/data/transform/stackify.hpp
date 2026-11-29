#ifndef NMTOOLS_TESTING_DATA_TRANSFORM_STACKIFY_HPP
#define NMTOOLS_TESTING_DATA_TRANSFORM_STACKIFY_HPP

#include "nmtools/testing/testing.hpp"
#include "nmtools/testing/network_cast.hpp"

NMTOOLS_TESTING_DECLARE_CASE(transform, stackify)
{
    using nmtools_array;
    using nmtools_tuple;

    using namespace literals;

    // single binary op ; nothing spills (easy_02)
    NMTOOLS_TESTING_DECLARE_ARGS(case1)
    {
        constexpr inline auto edges = nmtools_tuple{nmtools_tuple{}, nmtools_tuple{}, nmtools_tuple{0_ct, 1_ct}};
        NMTOOLS_CAST_NETWORK(edges)
        constexpr inline auto roots = nmtools_tuple{2_ct};
        inline const auto roots_rt = nmtools_array{ 2 };
    }
    NMTOOLS_TESTING_DECLARE_EXPECT(case1)
    {
        constexpr inline auto schedule = nmtools_array{ 0, 1, 2 };
        constexpr inline auto flags = nmtools_array{ 0, 0, 0 };
        constexpr inline auto ids = nmtools_array<int,0>{};
        constexpr inline auto starts = nmtools_array<int,0>{};
        constexpr inline auto ends = nmtools_array<int,0>{};
        constexpr inline auto colors = nmtools_array<int,0>{};
        constexpr inline auto opcodes = nmtools_array{ 0, 0, 0 };
        constexpr inline auto operands = nmtools_array{ 0, 1, 2 };
        constexpr inline auto ops = nmtools_array{ 0, 0, 2 };
        constexpr inline auto result = -1; // param value = 10 + node id
    }

    // diamond ; one slot for the shared t1 (medium_02)
    NMTOOLS_TESTING_DECLARE_ARGS(case2)
    {
        constexpr inline auto edges = nmtools_tuple{nmtools_tuple{}, nmtools_tuple{}, nmtools_tuple{}, nmtools_tuple{}, nmtools_tuple{0_ct, 1_ct}, nmtools_tuple{4_ct, 2_ct}, nmtools_tuple{4_ct, 3_ct}, nmtools_tuple{5_ct, 6_ct}};
        NMTOOLS_CAST_NETWORK(edges)
        constexpr inline auto roots = nmtools_tuple{7_ct};
        inline const auto roots_rt = nmtools_array{ 7 };
    }
    NMTOOLS_TESTING_DECLARE_EXPECT(case2)
    {
        constexpr inline auto schedule = nmtools_array{ 0, 1, 4, 2, 5, 3, 6, 7 };
        constexpr inline auto flags = nmtools_array{ 0, 0, 0, 0, 1, 0, 0, 0 };
        constexpr inline auto ids = nmtools_array{ 4 };
        constexpr inline auto starts = nmtools_array{ 2 };
        constexpr inline auto ends = nmtools_array{ 6 };
        constexpr inline auto colors = nmtools_array{ 0 };
        constexpr inline auto opcodes = nmtools_array{ 0, 0, 0, 7, 0, 6, 1, 0, 0, 6, 1, 0, 0 };
        constexpr inline auto operands = nmtools_array{ 0, 1, 4, 0, 2, 0, 0, 5, 3, 0, 0, 6, 7 };
        constexpr inline auto ops = nmtools_array{ 0, 0, 0, 0, 1, 3, 1, 2 };
        constexpr inline auto result = 218; // param value = 10 + node id
    }

    // self-pairing twice ; two spilled values overlap ? check DSATUR (medium_03)
    NMTOOLS_TESTING_DECLARE_ARGS(case3)
    {
        constexpr inline auto edges = nmtools_tuple{nmtools_tuple{}, nmtools_tuple{}, nmtools_tuple{}, nmtools_tuple{0_ct, 1_ct}, nmtools_tuple{3_ct, 3_ct}, nmtools_tuple{4_ct, 2_ct}, nmtools_tuple{5_ct, 5_ct}};
        NMTOOLS_CAST_NETWORK(edges)
        constexpr inline auto roots = nmtools_tuple{6_ct};
        inline const auto roots_rt = nmtools_array{ 6 };
    }
    NMTOOLS_TESTING_DECLARE_EXPECT(case3)
    {
        constexpr inline auto schedule = nmtools_array{ 0, 1, 3, 4, 2, 5, 6 };
        constexpr inline auto flags = nmtools_array{ 0, 0, 0, 1, 0, 1, 0 };
        constexpr inline auto ids = nmtools_array{ 3, 5 };
        constexpr inline auto starts = nmtools_array{ 2, 5 };
        constexpr inline auto ends = nmtools_array{ 3, 6 };
        constexpr inline auto colors = nmtools_array{ 0, 0 };
        constexpr inline auto opcodes = nmtools_array{ 0, 0, 0, 8, 6, 0, 0, 0, 8, 6, 0 };
        constexpr inline auto operands = nmtools_array{ 0, 1, 3, 0, 0, 4, 2, 5, 0, 0, 6 };
        constexpr inline auto ops = nmtools_array{ 0, 0, 0, 1, 3, 2, 1 };
        constexpr inline auto result = 858; // param value = 10 + node id
    }

    // clique ; six spills, the slot count is the interesting number (hard_01)
    NMTOOLS_TESTING_DECLARE_ARGS(case4)
    {
        constexpr inline auto edges = nmtools_tuple{nmtools_tuple{}, nmtools_tuple{}, nmtools_tuple{}, nmtools_tuple{0_ct, 1_ct}, nmtools_tuple{1_ct, 2_ct}, nmtools_tuple{0_ct, 2_ct}, nmtools_tuple{3_ct, 4_ct}, nmtools_tuple{4_ct, 5_ct}, nmtools_tuple{3_ct, 5_ct}, nmtools_tuple{6_ct, 7_ct}, nmtools_tuple{9_ct, 8_ct}};
        NMTOOLS_CAST_NETWORK(edges)
        constexpr inline auto roots = nmtools_tuple{10_ct};
        inline const auto roots_rt = nmtools_array{ 10 };
    }
    NMTOOLS_TESTING_DECLARE_EXPECT(case4)
    {
        constexpr inline auto schedule = nmtools_array{ 0, 1, 3, 2, 4, 6, 5, 7, 9, 8, 10 };
        constexpr inline auto flags = nmtools_array{ 1, 1, 1, 1, 1, 1, 0, 0, 0, 0, 0 };
        constexpr inline auto ids = nmtools_array{ 0, 1, 3, 2, 4, 5 };
        constexpr inline auto starts = nmtools_array{ 0, 1, 2, 3, 4, 6 };
        constexpr inline auto ends = nmtools_array{ 6, 4, 9, 6, 7, 9 };
        constexpr inline auto colors = nmtools_array{ 1, 3, 0, 2, 3, 1 };
        constexpr inline auto opcodes = nmtools_array{ 0, 7, 0, 7, 6, 6, 0, 7, 0, 7, 6, 6, 0, 7, 6, 6, 0, 6, 6, 0, 7, 6, 6, 0, 0, 6, 6, 0, 0 };
        constexpr inline auto operands = nmtools_array{ 0, 1, 1, 3, 1, 3, 3, 0, 2, 2, 3, 2, 4, 3, 0, 3, 6, 1, 2, 5, 1, 3, 1, 7, 9, 0, 1, 8, 10 };
        constexpr inline auto ops = nmtools_array{ 0, 0, 0, 1, 3, 2, 1, 1, 1, 3, 2 };
        constexpr inline auto result = 19871; // param value = 10 + node id
    }

    // multi-root ; the root t1 stays live to the end (hard_02)
    NMTOOLS_TESTING_DECLARE_ARGS(case5)
    {
        constexpr inline auto edges = nmtools_tuple{nmtools_tuple{}, nmtools_tuple{}, nmtools_tuple{0_ct, 1_ct}, nmtools_tuple{2_ct, 2_ct}, nmtools_tuple{3_ct, 2_ct}};
        NMTOOLS_CAST_NETWORK(edges)
        constexpr inline auto roots = nmtools_tuple{4_ct, 2_ct};
        inline const auto roots_rt = nmtools_array{ 4, 2 };
    }
    NMTOOLS_TESTING_DECLARE_EXPECT(case5)
    {
        constexpr inline auto schedule = nmtools_array{ 0, 1, 2, 3, 4 };
        constexpr inline auto flags = nmtools_array{ 0, 0, 1, 0, 0 };
        constexpr inline auto ids = nmtools_array{ 2 };
        constexpr inline auto starts = nmtools_array{ 2 };
        constexpr inline auto ends = nmtools_array{ 5 };
        constexpr inline auto colors = nmtools_array{ 0 };
        constexpr inline auto opcodes = nmtools_array{ 0, 0, 0, 8, 6, 0, 6, 0, 6 };
        constexpr inline auto operands = nmtools_array{ 0, 1, 2, 0, 0, 3, 0, 4, 0 };
        constexpr inline auto ops = nmtools_array{ 0, 0, 1, 3, 2 };
        constexpr inline auto result = 21; // param value = 10 + node id
    }

    // isolated leaf root ; schedule [0], no intervals
    NMTOOLS_TESTING_DECLARE_ARGS(case6)
    {
        constexpr inline auto edges = nmtools_tuple<nmtools_tuple<>>{nmtools_tuple<>{}}; // explicit type : CTAD would collapse a single tuple argument
        NMTOOLS_CAST_NETWORK(edges)
        constexpr inline auto roots = nmtools_tuple{0_ct};
        inline const auto roots_rt = nmtools_array{ 0 };
    }
    NMTOOLS_TESTING_DECLARE_EXPECT(case6)
    {
        constexpr inline auto schedule = nmtools_array{ 0 };
        constexpr inline auto flags = nmtools_array{ 0 };
        constexpr inline auto ids = nmtools_array<int,0>{};
        constexpr inline auto starts = nmtools_array<int,0>{};
        constexpr inline auto ends = nmtools_array<int,0>{};
        constexpr inline auto colors = nmtools_array<int,0>{};
        constexpr inline auto opcodes = nmtools_array{ 0 };
        constexpr inline auto operands = nmtools_array{ 0 };
        constexpr inline auto ops = nmtools_array{ 0 };
        constexpr inline auto result = 10; // param value = 10 + node id
    }

    // non-commutative root with heavy rhs ; SWAP on the bare stack
    NMTOOLS_TESTING_DECLARE_ARGS(case7)
    {
        constexpr inline auto edges = nmtools_tuple{nmtools_tuple{}, nmtools_tuple{}, nmtools_tuple{}, nmtools_tuple{0_ct, 1_ct}, nmtools_tuple{2_ct, 3_ct}};
        NMTOOLS_CAST_NETWORK(edges)
        constexpr inline auto roots = nmtools_tuple{4_ct};
        inline const auto roots_rt = nmtools_array{ 4 };
    }
    NMTOOLS_TESTING_DECLARE_EXPECT(case7)
    {
        constexpr inline auto schedule = nmtools_array{ 0, 1, 3, 2, 4 };
        constexpr inline auto flags = nmtools_array{ 0, 0, 0, 0, 0 };
        constexpr inline auto ids = nmtools_array<int,0>{};
        constexpr inline auto starts = nmtools_array<int,0>{};
        constexpr inline auto ends = nmtools_array<int,0>{};
        constexpr inline auto colors = nmtools_array<int,0>{};
        constexpr inline auto opcodes = nmtools_array{ 0, 0, 0, 0, 1, 0 };
        constexpr inline auto operands = nmtools_array{ 0, 1, 3, 2, 0, 4 };
        constexpr inline auto ops = nmtools_array{ 0, 0, 0, 1, 2 };
        constexpr inline auto result = -9; // param value = 10 + node id
    }

    // dead node 3 unreachable from root 2 ; schedule cannot invert to a
    // position permutation ; Nothing at runtime, STACKIFY_INVALID folded
    NMTOOLS_TESTING_DECLARE_ARGS(case8)
    {
        constexpr inline auto edges = nmtools_tuple{nmtools_tuple{}, nmtools_tuple{}, nmtools_tuple{0_ct, 1_ct}, nmtools_tuple{}};
        NMTOOLS_CAST_NETWORK(edges)
        constexpr inline auto roots = nmtools_tuple{2_ct};
        inline const auto roots_rt = nmtools_array{ 2 };
    }
    NMTOOLS_TESTING_DECLARE_EXPECT(case8)
    {
        constexpr inline auto stackify = meta::Nothing;
    }

    // cycle : weights rejects it before scheduling ever starts
    NMTOOLS_TESTING_DECLARE_ARGS(case9)
    {
        constexpr inline auto edges = nmtools_tuple{nmtools_tuple{1_ct}, nmtools_tuple{0_ct}};
        NMTOOLS_CAST_NETWORK(edges)
        constexpr inline auto roots = nmtools_tuple{0_ct};
        inline const auto roots_rt = nmtools_array{ 0 };
    }
    NMTOOLS_TESTING_DECLARE_EXPECT(case9)
    {
        constexpr inline auto stackify = meta::Nothing;
    }

    // root id out of range
    NMTOOLS_TESTING_DECLARE_ARGS(case10)
    {
        constexpr inline auto edges = nmtools_tuple<nmtools_tuple<>>{nmtools_tuple<>{}}; // explicit type : CTAD would collapse a single tuple argument
        NMTOOLS_CAST_NETWORK(edges)
        constexpr inline auto roots = nmtools_tuple{5_ct};
        inline const auto roots_rt = nmtools_array{ 5 };
    }
    NMTOOLS_TESTING_DECLARE_EXPECT(case10)
    {
        constexpr inline auto stackify = meta::Nothing;
    }

} // NMTOOLS_TESTING_DECLARE_CASE

#endif // NMTOOLS_TESTING_DATA_TRANSFORM_STACKIFY_HPP

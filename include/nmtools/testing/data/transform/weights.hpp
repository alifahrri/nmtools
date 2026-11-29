#ifndef NMTOOLS_TESTING_DATA_TRANSFORM_WEIGHTS_HPP
#define NMTOOLS_TESTING_DATA_TRANSFORM_WEIGHTS_HPP

#include "nmtools/testing/testing.hpp"
#include "nmtools/testing/network_cast.hpp"

NMTOOLS_TESTING_DECLARE_CASE(transform, weights)
{
    using nmtools_array;
    using nmtools_tuple;

    using namespace literals;

    // single binary op over two leaves ; w = max(1+0, 1+1) = 2 (easy_02: a - b)
    NMTOOLS_TESTING_DECLARE_ARGS(case1)
    {
        constexpr inline auto edges = nmtools_tuple{nmtools_tuple{}, nmtools_tuple{}, nmtools_tuple{0_ct, 1_ct}};
        NMTOOLS_CAST_NETWORK(edges)
    }
    NMTOOLS_TESTING_DECLARE_EXPECT(case1)
    {
        constexpr inline auto weights = nmtools_array{ 1, 1, 2 };
    }

    // diamond ; the shared t1 inherits up both branches (medium_02)
    NMTOOLS_TESTING_DECLARE_ARGS(case2)
    {
        constexpr inline auto edges = nmtools_tuple{nmtools_tuple{}, nmtools_tuple{}, nmtools_tuple{}, nmtools_tuple{}, nmtools_tuple{0_ct, 1_ct}, nmtools_tuple{4_ct, 2_ct}, nmtools_tuple{4_ct, 3_ct}, nmtools_tuple{5_ct, 6_ct}};
        NMTOOLS_CAST_NETWORK(edges)
    }
    NMTOOLS_TESTING_DECLARE_EXPECT(case2)
    {
        constexpr inline auto weights = nmtools_array{ 1, 1, 1, 1, 2, 2, 2, 3 };
    }

    // t1*t1 and t2+t2 ; self-pairing rows push w(op)+1 (medium_03)
    NMTOOLS_TESTING_DECLARE_ARGS(case3)
    {
        constexpr inline auto edges = nmtools_tuple{nmtools_tuple{}, nmtools_tuple{}, nmtools_tuple{}, nmtools_tuple{0_ct, 1_ct}, nmtools_tuple{3_ct, 3_ct}, nmtools_tuple{4_ct, 2_ct}, nmtools_tuple{5_ct, 5_ct}};
        NMTOOLS_CAST_NETWORK(edges)
    }
    NMTOOLS_TESTING_DECLARE_EXPECT(case3)
    {
        constexpr inline auto weights = nmtools_array{ 1, 1, 1, 2, 3, 3, 4 };
    }

    // clique ; six operators, weights climb with the reuse depth (hard_01)
    NMTOOLS_TESTING_DECLARE_ARGS(case4)
    {
        constexpr inline auto edges = nmtools_tuple{nmtools_tuple{}, nmtools_tuple{}, nmtools_tuple{}, nmtools_tuple{0_ct, 1_ct}, nmtools_tuple{1_ct, 2_ct}, nmtools_tuple{0_ct, 2_ct}, nmtools_tuple{3_ct, 4_ct}, nmtools_tuple{4_ct, 5_ct}, nmtools_tuple{3_ct, 5_ct}, nmtools_tuple{6_ct, 7_ct}, nmtools_tuple{9_ct, 8_ct}};
        NMTOOLS_CAST_NETWORK(edges)
    }
    NMTOOLS_TESTING_DECLARE_EXPECT(case4)
    {
        constexpr inline auto weights = nmtools_array{ 1, 1, 1, 2, 2, 2, 3, 3, 3, 4, 4 };
    }

    // multi-root DAG ; sq = t1*t1 raises over the plain branch (hard_02)
    NMTOOLS_TESTING_DECLARE_ARGS(case5)
    {
        constexpr inline auto edges = nmtools_tuple{nmtools_tuple{}, nmtools_tuple{}, nmtools_tuple{0_ct, 1_ct}, nmtools_tuple{2_ct, 2_ct}, nmtools_tuple{3_ct, 2_ct}};
        NMTOOLS_CAST_NETWORK(edges)
    }
    NMTOOLS_TESTING_DECLARE_EXPECT(case5)
    {
        constexpr inline auto weights = nmtools_array{ 1, 1, 2, 3, 3 };
    }

    // empty graph ; the result is the empty index array
    NMTOOLS_TESTING_DECLARE_ARGS(case6)
    {
        constexpr inline auto edges = nmtools_tuple{};
    }
    NMTOOLS_TESTING_DECLARE_EXPECT(case6)
    {
        constexpr inline auto weights = nmtools_array<int,0>{};
    }

    // single isolated node ; a leaf weighs 1
    NMTOOLS_TESTING_DECLARE_ARGS(case7)
    {
        constexpr inline auto edges = nmtools_tuple<nmtools_tuple<>>{};
        NMTOOLS_CAST_NETWORK(edges)
    }
    NMTOOLS_TESTING_DECLARE_EXPECT(case7)
    {
        constexpr inline auto weights = nmtools_array{ 1 };
    }

    // ternary op ; the general rule max_j(w(op_j) + j) = max(1, 2, 3) = 3
    NMTOOLS_TESTING_DECLARE_ARGS(case8)
    {
        constexpr inline auto edges = nmtools_tuple{nmtools_tuple{}, nmtools_tuple{}, nmtools_tuple{}, nmtools_tuple{0_ct, 1_ct, 2_ct}};
        NMTOOLS_CAST_NETWORK(edges)
    }
    NMTOOLS_TESTING_DECLARE_EXPECT(case8)
    {
        constexpr inline auto weights = nmtools_array{ 1, 1, 1, 3 };
    }

    // cycle ; no topological order exists
    NMTOOLS_TESTING_DECLARE_ARGS(case9)
    {
        constexpr inline auto edges = nmtools_tuple{nmtools_tuple{1_ct}, nmtools_tuple{0_ct}};
        NMTOOLS_CAST_NETWORK(edges)
    }
    NMTOOLS_TESTING_DECLARE_EXPECT(case9)
    {
        constexpr inline auto weights = meta::Nothing;
    }

    // operand id out of range
    NMTOOLS_TESTING_DECLARE_ARGS(case10)
    {
        constexpr inline auto edges = nmtools_tuple{nmtools_tuple{}, nmtools_tuple{5_ct}};
        NMTOOLS_CAST_NETWORK(edges)
    }
    NMTOOLS_TESTING_DECLARE_EXPECT(case10)
    {
        constexpr inline auto weights = meta::Nothing;
    }

} // NMTOOLS_TESTING_DECLARE_CASE

#endif // NMTOOLS_TESTING_DATA_TRANSFORM_WEIGHTS_HPP

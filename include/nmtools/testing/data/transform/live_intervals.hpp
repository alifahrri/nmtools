#ifndef NMTOOLS_TESTING_DATA_TRANSFORM_LIVE_INTERVALS_HPP
#define NMTOOLS_TESTING_DATA_TRANSFORM_LIVE_INTERVALS_HPP

#include "nmtools/testing/testing.hpp"
#include "nmtools/testing/network_cast.hpp"
#include "nmtools/testing/array_cast.hpp"

NMTOOLS_TESTING_DECLARE_CASE(transform, live_intervals)
{
    using nmtools_array;
    using nmtools_tuple;

    using namespace literals;

    // no spills ; empty ids/starts/ends (easy_02: a - b)
    NMTOOLS_TESTING_DECLARE_ARGS(case1)
    {
        constexpr inline auto edges = nmtools_tuple{nmtools_tuple{2_ct}, nmtools_tuple{2_ct}, nmtools_tuple{}};
        NMTOOLS_CAST_NETWORK(edges)
        inline int32_t position[3] = { 0, 1, 2 };
        inline int32_t spilled[3]  = { 0, 0, 0 };
        NMTOOLS_CAST_INDEX_ARRAYS(position)
        NMTOOLS_CAST_INDEX_ARRAYS(spilled)
        constexpr inline auto position_ct = nmtools_tuple{0_ct, 1_ct, 2_ct};
        constexpr inline auto spilled_ct  = nmtools_tuple{0_ct, 0_ct, 0_ct};
        constexpr inline auto roots       = nmtools_tuple{2_ct};
    }
    NMTOOLS_TESTING_DECLARE_EXPECT(case1)
    {
        constexpr inline auto ids    = nmtools_array<int,0>{};
        constexpr inline auto starts = nmtools_array<int,0>{};
        constexpr inline auto ends   = nmtools_array<int,0>{};
    }

    // diamond ; t1 shared by left and right, live from 2 to 6 (medium_02)
    NMTOOLS_TESTING_DECLARE_ARGS(case2)
    {
        constexpr inline auto edges = nmtools_tuple{nmtools_tuple{4_ct}, nmtools_tuple{4_ct}, nmtools_tuple{5_ct}, nmtools_tuple{6_ct}, nmtools_tuple{5_ct, 6_ct}, nmtools_tuple{7_ct}, nmtools_tuple{7_ct}, nmtools_tuple{}};
        NMTOOLS_CAST_NETWORK(edges)
        inline int32_t position[8] = { 0, 1, 3, 5, 2, 4, 6, 7 };
        inline int32_t spilled[8]  = { 0, 0, 0, 0, 1, 0, 0, 0 };
        NMTOOLS_CAST_INDEX_ARRAYS(position)
        NMTOOLS_CAST_INDEX_ARRAYS(spilled)
        constexpr inline auto position_ct = nmtools_tuple{0_ct, 1_ct, 3_ct, 5_ct, 2_ct, 4_ct, 6_ct, 7_ct};
        constexpr inline auto spilled_ct  = nmtools_tuple{0_ct, 0_ct, 0_ct, 0_ct, 1_ct, 0_ct, 0_ct, 0_ct};
        constexpr inline auto roots       = nmtools_tuple{7_ct};
    }
    NMTOOLS_TESTING_DECLARE_EXPECT(case2)
    {
        constexpr inline auto ids    = nmtools_array{ 4 };
        constexpr inline auto starts = nmtools_array{ 2 };
        constexpr inline auto ends   = nmtools_array{ 6 };
    }

    // slot recycling pair ; disjoint live ranges t1 [2,3) and t2 [5,6) (medium_03)
    NMTOOLS_TESTING_DECLARE_ARGS(case3)
    {
        constexpr inline auto edges = nmtools_tuple{nmtools_tuple{3_ct}, nmtools_tuple{3_ct}, nmtools_tuple{5_ct}, nmtools_tuple{4_ct, 4_ct}, nmtools_tuple{5_ct}, nmtools_tuple{6_ct, 6_ct}, nmtools_tuple{}};
        NMTOOLS_CAST_NETWORK(edges)
        inline int32_t position[7] = { 0, 1, 4, 2, 3, 5, 6 };
        inline int32_t spilled[7]  = { 0, 0, 0, 1, 0, 1, 0 };
        NMTOOLS_CAST_INDEX_ARRAYS(position)
        NMTOOLS_CAST_INDEX_ARRAYS(spilled)
        constexpr inline auto position_ct = nmtools_tuple{0_ct, 1_ct, 4_ct, 2_ct, 3_ct, 5_ct, 6_ct};
        constexpr inline auto spilled_ct  = nmtools_tuple{0_ct, 0_ct, 0_ct, 1_ct, 0_ct, 1_ct, 0_ct};
        constexpr inline auto roots       = nmtools_tuple{6_ct};
    }
    NMTOOLS_TESTING_DECLARE_EXPECT(case3)
    {
        constexpr inline auto ids    = nmtools_array{ 3, 5 };
        constexpr inline auto starts = nmtools_array{ 2, 5 };
        constexpr inline auto ends   = nmtools_array{ 3, 6 };
    }

    // clique interference ; six spilled values including shared params (hard_01)
    NMTOOLS_TESTING_DECLARE_ARGS(case4)
    {
        constexpr inline auto edges = nmtools_tuple{nmtools_tuple{3_ct, 5_ct}, nmtools_tuple{3_ct, 4_ct}, nmtools_tuple{4_ct, 5_ct}, nmtools_tuple{6_ct, 8_ct}, nmtools_tuple{6_ct, 7_ct}, nmtools_tuple{7_ct, 8_ct}, nmtools_tuple{9_ct}, nmtools_tuple{9_ct}, nmtools_tuple{10_ct}, nmtools_tuple{10_ct}, nmtools_tuple{}};
        NMTOOLS_CAST_NETWORK(edges)
        inline int32_t position[11] = { 0, 1, 3, 2, 4, 6, 5, 7, 9, 8, 10 };
        inline int32_t spilled[11]  = { 1, 1, 1, 1, 1, 1, 0, 0, 0, 0, 0 };
        NMTOOLS_CAST_INDEX_ARRAYS(position)
        NMTOOLS_CAST_INDEX_ARRAYS(spilled)
        constexpr inline auto position_ct = nmtools_tuple{0_ct, 1_ct, 3_ct, 2_ct, 4_ct, 6_ct, 5_ct, 7_ct, 9_ct, 8_ct, 10_ct};
        constexpr inline auto spilled_ct  = nmtools_tuple{1_ct, 1_ct, 1_ct, 1_ct, 1_ct, 1_ct, 0_ct, 0_ct, 0_ct, 0_ct, 0_ct};
        constexpr inline auto roots       = nmtools_tuple{10_ct};
    }
    NMTOOLS_TESTING_DECLARE_EXPECT(case4)
    {
        constexpr inline auto ids    = nmtools_array{ 0, 1, 3, 2, 4, 5 };
        constexpr inline auto starts = nmtools_array{ 0, 1, 2, 3, 4, 6 };
        constexpr inline auto ends   = nmtools_array{ 6, 4, 9, 6, 7, 9 };
    }

    // multi-root with spilled root ; the root ends at len(position)=5 (hard_02)
    NMTOOLS_TESTING_DECLARE_ARGS(case5)
    {
        constexpr inline auto edges = nmtools_tuple{nmtools_tuple{2_ct}, nmtools_tuple{2_ct}, nmtools_tuple{3_ct, 3_ct, 4_ct}, nmtools_tuple{4_ct}, nmtools_tuple{}};
        NMTOOLS_CAST_NETWORK(edges)
        inline int32_t position[5] = { 0, 1, 2, 3, 4 };
        inline int32_t spilled[5]  = { 0, 0, 1, 0, 0 };
        NMTOOLS_CAST_INDEX_ARRAYS(position)
        NMTOOLS_CAST_INDEX_ARRAYS(spilled)
        constexpr inline auto position_ct = nmtools_tuple{0_ct, 1_ct, 2_ct, 3_ct, 4_ct};
        constexpr inline auto spilled_ct  = nmtools_tuple{0_ct, 0_ct, 1_ct, 0_ct, 0_ct};
        constexpr inline auto roots       = nmtools_tuple{4_ct, 2_ct};
    }
    NMTOOLS_TESTING_DECLARE_EXPECT(case5)
    {
        constexpr inline auto ids    = nmtools_array{ 2 };
        constexpr inline auto starts = nmtools_array{ 2 };
        constexpr inline auto ends   = nmtools_array{ 5 };
    }

    // no nodes ; empty triple (a program with nothing computed)
    NMTOOLS_TESTING_DECLARE_ARGS(case6)
    {
        constexpr inline auto edges = nmtools_tuple{};
        inline nmtools_array<int32_t,0> position {};
        inline nmtools_array<int32_t,0> spilled  {};
        constexpr inline auto roots = nmtools_tuple{};
    }
    NMTOOLS_TESTING_DECLARE_EXPECT(case6)
    {
        constexpr inline auto ids    = nmtools_array<int,0>{};
        constexpr inline auto starts = nmtools_array<int,0>{};
        constexpr inline auto ends   = nmtools_array<int,0>{};
    }

    // spilled without consumers and not a root ; zero length [0,0), isolated
    // (the python reference raises here ; the C++ contract defines it away)
    NMTOOLS_TESTING_DECLARE_ARGS(case7)
    {
        constexpr inline auto edges = nmtools_tuple{nmtools_tuple{}, nmtools_tuple{}};
        NMTOOLS_CAST_NETWORK(edges)
        inline int32_t position[2] = { 0, 1 };
        inline int32_t spilled[2]  = { 1, 0 };
        NMTOOLS_CAST_INDEX_ARRAYS(position)
        NMTOOLS_CAST_INDEX_ARRAYS(spilled)
        constexpr inline auto position_ct = nmtools_tuple{0_ct, 1_ct};
        constexpr inline auto spilled_ct  = nmtools_tuple{1_ct, 0_ct};
        constexpr inline auto roots       = nmtools_tuple{};
    }
    NMTOOLS_TESTING_DECLARE_EXPECT(case7)
    {
        constexpr inline auto ids    = nmtools_array{ 0 };
        constexpr inline auto starts = nmtools_array{ 0 };
        constexpr inline auto ends   = nmtools_array{ 0 };
    }

    // position is not a permutation ; two nodes share position 1
    NMTOOLS_TESTING_DECLARE_ARGS(case8)
    {
        constexpr inline auto edges = nmtools_tuple{nmtools_tuple{}, nmtools_tuple{}, nmtools_tuple{}};
        NMTOOLS_CAST_NETWORK(edges)
        inline int32_t position[3] = { 0, 1, 1 };
        inline int32_t spilled[3]  = { 1, 1, 0 };
        NMTOOLS_CAST_INDEX_ARRAYS(position)
        NMTOOLS_CAST_INDEX_ARRAYS(spilled)
        constexpr inline auto roots = nmtools_tuple{2_ct};
    }
    NMTOOLS_TESTING_DECLARE_EXPECT(case8)
    {
        constexpr inline auto adj = meta::Nothing;
    }

    // len(position) != number of nodes ; fixed sizes reject at compile time,
    // the dynamic casts (position_v/_h) exercise the runtime guard
    NMTOOLS_TESTING_DECLARE_ARGS(case9)
    {
        constexpr inline auto edges = nmtools_tuple{nmtools_tuple{}, nmtools_tuple{}, nmtools_tuple{}};
        NMTOOLS_CAST_NETWORK(edges)
        inline int32_t position[2] = { 0, 1 };
        inline int32_t spilled[3]  = { 1, 0, 0 };
        NMTOOLS_CAST_INDEX_ARRAYS(position)
        NMTOOLS_CAST_INDEX_ARRAYS(spilled)
        constexpr inline auto roots = nmtools_tuple{0_ct};
    }
    NMTOOLS_TESTING_DECLARE_EXPECT(case9)
    {
        constexpr inline auto adj = meta::Nothing;
    }

    // root id out of range
    NMTOOLS_TESTING_DECLARE_ARGS(case10)
    {
        constexpr inline auto edges = nmtools_tuple{nmtools_tuple{1_ct}, nmtools_tuple{}};
        NMTOOLS_CAST_NETWORK(edges)
        inline int32_t position[2] = { 0, 1 };
        inline int32_t spilled[2]  = { 1, 0 };
        NMTOOLS_CAST_INDEX_ARRAYS(position)
        NMTOOLS_CAST_INDEX_ARRAYS(spilled)
        constexpr inline auto roots = nmtools_tuple{5_ct};
    }
    NMTOOLS_TESTING_DECLARE_EXPECT(case10)
    {
        constexpr inline auto adj = meta::Nothing;
    }

} // NMTOOLS_TESTING_DECLARE_CASE

#endif // NMTOOLS_TESTING_DATA_TRANSFORM_LIVE_INTERVALS_HPP

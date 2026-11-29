#ifndef NMTOOLS_TESTING_DATA_TRANSFORM_SPILLED_HPP
#define NMTOOLS_TESTING_DATA_TRANSFORM_SPILLED_HPP

#include "nmtools/testing/testing.hpp"
#include "nmtools/testing/network_cast.hpp"

NMTOOLS_TESTING_DECLARE_CASE(transform, spilled)
{
    using nmtools_array;
    using nmtools_tuple;

    using namespace literals;

    // single binary op ; every value used once, nothing spills (easy_02)
    NMTOOLS_TESTING_DECLARE_ARGS(case1)
    {
        constexpr inline auto edges = nmtools_tuple{nmtools_tuple{2_ct}, nmtools_tuple{2_ct}, nmtools_tuple{}};
        NMTOOLS_CAST_NETWORK(edges)
        constexpr inline auto roots = nmtools_tuple{2_ct};
        inline const auto roots_rt = nmtools_array{ 2 };
    }
    NMTOOLS_TESTING_DECLARE_EXPECT(case1)
    {
        constexpr inline auto spilled = nmtools_array{ 0, 0, 0 };
    }

    // diamond ; only t1 feeds two consumers (medium_02)
    NMTOOLS_TESTING_DECLARE_ARGS(case2)
    {
        constexpr inline auto edges = nmtools_tuple{nmtools_tuple{4_ct}, nmtools_tuple{4_ct}, nmtools_tuple{5_ct}, nmtools_tuple{6_ct}, nmtools_tuple{5_ct, 6_ct}, nmtools_tuple{7_ct}, nmtools_tuple{7_ct}, nmtools_tuple{}};
        NMTOOLS_CAST_NETWORK(edges)
        constexpr inline auto roots = nmtools_tuple{7_ct};
        inline const auto roots_rt = nmtools_array{ 7 };
    }
    NMTOOLS_TESTING_DECLARE_EXPECT(case2)
    {
        constexpr inline auto spilled = nmtools_array{ 0, 0, 0, 0, 1, 0, 0, 0 };
    }

    // self-pairing twice : t1*t1 and t2+t2 both spill their base (medium_03)
    NMTOOLS_TESTING_DECLARE_ARGS(case3)
    {
        constexpr inline auto edges = nmtools_tuple{nmtools_tuple{3_ct}, nmtools_tuple{3_ct}, nmtools_tuple{5_ct}, nmtools_tuple{4_ct, 4_ct}, nmtools_tuple{5_ct}, nmtools_tuple{6_ct, 6_ct}, nmtools_tuple{}};
        NMTOOLS_CAST_NETWORK(edges)
        constexpr inline auto roots = nmtools_tuple{6_ct};
        inline const auto roots_rt = nmtools_array{ 6 };
    }
    NMTOOLS_TESTING_DECLARE_EXPECT(case3)
    {
        constexpr inline auto spilled = nmtools_array{ 0, 0, 0, 1, 0, 1, 0 };
    }

    // clique ; six of eleven values need slots (hard_01)
    NMTOOLS_TESTING_DECLARE_ARGS(case4)
    {
        constexpr inline auto edges = nmtools_tuple{nmtools_tuple{3_ct, 5_ct}, nmtools_tuple{3_ct, 4_ct}, nmtools_tuple{4_ct, 5_ct}, nmtools_tuple{6_ct, 8_ct}, nmtools_tuple{6_ct, 7_ct}, nmtools_tuple{7_ct, 8_ct}, nmtools_tuple{9_ct}, nmtools_tuple{9_ct}, nmtools_tuple{10_ct}, nmtools_tuple{10_ct}, nmtools_tuple{}};
        NMTOOLS_CAST_NETWORK(edges)
        constexpr inline auto roots = nmtools_tuple{10_ct};
        inline const auto roots_rt = nmtools_array{ 10 };
    }
    NMTOOLS_TESTING_DECLARE_EXPECT(case4)
    {
        constexpr inline auto spilled = nmtools_array{ 1, 1, 1, 1, 1, 1, 0, 0, 0, 0, 0 };
    }

    // t1 is a root AND heavily consumed ; sq single-consumer does not spill (hard_02)
    NMTOOLS_TESTING_DECLARE_ARGS(case5)
    {
        constexpr inline auto edges = nmtools_tuple{nmtools_tuple{2_ct}, nmtools_tuple{2_ct}, nmtools_tuple{3_ct, 3_ct, 4_ct}, nmtools_tuple{4_ct}, nmtools_tuple{}};
        NMTOOLS_CAST_NETWORK(edges)
        constexpr inline auto roots = nmtools_tuple{4_ct, 2_ct};
        inline const auto roots_rt = nmtools_array{ 4, 2 };
    }
    NMTOOLS_TESTING_DECLARE_EXPECT(case5)
    {
        constexpr inline auto spilled = nmtools_array{ 0, 0, 1, 0, 0 };
    }

    // case6 : empty graph ; empty flag array
    NMTOOLS_TESTING_DECLARE_ARGS(case6)
    {
        constexpr inline auto edges = nmtools_tuple{};
        constexpr inline auto roots = nmtools_tuple{};
    }
    NMTOOLS_TESTING_DECLARE_EXPECT(case6)
    {
        constexpr inline auto spilled = nmtools_array<int,0>{};
    }

    // isolated leaf that is also the only root : one need, no slot
    NMTOOLS_TESTING_DECLARE_ARGS(case7)
    {
        constexpr inline auto edges = nmtools_tuple<nmtools_tuple<>>{nmtools_tuple<>{}}; // explicit type : CTAD would collapse a single tuple argument
        NMTOOLS_CAST_NETWORK(edges)
        constexpr inline auto roots = nmtools_tuple{0_ct};
        inline const auto roots_rt = nmtools_array{ 0 };
    }
    NMTOOLS_TESTING_DECLARE_EXPECT(case7)
    {
        constexpr inline auto spilled = nmtools_array{ 0 };
    }

    // a*a : two arg slots of ONE consumer still spill a
    NMTOOLS_TESTING_DECLARE_ARGS(case8)
    {
        constexpr inline auto edges = nmtools_tuple{nmtools_tuple{2_ct, 2_ct}, nmtools_tuple{}, nmtools_tuple{}};
        NMTOOLS_CAST_NETWORK(edges)
        constexpr inline auto roots = nmtools_tuple{2_ct};
        inline const auto roots_rt = nmtools_array{ 2 };
    }
    NMTOOLS_TESTING_DECLARE_EXPECT(case8)
    {
        constexpr inline auto spilled = nmtools_array{ 1, 0, 0 };
    }

    // root listed twice : roots.count multiplicity alone spills
    NMTOOLS_TESTING_DECLARE_ARGS(case9)
    {
        constexpr inline auto edges = nmtools_tuple<nmtools_tuple<>>{nmtools_tuple<>{}}; // explicit type : CTAD would collapse a single tuple argument
        NMTOOLS_CAST_NETWORK(edges)
        constexpr inline auto roots = nmtools_tuple{0_ct, 0_ct};
        inline const auto roots_rt = nmtools_array{ 0, 0 };
    }
    NMTOOLS_TESTING_DECLARE_EXPECT(case9)
    {
        constexpr inline auto spilled = nmtools_array{ 1 };
    }

    // root id out of range ; Nothing at runtime, SPILLED_INVALID folded
    NMTOOLS_TESTING_DECLARE_ARGS(case10)
    {
        constexpr inline auto edges = nmtools_tuple<nmtools_tuple<>>{nmtools_tuple<>{}}; // explicit type : CTAD would collapse a single tuple argument
        NMTOOLS_CAST_NETWORK(edges)
        constexpr inline auto roots = nmtools_tuple{5_ct};
        inline const auto roots_rt = nmtools_array{ 5 };
    }
    NMTOOLS_TESTING_DECLARE_EXPECT(case10)
    {
        constexpr inline auto spilled = meta::Nothing;
    }

    // a*a with no roots at all ; needs come purely from consumer
    // multiplicity : deg(a) = 2 + 0 spills. The expectation follows the
    // documented whole-graph rule directly -- the reference pipeline cannot
    // express an empty-roots call because its _spilled iterates the
    // schedule (empty when nothing is rooted). Regression pin for the flag
    // assignment ever living inside the roots-counting loop.
    NMTOOLS_TESTING_DECLARE_ARGS(case11)
    {
        constexpr inline auto edges = nmtools_tuple{nmtools_tuple{2_ct, 2_ct}, nmtools_tuple{}, nmtools_tuple{}};
        NMTOOLS_CAST_NETWORK(edges)
        constexpr inline auto roots = nmtools_tuple{};
        inline const auto roots_rt = nmtools_array<int,0>{};
    }
    NMTOOLS_TESTING_DECLARE_EXPECT(case11)
    {
        constexpr inline auto spilled = nmtools_array{ 1, 0, 0 };
    }

} // NMTOOLS_TESTING_DECLARE_CASE

#endif // NMTOOLS_TESTING_DATA_TRANSFORM_SPILLED_HPP

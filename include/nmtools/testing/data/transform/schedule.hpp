#ifndef NMTOOLS_TESTING_DATA_TRANSFORM_SCHEDULE_HPP
#define NMTOOLS_TESTING_DATA_TRANSFORM_SCHEDULE_HPP

#include "nmtools/testing/testing.hpp"
#include "nmtools/testing/network_cast.hpp"

NMTOOLS_TESTING_DECLARE_CASE(transform, schedule)
{
    using nmtools_array;
    using nmtools_tuple;

    using namespace literals;

    // single binary op ; trivial postorder leaf leaf root (easy_02)
    NMTOOLS_TESTING_DECLARE_ARGS(case1)
    {
        constexpr inline auto edges = nmtools_tuple{nmtools_tuple{}, nmtools_tuple{}, nmtools_tuple{0_ct, 1_ct}};
        NMTOOLS_CAST_NETWORK(edges)
        constexpr inline auto weights = nmtools_tuple{1_ct, 1_ct, 2_ct};
        inline const auto weights_rt = nmtools_array{ 1, 1, 2 };
        constexpr inline auto roots = nmtools_tuple{2_ct};
        inline const auto roots_rt = nmtools_array{ 2 };
    }
    NMTOOLS_TESTING_DECLARE_EXPECT(case1)
    {
        constexpr inline auto schedule = nmtools_array{ 0, 1, 2 };
    }

    // diamond ; shared t1 emitted once, second visit skipped (medium_02)
    NMTOOLS_TESTING_DECLARE_ARGS(case2)
    {
        constexpr inline auto edges = nmtools_tuple{nmtools_tuple{}, nmtools_tuple{}, nmtools_tuple{}, nmtools_tuple{}, nmtools_tuple{0_ct, 1_ct}, nmtools_tuple{4_ct, 2_ct}, nmtools_tuple{4_ct, 3_ct}, nmtools_tuple{5_ct, 6_ct}};
        NMTOOLS_CAST_NETWORK(edges)
        constexpr inline auto weights = nmtools_tuple{1_ct, 1_ct, 1_ct, 1_ct, 2_ct, 2_ct, 2_ct, 3_ct};
        inline const auto weights_rt = nmtools_array{ 1, 1, 1, 1, 2, 2, 2, 3 };
        constexpr inline auto roots = nmtools_tuple{7_ct};
        inline const auto roots_rt = nmtools_array{ 7 };
    }
    NMTOOLS_TESTING_DECLARE_EXPECT(case2)
    {
        constexpr inline auto schedule = nmtools_array{ 0, 1, 4, 2, 5, 3, 6, 7 };
    }

    // self-pairing rows ; [t,t] operands both resolve to one node (medium_03)
    NMTOOLS_TESTING_DECLARE_ARGS(case3)
    {
        constexpr inline auto edges = nmtools_tuple{nmtools_tuple{}, nmtools_tuple{}, nmtools_tuple{}, nmtools_tuple{0_ct, 1_ct}, nmtools_tuple{3_ct, 3_ct}, nmtools_tuple{4_ct, 2_ct}, nmtools_tuple{5_ct, 5_ct}};
        NMTOOLS_CAST_NETWORK(edges)
        constexpr inline auto weights = nmtools_tuple{1_ct, 1_ct, 1_ct, 2_ct, 3_ct, 3_ct, 4_ct};
        inline const auto weights_rt = nmtools_array{ 1, 1, 1, 2, 3, 3, 4 };
        constexpr inline auto roots = nmtools_tuple{6_ct};
        inline const auto roots_rt = nmtools_array{ 6 };
    }
    NMTOOLS_TESTING_DECLARE_EXPECT(case3)
    {
        constexpr inline auto schedule = nmtools_array{ 0, 1, 3, 4, 2, 5, 6 };
    }

    // clique ; the strict determinism test, heaviest-first at every fork (hard_01)
    NMTOOLS_TESTING_DECLARE_ARGS(case4)
    {
        constexpr inline auto edges = nmtools_tuple{nmtools_tuple{}, nmtools_tuple{}, nmtools_tuple{}, nmtools_tuple{0_ct, 1_ct}, nmtools_tuple{1_ct, 2_ct}, nmtools_tuple{0_ct, 2_ct}, nmtools_tuple{3_ct, 4_ct}, nmtools_tuple{4_ct, 5_ct}, nmtools_tuple{3_ct, 5_ct}, nmtools_tuple{6_ct, 7_ct}, nmtools_tuple{9_ct, 8_ct}};
        NMTOOLS_CAST_NETWORK(edges)
        constexpr inline auto weights = nmtools_tuple{1_ct, 1_ct, 1_ct, 2_ct, 2_ct, 2_ct, 3_ct, 3_ct, 3_ct, 4_ct, 4_ct};
        inline const auto weights_rt = nmtools_array{ 1, 1, 1, 2, 2, 2, 3, 3, 3, 4, 4 };
        constexpr inline auto roots = nmtools_tuple{10_ct};
        inline const auto roots_rt = nmtools_array{ 10 };
    }
    NMTOOLS_TESTING_DECLARE_EXPECT(case4)
    {
        constexpr inline auto schedule = nmtools_array{ 0, 1, 3, 2, 4, 6, 5, 7, 9, 8, 10 };
    }

    // multi-root ; second root t1 already seen, schedule unchanged (hard_02)
    NMTOOLS_TESTING_DECLARE_ARGS(case5)
    {
        constexpr inline auto edges = nmtools_tuple{nmtools_tuple{}, nmtools_tuple{}, nmtools_tuple{0_ct, 1_ct}, nmtools_tuple{2_ct, 2_ct}, nmtools_tuple{3_ct, 2_ct}};
        NMTOOLS_CAST_NETWORK(edges)
        constexpr inline auto weights = nmtools_tuple{1_ct, 1_ct, 2_ct, 3_ct, 3_ct};
        inline const auto weights_rt = nmtools_array{ 1, 1, 2, 3, 3 };
        constexpr inline auto roots = nmtools_tuple{4_ct, 2_ct};
        inline const auto roots_rt = nmtools_array{ 4, 2 };
    }
    NMTOOLS_TESTING_DECLARE_EXPECT(case5)
    {
        constexpr inline auto schedule = nmtools_array{ 0, 1, 2, 3, 4 };
    }

    // case6 : empty graph and empty roots ; nothing to schedule
    NMTOOLS_TESTING_DECLARE_ARGS(case6)
    {
        constexpr inline auto edges = nmtools_tuple{};
        constexpr inline auto weights = nmtools_tuple{};
        constexpr inline auto roots = nmtools_tuple{};
    }
    NMTOOLS_TESTING_DECLARE_EXPECT(case6)
    {
        constexpr inline auto schedule = nmtools_array<int,0>{};
    }

    // isolated leaf is its own root ; schedule = [0]
    NMTOOLS_TESTING_DECLARE_ARGS(case7)
    {
        constexpr inline auto edges = nmtools_tuple<nmtools_tuple<>>{nmtools_tuple<>{}}; // explicit type : CTAD would collapse a single tuple argument
        NMTOOLS_CAST_NETWORK(edges)
        constexpr inline auto weights = nmtools_tuple{1_ct};
        inline const auto weights_rt = nmtools_array{ 1 };
        constexpr inline auto roots = nmtools_tuple{0_ct};
        inline const auto roots_rt = nmtools_array{ 0 };
    }
    NMTOOLS_TESTING_DECLARE_EXPECT(case7)
    {
        constexpr inline auto schedule = nmtools_array{ 0 };
    }

    // dead node 3 unreachable from root 2 ; drops out of the schedule
    NMTOOLS_TESTING_DECLARE_ARGS(case8)
    {
        constexpr inline auto edges = nmtools_tuple{nmtools_tuple{}, nmtools_tuple{}, nmtools_tuple{0_ct, 1_ct}, nmtools_tuple{}};
        NMTOOLS_CAST_NETWORK(edges)
        constexpr inline auto weights = nmtools_tuple{1_ct, 1_ct, 2_ct, 1_ct};
        inline const auto weights_rt = nmtools_array{ 1, 1, 2, 1 };
        constexpr inline auto roots = nmtools_tuple{2_ct};
        inline const auto roots_rt = nmtools_array{ 2 };
    }
    NMTOOLS_TESTING_DECLARE_EXPECT(case8)
    {
        constexpr inline auto schedule = nmtools_array{ 0, 1, 2 };
    }

    // heaviest-first beats arg order : res=[L,H] emits H's subtree first
    NMTOOLS_TESTING_DECLARE_ARGS(case9)
    {
        constexpr inline auto edges = nmtools_tuple{nmtools_tuple{}, nmtools_tuple{}, nmtools_tuple{}, nmtools_tuple{1_ct, 2_ct}, nmtools_tuple{0_ct, 3_ct}};
        NMTOOLS_CAST_NETWORK(edges)
        constexpr inline auto weights = nmtools_tuple{1_ct, 1_ct, 1_ct, 2_ct, 3_ct};
        inline const auto weights_rt = nmtools_array{ 1, 1, 1, 2, 3 };
        constexpr inline auto roots = nmtools_tuple{4_ct};
        inline const auto roots_rt = nmtools_array{ 4 };
    }
    NMTOOLS_TESTING_DECLARE_EXPECT(case9)
    {
        constexpr inline auto schedule = nmtools_array{ 1, 2, 3, 0, 4 };
    }

    // root id out of range ; Nothing at runtime, SCHEDULE_INVALID folded
    NMTOOLS_TESTING_DECLARE_ARGS(case10)
    {
        constexpr inline auto edges = nmtools_tuple<nmtools_tuple<>>{nmtools_tuple<>{}}; // explicit type : CTAD would collapse a single tuple argument
        NMTOOLS_CAST_NETWORK(edges)
        constexpr inline auto weights = nmtools_tuple{1_ct};
        inline const auto weights_rt = nmtools_array{ 1 };
        constexpr inline auto roots = nmtools_tuple{5_ct};
        inline const auto roots_rt = nmtools_array{ 5 };
    }
    NMTOOLS_TESTING_DECLARE_EXPECT(case10)
    {
        constexpr inline auto schedule = meta::Nothing;
    }

} // NMTOOLS_TESTING_DECLARE_CASE

#endif // NMTOOLS_TESTING_DATA_TRANSFORM_SCHEDULE_HPP

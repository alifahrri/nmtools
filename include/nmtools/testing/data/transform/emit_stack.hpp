#ifndef NMTOOLS_TESTING_DATA_TRANSFORM_EMIT_STACK_HPP
#define NMTOOLS_TESTING_DATA_TRANSFORM_EMIT_STACK_HPP

#include "nmtools/core/stack.hpp"
#include "nmtools/testing/testing.hpp"
#include "nmtools/testing/network_cast.hpp"

namespace stack = nmtools::stack;

NMTOOLS_TESTING_DECLARE_CASE(transform, emit_stack)
{
    using nmtools_array;
    using nmtools_tuple;

    using namespace literals;

    // single binary op ; nothing spills (easy_02)
    NMTOOLS_TESTING_DECLARE_ARGS(case1)
    {
        constexpr inline auto edges = nmtools_tuple{nmtools_tuple{}, nmtools_tuple{}, nmtools_tuple{0_ct, 1_ct}};
        NMTOOLS_CAST_NETWORK(edges)
        constexpr inline auto schedule = nmtools_tuple{0_ct, 1_ct, 2_ct};
        inline const auto schedule_rt = nmtools_array{ 0, 1, 2 };
        constexpr inline auto ids = nmtools_tuple{};
        inline const auto ids_rt = nmtools_array<int,0>{};
        constexpr inline auto colors = nmtools_tuple{};
        inline const auto colors_rt = nmtools_array<int,0>{};
        constexpr inline auto roots = nmtools_tuple{2_ct};
        inline const auto roots_rt = nmtools_array{ 2 };
    }
    NMTOOLS_TESTING_DECLARE_EXPECT(case1)
    {
        constexpr inline auto program = nmtools_array{
            stack::instruction_t{stack::op_code::OP , 0},
            stack::instruction_t{stack::op_code::OP , 1},
            stack::instruction_t{stack::op_code::OP , 2}
        };
    }

    // diamond ; GET/SWAP pushes of the shared t1 (medium_02)
    NMTOOLS_TESTING_DECLARE_ARGS(case2)
    {
        constexpr inline auto edges = nmtools_tuple{nmtools_tuple{}, nmtools_tuple{}, nmtools_tuple{}, nmtools_tuple{}, nmtools_tuple{0_ct, 1_ct}, nmtools_tuple{4_ct, 2_ct}, nmtools_tuple{4_ct, 3_ct}, nmtools_tuple{5_ct, 6_ct}};
        NMTOOLS_CAST_NETWORK(edges)
        constexpr inline auto schedule = nmtools_tuple{0_ct, 1_ct, 4_ct, 2_ct, 5_ct, 3_ct, 6_ct, 7_ct};
        inline const auto schedule_rt = nmtools_array{ 0, 1, 4, 2, 5, 3, 6, 7 };
        constexpr inline auto ids = nmtools_tuple{4_ct};
        inline const auto ids_rt = nmtools_array{ 4 };
        constexpr inline auto colors = nmtools_tuple{0_ct};
        inline const auto colors_rt = nmtools_array{ 0 };
        constexpr inline auto roots = nmtools_tuple{7_ct};
        inline const auto roots_rt = nmtools_array{ 7 };
    }
    NMTOOLS_TESTING_DECLARE_EXPECT(case2)
    {
        constexpr inline auto program = nmtools_array{
            stack::instruction_t{stack::op_code::OP , 0},
            stack::instruction_t{stack::op_code::OP , 1},
            stack::instruction_t{stack::op_code::OP , 4},
            stack::instruction_t{stack::op_code::STORE , 0},
            stack::instruction_t{stack::op_code::OP , 2},
            stack::instruction_t{stack::op_code::GET , 0},
            stack::instruction_t{stack::op_code::SWAP , 0},
            stack::instruction_t{stack::op_code::OP , 5},
            stack::instruction_t{stack::op_code::OP , 3},
            stack::instruction_t{stack::op_code::GET , 0},
            stack::instruction_t{stack::op_code::SWAP , 0},
            stack::instruction_t{stack::op_code::OP , 6},
            stack::instruction_t{stack::op_code::OP , 7}
        };
    }

    // self-pairing twice ; both-stored GET pair (medium_03)
    NMTOOLS_TESTING_DECLARE_ARGS(case3)
    {
        constexpr inline auto edges = nmtools_tuple{nmtools_tuple{}, nmtools_tuple{}, nmtools_tuple{}, nmtools_tuple{0_ct, 1_ct}, nmtools_tuple{3_ct, 3_ct}, nmtools_tuple{4_ct, 2_ct}, nmtools_tuple{5_ct, 5_ct}};
        NMTOOLS_CAST_NETWORK(edges)
        constexpr inline auto schedule = nmtools_tuple{0_ct, 1_ct, 3_ct, 4_ct, 2_ct, 5_ct, 6_ct};
        inline const auto schedule_rt = nmtools_array{ 0, 1, 3, 4, 2, 5, 6 };
        constexpr inline auto ids = nmtools_tuple{3_ct, 5_ct};
        inline const auto ids_rt = nmtools_array{ 3, 5 };
        constexpr inline auto colors = nmtools_tuple{0_ct, 0_ct};
        inline const auto colors_rt = nmtools_array{ 0, 0 };
        constexpr inline auto roots = nmtools_tuple{6_ct};
        inline const auto roots_rt = nmtools_array{ 6 };
    }
    NMTOOLS_TESTING_DECLARE_EXPECT(case3)
    {
        constexpr inline auto program = nmtools_array{
            stack::instruction_t{stack::op_code::OP , 0},
            stack::instruction_t{stack::op_code::OP , 1},
            stack::instruction_t{stack::op_code::OP , 3},
            stack::instruction_t{stack::op_code::TEE , 0},
            stack::instruction_t{stack::op_code::GET , 0},
            stack::instruction_t{stack::op_code::OP , 4},
            stack::instruction_t{stack::op_code::OP , 2},
            stack::instruction_t{stack::op_code::OP , 5},
            stack::instruction_t{stack::op_code::TEE , 0},
            stack::instruction_t{stack::op_code::GET , 0},
            stack::instruction_t{stack::op_code::OP , 6}
        };
    }

    // clique ; explicit GET pairs, four slots (hard_01)
    NMTOOLS_TESTING_DECLARE_ARGS(case4)
    {
        constexpr inline auto edges = nmtools_tuple{nmtools_tuple{}, nmtools_tuple{}, nmtools_tuple{}, nmtools_tuple{0_ct, 1_ct}, nmtools_tuple{1_ct, 2_ct}, nmtools_tuple{0_ct, 2_ct}, nmtools_tuple{3_ct, 4_ct}, nmtools_tuple{4_ct, 5_ct}, nmtools_tuple{3_ct, 5_ct}, nmtools_tuple{6_ct, 7_ct}, nmtools_tuple{9_ct, 8_ct}};
        NMTOOLS_CAST_NETWORK(edges)
        constexpr inline auto schedule = nmtools_tuple{0_ct, 1_ct, 3_ct, 2_ct, 4_ct, 6_ct, 5_ct, 7_ct, 9_ct, 8_ct, 10_ct};
        inline const auto schedule_rt = nmtools_array{ 0, 1, 3, 2, 4, 6, 5, 7, 9, 8, 10 };
        constexpr inline auto ids = nmtools_tuple{0_ct, 1_ct, 3_ct, 2_ct, 4_ct, 5_ct};
        inline const auto ids_rt = nmtools_array{ 0, 1, 3, 2, 4, 5 };
        constexpr inline auto colors = nmtools_tuple{1_ct, 3_ct, 0_ct, 2_ct, 3_ct, 1_ct};
        inline const auto colors_rt = nmtools_array{ 1, 3, 0, 2, 3, 1 };
        constexpr inline auto roots = nmtools_tuple{10_ct};
        inline const auto roots_rt = nmtools_array{ 10 };
    }
    NMTOOLS_TESTING_DECLARE_EXPECT(case4)
    {
        constexpr inline auto program = nmtools_array{
            stack::instruction_t{stack::op_code::OP , 0},
            stack::instruction_t{stack::op_code::STORE , 1},
            stack::instruction_t{stack::op_code::OP , 1},
            stack::instruction_t{stack::op_code::STORE , 3},
            stack::instruction_t{stack::op_code::GET , 1},
            stack::instruction_t{stack::op_code::GET , 3},
            stack::instruction_t{stack::op_code::OP , 3},
            stack::instruction_t{stack::op_code::STORE , 0},
            stack::instruction_t{stack::op_code::OP , 2},
            stack::instruction_t{stack::op_code::STORE , 2},
            stack::instruction_t{stack::op_code::GET , 3},
            stack::instruction_t{stack::op_code::GET , 2},
            stack::instruction_t{stack::op_code::OP , 4},
            stack::instruction_t{stack::op_code::STORE , 3},
            stack::instruction_t{stack::op_code::GET , 0},
            stack::instruction_t{stack::op_code::GET , 3},
            stack::instruction_t{stack::op_code::OP , 6},
            stack::instruction_t{stack::op_code::GET , 1},
            stack::instruction_t{stack::op_code::GET , 2},
            stack::instruction_t{stack::op_code::OP , 5},
            stack::instruction_t{stack::op_code::STORE , 1},
            stack::instruction_t{stack::op_code::GET , 3},
            stack::instruction_t{stack::op_code::GET , 1},
            stack::instruction_t{stack::op_code::OP , 7},
            stack::instruction_t{stack::op_code::OP , 9},
            stack::instruction_t{stack::op_code::GET , 0},
            stack::instruction_t{stack::op_code::GET , 1},
            stack::instruction_t{stack::op_code::OP , 8},
            stack::instruction_t{stack::op_code::OP , 10}
        };
    }

    // multi-root ; TEE fusion and trailing root GET (hard_02)
    NMTOOLS_TESTING_DECLARE_ARGS(case5)
    {
        constexpr inline auto edges = nmtools_tuple{nmtools_tuple{}, nmtools_tuple{}, nmtools_tuple{0_ct, 1_ct}, nmtools_tuple{2_ct, 2_ct}, nmtools_tuple{3_ct, 2_ct}};
        NMTOOLS_CAST_NETWORK(edges)
        constexpr inline auto schedule = nmtools_tuple{0_ct, 1_ct, 2_ct, 3_ct, 4_ct};
        inline const auto schedule_rt = nmtools_array{ 0, 1, 2, 3, 4 };
        constexpr inline auto ids = nmtools_tuple{2_ct};
        inline const auto ids_rt = nmtools_array{ 2 };
        constexpr inline auto colors = nmtools_tuple{0_ct};
        inline const auto colors_rt = nmtools_array{ 0 };
        constexpr inline auto roots = nmtools_tuple{4_ct, 2_ct};
        inline const auto roots_rt = nmtools_array{ 4, 2 };
    }
    NMTOOLS_TESTING_DECLARE_EXPECT(case5)
    {
        constexpr inline auto program = nmtools_array{
            stack::instruction_t{stack::op_code::OP , 0},
            stack::instruction_t{stack::op_code::OP , 1},
            stack::instruction_t{stack::op_code::OP , 2},
            stack::instruction_t{stack::op_code::TEE , 0},
            stack::instruction_t{stack::op_code::GET , 0},
            stack::instruction_t{stack::op_code::OP , 3},
            stack::instruction_t{stack::op_code::GET , 0},
            stack::instruction_t{stack::op_code::OP , 4},
            stack::instruction_t{stack::op_code::GET , 0}
        };
    }

    // isolated leaf root ; a single OP (case6 of stackify)
    NMTOOLS_TESTING_DECLARE_ARGS(case6)
    {
        constexpr inline auto edges = nmtools_tuple<nmtools_tuple<>>{nmtools_tuple<>{}}; // explicit type : CTAD would collapse a single tuple argument
        NMTOOLS_CAST_NETWORK(edges)
        constexpr inline auto schedule = nmtools_tuple{0_ct};
        inline const auto schedule_rt = nmtools_array{ 0 };
        constexpr inline auto ids = nmtools_tuple{};
        inline const auto ids_rt = nmtools_array<int,0>{};
        constexpr inline auto colors = nmtools_tuple{};
        inline const auto colors_rt = nmtools_array<int,0>{};
        constexpr inline auto roots = nmtools_tuple{0_ct};
        inline const auto roots_rt = nmtools_array{ 0 };
    }
    NMTOOLS_TESTING_DECLARE_EXPECT(case6)
    {
        constexpr inline auto program = nmtools_array{
            stack::instruction_t{stack::op_code::OP , 0}
        };
    }

    // non-commutative root with heavy rhs ; SWAP on the bare stack
    NMTOOLS_TESTING_DECLARE_ARGS(case7)
    {
        constexpr inline auto edges = nmtools_tuple{nmtools_tuple{}, nmtools_tuple{}, nmtools_tuple{}, nmtools_tuple{0_ct, 1_ct}, nmtools_tuple{2_ct, 3_ct}};
        NMTOOLS_CAST_NETWORK(edges)
        constexpr inline auto schedule = nmtools_tuple{0_ct, 1_ct, 3_ct, 2_ct, 4_ct};
        inline const auto schedule_rt = nmtools_array{ 0, 1, 3, 2, 4 };
        constexpr inline auto ids = nmtools_tuple{};
        inline const auto ids_rt = nmtools_array<int,0>{};
        constexpr inline auto colors = nmtools_tuple{};
        inline const auto colors_rt = nmtools_array<int,0>{};
        constexpr inline auto roots = nmtools_tuple{4_ct};
        inline const auto roots_rt = nmtools_array{ 4 };
    }
    NMTOOLS_TESTING_DECLARE_EXPECT(case7)
    {
        constexpr inline auto program = nmtools_array{
            stack::instruction_t{stack::op_code::OP , 0},
            stack::instruction_t{stack::op_code::OP , 1},
            stack::instruction_t{stack::op_code::OP , 3},
            stack::instruction_t{stack::op_code::OP , 2},
            stack::instruction_t{stack::op_code::SWAP , 0},
            stack::instruction_t{stack::op_code::OP , 4}
        };
    }

    // root id out of range ; Nothing at runtime, EMIT_STACK_INVALID folded
    NMTOOLS_TESTING_DECLARE_ARGS(case8)
    {
        constexpr inline auto edges = nmtools_tuple<nmtools_tuple<>>{nmtools_tuple<>{}}; // explicit type : CTAD would collapse a single tuple argument
        NMTOOLS_CAST_NETWORK(edges)
        constexpr inline auto schedule = nmtools_tuple{0_ct};
        inline const auto schedule_rt = nmtools_array{ 0 };
        constexpr inline auto ids = nmtools_tuple{};
        inline const auto ids_rt = nmtools_array<int,0>{};
        constexpr inline auto colors = nmtools_tuple{};
        inline const auto colors_rt = nmtools_array<int,0>{};
        constexpr inline auto roots = nmtools_tuple{5_ct};
        inline const auto roots_rt = nmtools_array{ 5 };
    }
    NMTOOLS_TESTING_DECLARE_EXPECT(case8)
    {
        constexpr inline auto emit_stack = meta::Nothing;
    }

    // schedule entry out of range for n = 1
    NMTOOLS_TESTING_DECLARE_ARGS(case9)
    {
        constexpr inline auto edges = nmtools_tuple<nmtools_tuple<>>{nmtools_tuple<>{}}; // explicit type : CTAD would collapse a single tuple argument
        NMTOOLS_CAST_NETWORK(edges)
        constexpr inline auto schedule = nmtools_tuple{0_ct, 4_ct};
        inline const auto schedule_rt = nmtools_array{ 0, 4 };
        constexpr inline auto ids = nmtools_tuple{};
        inline const auto ids_rt = nmtools_array<int,0>{};
        constexpr inline auto colors = nmtools_tuple{};
        inline const auto colors_rt = nmtools_array<int,0>{};
        constexpr inline auto roots = nmtools_tuple{0_ct};
        inline const auto roots_rt = nmtools_array{ 0 };
    }
    NMTOOLS_TESTING_DECLARE_EXPECT(case9)
    {
        constexpr inline auto emit_stack = meta::Nothing;
    }

} // NMTOOLS_TESTING_DECLARE_CASE

#endif // NMTOOLS_TESTING_DATA_TRANSFORM_EMIT_STACK_HPP

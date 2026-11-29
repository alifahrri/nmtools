#include "nmtools/core/transform/emit_stack.hpp"
#include "nmtools/testing/data/transform/emit_stack.hpp"
#include "nmtools/context/default.hpp"
#include "nmtools/testing/doctest.hpp"

#define EMIT_STACK_SUBCASE(case_name, ...) \
SUBCASE(#case_name) \
{ \
    NMTOOLS_TESTING_USE_CASE(transform, emit_stack, case_name); \
    using namespace args; \
    auto result = nmtools::functional::emit_stack(__VA_ARGS__); \
    REQUIRE( nmtools::has_value(result) ); \
    auto out = nmtools::unwrap(result); \
    NMTOOLS_ASSERT_EQUAL( nmtools::get<0>(out), expect::opcodes ); \
    NMTOOLS_ASSERT_EQUAL( nmtools::get<1>(out), expect::operands ); \
}

#define CONSTEXPR_EMIT_STACK_SUBCASE(case_name, ...) \
SUBCASE(#case_name) \
{ \
    NMTOOLS_TESTING_USE_CASE(transform, emit_stack, case_name); \
    using namespace args; \
    constexpr auto result = nmtools::functional::emit_stack(__VA_ARGS__); \
    REQUIRE( nmtools::has_value(result) ); \
    constexpr auto out = nmtools::unwrap(result); \
    NMTOOLS_ASSERT_EQUAL( nmtools::get<0>(out), expect::opcodes ); \
    NMTOOLS_ASSERT_EQUAL( nmtools::get<1>(out), expect::operands ); \
}

#define EMIT_STACK_INVALID_SUBCASE(case_name, ...) \
SUBCASE(#case_name) \
{ \
    NMTOOLS_TESTING_USE_CASE(transform, emit_stack, case_name); \
    using namespace args; \
    auto result = nmtools::functional::emit_stack(__VA_ARGS__); \
    CHECK( !nmtools::has_value(result) ); \
}

// constant inputs fold : an invalid call yields the EMIT_STACK_INVALID fail
// type at compile time instead of a runtime meta::Nothing ; checked as a
// runtime bool so the red baseline still compiles
#define EMIT_STACK_COMPILE_INVALID_SUBCASE(case_name, ...) \
SUBCASE(#case_name) \
{ \
    NMTOOLS_TESTING_USE_CASE(transform, emit_stack, case_name); \
    using namespace args; \
    CHECK((nmtools::meta::is_same_v< \
        decltype(nmtools::functional::emit_stack(__VA_ARGS__)) \
        , nmtools::meta::error::EMIT_STACK_INVALID< \
            std::remove_const_t<decltype(edges)> \
            ,std::remove_const_t<decltype(schedule)> \
            ,std::remove_const_t<decltype(ids)> \
            ,std::remove_const_t<decltype(colors)> \
            ,std::remove_const_t<decltype(roots)>> >)); \
}

TEST_CASE("emit_stack(case1)" * doctest::test_suite("transform::emit_stack"))
{
    EMIT_STACK_SUBCASE( case1, edges, schedule, ids, colors, roots );
    EMIT_STACK_SUBCASE( case1, edges_v_v, schedule_rt, ids_rt, colors_rt, roots_rt );
    EMIT_STACK_SUBCASE( case1, edges_a_a, schedule_rt, ids_rt, colors_rt, roots_rt );
}

TEST_CASE("constexpr_emit_stack(case1)" * doctest::test_suite("transform::emit_stack"))
{
    CONSTEXPR_EMIT_STACK_SUBCASE( case1, edges, schedule, ids, colors, roots );
}

// both-operand GET pairs come explicit : no SWAP needed
TEST_CASE("emit_stack(case2)" * doctest::test_suite("transform::emit_stack"))
{
    EMIT_STACK_SUBCASE( case2, edges, schedule, ids, colors, roots );
    EMIT_STACK_SUBCASE( case2, edges_v_v, schedule_rt, ids_rt, colors_rt, roots_rt );
}

TEST_CASE("emit_stack(case3)" * doctest::test_suite("transform::emit_stack"))
{
    EMIT_STACK_SUBCASE( case3, edges, schedule, ids, colors, roots );
    EMIT_STACK_SUBCASE( case3, edges_v_v, schedule_rt, ids_rt, colors_rt, roots_rt );
}

TEST_CASE("emit_stack(case4)" * doctest::test_suite("transform::emit_stack"))
{
    EMIT_STACK_SUBCASE( case4, edges, schedule, ids, colors, roots );
    EMIT_STACK_SUBCASE( case4, edges_v_v, schedule_rt, ids_rt, colors_rt, roots_rt );
}

TEST_CASE("constexpr_emit_stack(case4)" * doctest::test_suite("transform::emit_stack"))
{
    CONSTEXPR_EMIT_STACK_SUBCASE( case4, edges, schedule, ids, colors, roots );
}

// TEE fusion and the trailing spilled-root GET
TEST_CASE("emit_stack(case5)" * doctest::test_suite("transform::emit_stack"))
{
    EMIT_STACK_SUBCASE( case5, edges, schedule, ids, colors, roots );
    EMIT_STACK_SUBCASE( case5, edges_v_v, schedule_rt, ids_rt, colors_rt, roots_rt );
}

TEST_CASE("constexpr_emit_stack(case5)" * doctest::test_suite("transform::emit_stack"))
{
    CONSTEXPR_EMIT_STACK_SUBCASE( case5, edges, schedule, ids, colors, roots );
}

TEST_CASE("emit_stack(case6)" * doctest::test_suite("transform::emit_stack"))
{
    EMIT_STACK_SUBCASE( case6, edges, schedule, ids, colors, roots );
    EMIT_STACK_SUBCASE( case6, edges_v_v, schedule_rt, ids_rt, colors_rt, roots_rt );
}

// heavy rhs on a bare stack ; the emitter must SWAP (neither-stored branch)
TEST_CASE("emit_stack(case7)" * doctest::test_suite("transform::emit_stack"))
{
    EMIT_STACK_SUBCASE( case7, edges, schedule, ids, colors, roots );
    EMIT_STACK_SUBCASE( case7, edges_v_v, schedule_rt, ids_rt, colors_rt, roots_rt );
}

TEST_CASE("constexpr_emit_stack(case7)" * doctest::test_suite("transform::emit_stack"))
{
    CONSTEXPR_EMIT_STACK_SUBCASE( case7, edges, schedule, ids, colors, roots );
}

// root and schedule entry out of range : constant calls fold to the
// EMIT_STACK_INVALID fail type, dynamic containers yield Nothing
TEST_CASE("emit_stack_rejects_invalid_input" * doctest::test_suite("transform::emit_stack"))
{
    EMIT_STACK_COMPILE_INVALID_SUBCASE( case8, edges, schedule, ids, colors, roots );
    EMIT_STACK_INVALID_SUBCASE( case8, edges_v_v, schedule_rt, ids_rt, colors_rt, roots_rt );
    EMIT_STACK_COMPILE_INVALID_SUBCASE( case9, edges, schedule, ids, colors, roots );
    EMIT_STACK_INVALID_SUBCASE( case9, edges_sv_sv, schedule_rt, ids_rt, colors_rt, roots_rt );
}

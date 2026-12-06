#include "nmtools/core/transform/stackify.hpp"
#include "nmtools/core/stack.hpp"
#include "nmtools/testing/data/transform/stackify.hpp"
#include "nmtools/context/default.hpp"
#include "nmtools/testing/doctest.hpp"

#include <algorithm>
#include <vector>

namespace
{
    using nmtools::at;
    using nmtools::get;
    using nmtools::len;

    // cross-stage invariants of the composed pipeline :
    //   schedule is a permutation over all n nodes (live graphs)
    //   flags binary and exactly the flagged nodes appear in ids
    //   starts strictly ascending, half-open intervals inside [0, n]
    //   coloring legal (overlapping intervals differ), compact and with
    //   the same slot count as the reference -- assignments may differ,
    //   the count may not
    // slot budget read straight off the program : highest slot operand
    // plus one , zero when nothing spills . replaces the old check that
    // walked the internal interval/coloring arrays stackify no longer
    // returns -- those stages keep their own test files
    template <typename program_t>
    nm_size_t slots_of_program(const program_t& program)
    {
        nm_size_t m = 0;
        bool any = false;
        for (nm_size_t i=0; i<(nm_size_t)len(program); i++) {
            auto ins = at(program,i);
            using op_code = nmtools::stack::op_code;
            if (ins.code == op_code::GET || ins.code == op_code::STORE
                || ins.code == op_code::TEE) {
                any = true;
                if ((nm_size_t)ins.operand >= m) { m = (nm_size_t)ins.operand + 1; }
            }
        }
        return any ? m : 0;
    }

    template <typename colors_t>
    nm_size_t slots_of(const colors_t& colors)
    {
        nm_size_t m = 0;
        for (nm_size_t k=0; k<(nm_size_t)len(colors); k++) {
            auto c = (nm_size_t)at(colors,k);
            if (c >= m) { m = c + 1; }
        }
        return m;
    }


    // replay a program : OP resolves its node through the fixture ops table
    // (PARAM pushes 10 + id, matching the generator env ; unary pops one,
    // binary pops rhs then lhs), GET/STORE/TEE address slots, SWAP exchanges
    // the top two. returns the final top of stack
    template <typename ops_t, typename program_t>
    long long run_program(const ops_t& ops, const program_t& program)
    {
        std::vector<long long> stack, slots((nm_size_t)len(ops), 0);
        auto pop = [&stack](){ auto v = stack.back(); stack.pop_back(); return v; };
        for (nm_size_t i=0; i<(nm_size_t)len(program); i++) {
            auto ins = at(program,i);
            auto op = (int)ins.code;
            auto arg = (nm_size_t)ins.operand;
            using op_code = nmtools::stack::op_code;
            if (op == (int)op_code::OP) {
                switch ((int)at(ops,arg)) {
                    case 0: stack.push_back(10 + (long long)arg); break;     // PARAM
                    case 1: { auto r=pop(), l=pop(); stack.push_back(l+r); } break;
                    case 2: { auto r=pop(), l=pop(); stack.push_back(l-r); } break;
                    case 3: { auto r=pop(), l=pop(); stack.push_back(l*r); } break;
                    case 4: { auto r=pop(), l=pop(); auto q=l/r;             // floordiv
                              if ((l%r) && ((l<0)!=(r<0))) { q -= 1; }
                              stack.push_back(q); } break;
                    case 5: { auto v=pop(); stack.push_back(-v); } break;
                    default: return -1;
                }
            } else if (op == (int)op_code::SWAP) {
                std::swap(stack[stack.size()-1], stack[stack.size()-2]);
            } else if (op == (int)op_code::GET) {
                stack.push_back(slots[arg]);
            } else if (op == (int)op_code::STORE) {
                slots[arg] = pop();
            } else if (op == (int)op_code::TEE) {
                slots[arg] = stack.back();
            } else {
                return -1; // unimplemented shuffle in the test VM
            }
        }
        return stack.empty() ? -1 : stack.back();
    }

    // the program stream must match the fixture's parallel expect arrays ;
    // works for runtime instruction_t values and compile-time
    // constant_instruction tuples alike (.code/.operand are shared names)
    template <typename program_t, typename opcodes_t, typename operands_t>
    bool program_matches(const program_t& program, const opcodes_t& opcodes, const operands_t& operands)
    {
        using bare_t = nmtools::remove_cvref_t<program_t>;
        if constexpr (nmtools::meta::is_tuple_v<bare_t>) {
            // folded form : everything is visible in the type , including
            // the length , so a mismatch is caught without touching values
            if constexpr (nmtools::len_v<bare_t> != nmtools::len_v<opcodes_t>) {
                return false;
            } else {
                constexpr bare_t tp{};
                return nmtools::meta::template_reduce<(nm_size_t)nmtools::len_v<bare_t>>(
                    [&](auto init, auto index){
                        constexpr auto I = decltype(index)::value;
                        if (!init) { return false; }
                        using ins_t = nmtools::remove_cvref_t<decltype(nmtools::get<I>(tp))>;
                        return ((int)ins_t::code == (int)opcodes[I])
                            && ((nm_size_t)ins_t::operand == (nm_size_t)operands[I]);
                    }, true);
            }
        } else {
            if ((nm_size_t)nmtools::len(program) != (nm_size_t)nmtools::len(opcodes)) {
                return false;
            }
            for (nm_size_t i=0; i<(nm_size_t)nmtools::len(program); i++) {
                auto ins = nmtools::at(program,i);
                if ((int)ins.code != (int)nmtools::at(opcodes,i)) { return false; }
                if ((nm_size_t)ins.operand != (nm_size_t)nmtools::at(operands,i)) { return false; }
            }
            return true;
        }
    }
}

#define STACKIFY_SUBCASE(case_name, ...) \
SUBCASE(#case_name) \
{ \
    NMTOOLS_TESTING_USE_CASE(transform, stackify, case_name); \
    using namespace args; \
    auto result = nmtools::functional::stackify(__VA_ARGS__); \
    REQUIRE( nmtools::has_value(result) ); \
    auto out = nmtools::unwrap(result); \
    CHECK_MESSAGE( (program_matches(out, expect::opcodes, expect::operands)) \
        ,"program matches expected opcodes/operands" ); \
}

#define CONSTEXPR_STACKIFY_SUBCASE(case_name, ...) \
SUBCASE(#case_name) \
{ \
    NMTOOLS_TESTING_USE_CASE(transform, stackify, case_name); \
    using namespace args; \
    constexpr auto result = nmtools::functional::stackify(__VA_ARGS__); \
    REQUIRE( nmtools::has_value(result) ); \
    auto out = nmtools::unwrap(result); \
    CHECK_MESSAGE( (program_matches(out, expect::opcodes, expect::operands)) \
        ,"program matches expected opcodes/operands" ); \
}

#define STACKIFY_INVALID_SUBCASE(case_name, ...) \
SUBCASE(#case_name) \
{ \
    NMTOOLS_TESTING_USE_CASE(transform, stackify, case_name); \
    using namespace args; \
    auto result = nmtools::functional::stackify(__VA_ARGS__); \
    CHECK( !nmtools::has_value(result) ); \
}

// constant inputs fold : an invalid call yields the STACKIFY_INVALID fail
// type at compile time instead of a runtime meta::Nothing ; checked as a
// runtime bool so the red baseline still compiles
#define STACKIFY_COMPILE_INVALID_SUBCASE(case_name, edges, roots) \
SUBCASE(#case_name) \
{ \
    NMTOOLS_TESTING_USE_CASE(transform, stackify, case_name); \
    using namespace args; \
    CHECK((nmtools::meta::is_same_v< \
        decltype(nmtools::functional::stackify(edges, roots)) \
        , nmtools::meta::error::STACKIFY_INVALID< \
            std::remove_const_t<decltype(edges)> \
            ,std::remove_const_t<decltype(roots)>> >)); \
}

#define STACKIFY_INVARIANT_SUBCASE(case_name, edges, roots, n) \
SUBCASE(#case_name) \
{ \
    NMTOOLS_TESTING_USE_CASE(transform, stackify, case_name); \
    using namespace args; \
    auto result = nmtools::functional::stackify(edges, roots); \
    REQUIRE( nmtools::has_value(result) ); \
    auto out = nmtools::unwrap(result); \
    CHECK_MESSAGE( (slots_of_program(out) == slots_of(expect::colors)) \
        ,"the program fits in the reference slot count and uses them all" ); \
}

TEST_CASE("stackify(case1)" * doctest::test_suite("transform::stackify"))
{
    STACKIFY_SUBCASE( case1, edges, roots );
    STACKIFY_SUBCASE( case1, edges_v_v, roots_rt );
    STACKIFY_SUBCASE( case1, edges_a_a, roots_rt );
}

TEST_CASE("constexpr_stackify(case1)" * doctest::test_suite("transform::stackify"))
{
    CONSTEXPR_STACKIFY_SUBCASE( case1, edges, roots );
}

TEST_CASE("stackify(case2)" * doctest::test_suite("transform::stackify"))
{
    STACKIFY_SUBCASE( case2, edges, roots );
    STACKIFY_SUBCASE( case2, edges_v_v, roots_rt );
}

TEST_CASE("constexpr_stackify(case2)" * doctest::test_suite("transform::stackify"))
{
    CONSTEXPR_STACKIFY_SUBCASE( case2, edges, roots );
}

TEST_CASE("stackify(case3)" * doctest::test_suite("transform::stackify"))
{
    STACKIFY_SUBCASE( case3, edges, roots );
    STACKIFY_SUBCASE( case3, edges_v_v, roots_rt );
}

TEST_CASE("stackify(case4)" * doctest::test_suite("transform::stackify"))
{
    STACKIFY_SUBCASE( case4, edges, roots );
    STACKIFY_SUBCASE( case4, edges_v_v, roots_rt );
}

// the strict composition test : six spills, four slots, DSATUR assignment
TEST_CASE("constexpr_stackify(case4)" * doctest::test_suite("transform::stackify"))
{
    CONSTEXPR_STACKIFY_SUBCASE( case4, edges, roots );
}

// multi-root ; the root t1 lives to the end of the schedule
TEST_CASE("stackify(case5)" * doctest::test_suite("transform::stackify"))
{
    STACKIFY_SUBCASE( case5, edges, roots );
    STACKIFY_SUBCASE( case5, edges_v_v, roots_rt );
}

TEST_CASE("constexpr_stackify(case5)" * doctest::test_suite("transform::stackify"))
{
    CONSTEXPR_STACKIFY_SUBCASE( case5, edges, roots );
}

TEST_CASE("stackify(case6)" * doctest::test_suite("transform::stackify"))
{
    STACKIFY_SUBCASE( case6, edges, roots );
    STACKIFY_SUBCASE( case6, edges_v_v, roots_rt );
}

// heavy rhs on a bare stack ; the emitted program must SWAP before SUB
TEST_CASE("stackify(case7)" * doctest::test_suite("transform::stackify"))
{
    STACKIFY_SUBCASE( case7, edges, roots );
    STACKIFY_SUBCASE( case7, edges_v_v, roots_rt );
}

TEST_CASE("constexpr_stackify(case7)" * doctest::test_suite("transform::stackify"))
{
    CONSTEXPR_STACKIFY_SUBCASE( case7, edges, roots );
}

TEST_CASE("stackify_invariants" * doctest::test_suite("transform::stackify"))
{
    STACKIFY_INVARIANT_SUBCASE( case2, edges_v_v, roots_rt, 8 );
    STACKIFY_INVARIANT_SUBCASE( case3, edges_v_v, roots_rt, 7 );
    STACKIFY_INVARIANT_SUBCASE( case4, edges_v_v, roots_rt, 11 );
    STACKIFY_INVARIANT_SUBCASE( case5, edges_v_v, roots_rt, 5 );
    STACKIFY_INVARIANT_SUBCASE( case6, edges_v_v, roots_rt, 1 );
}

// the emitted program must compute the DAG : replay it in a tiny VM under
// the generator env (param value = 10 + node id) and check the top of stack
TEST_CASE("stackify_program_semantics" * doctest::test_suite("transform::stackify"))
{
#define STACKIFY_VM_SUBCASE(case_name, edges, roots) \
SUBCASE(#case_name) \
{ \
    NMTOOLS_TESTING_USE_CASE(transform, stackify, case_name); \
    using namespace args; \
    auto result = nmtools::functional::stackify(edges, roots); \
    REQUIRE( nmtools::has_value(result) ); \
    auto out = nmtools::unwrap(result); \
    CHECK_MESSAGE( (run_program(expect::ops, out) \
        == (long long)expect::result) \
        ,"emitted program evaluates to the reference result" ); \
}
    STACKIFY_VM_SUBCASE( case1, edges_v_v, roots_rt );
    STACKIFY_VM_SUBCASE( case2, edges_v_v, roots_rt );
    STACKIFY_VM_SUBCASE( case3, edges_v_v, roots_rt );
    STACKIFY_VM_SUBCASE( case4, edges_v_v, roots_rt );
    STACKIFY_VM_SUBCASE( case5, edges_v_v, roots_rt );
    STACKIFY_VM_SUBCASE( case6, edges_v_v, roots_rt );
    STACKIFY_VM_SUBCASE( case7, edges_v_v, roots_rt );
#undef STACKIFY_VM_SUBCASE
}

// dead node (no position permutation), cycle and root out of range :
// constant calls fold to the STACKIFY_INVALID fail type, dynamic
// containers yield Nothing at runtime
TEST_CASE("stackify_rejects_invalid_input" * doctest::test_suite("transform::stackify"))
{
    STACKIFY_INVALID_SUBCASE( case8, edges, roots_rt );
    STACKIFY_INVALID_SUBCASE( case8, edges_v_v, roots_rt );
    STACKIFY_INVALID_SUBCASE( case9, edges, roots_rt );
    STACKIFY_INVALID_SUBCASE( case9, edges_v_v, roots_rt );
    STACKIFY_COMPILE_INVALID_SUBCASE( case10, edges, roots );
    STACKIFY_INVALID_SUBCASE( case10, edges_v_v, roots_rt );
}

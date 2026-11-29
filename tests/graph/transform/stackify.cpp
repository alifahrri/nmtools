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
    template <typename sched_t, typename flags_t, typename ids_t
        , typename starts_t, typename ends_t, typename colors_t>
    bool stackify_hold(const sched_t& schedule, const flags_t& flags
        , const ids_t& ids, const starts_t& starts, const ends_t& ends
        , const colors_t& colors, nm_size_t n, nm_size_t expect_slots)
    {
        if ((nm_size_t)len(schedule) != n) { return false; }
        std::vector<char> seen(n, 0);
        for (nm_size_t i=0; i<n; i++) {
            auto v = (nm_size_t)at(schedule,i);
            if (v >= n || seen[v]) { return false; }
            seen[v] = 1;
        }
        if ((nm_size_t)len(flags) != n) { return false; }
        nm_size_t flagged = 0;
        for (nm_size_t u=0; u<n; u++) {
            auto f = (nm_size_t)at(flags,u);
            if (f > 1) { return false; }
            flagged += f;
        }
        if ((nm_size_t)len(ids) != flagged) { return false; }
        if ((nm_size_t)len(starts) != flagged || (nm_size_t)len(ends) != flagged
            || (nm_size_t)len(colors) != flagged) { return false; }
        for (nm_size_t k=0; k<flagged; k++) {
            auto s = (nm_size_t)at(starts,k), e = (nm_size_t)at(ends,k);
            if (!(s < e) || e > n) { return false; }
            if (k > 0 && !((nm_size_t)at(starts,k-1) < s)) { return false; }
        }
        // ids are exactly the flagged nodes
        {
            std::vector<char> in_ids(n, 0);
            for (nm_size_t k=0; k<flagged; k++) {
                auto id = (nm_size_t)at(ids,k);
                if (id >= n || in_ids[id] || !at(flags,id)) { return false; }
                in_ids[id] = 1;
            }
            for (nm_size_t u=0; u<n; u++) { if (at(flags,u) && !in_ids[u]) { return false; } }
        }
        // legal compact coloring with the reference slot count
        nm_size_t max_color = 0;
        std::vector<char> used(n, 0);
        for (nm_size_t k=0; k<flagged; k++) {
            auto c = (nm_size_t)at(colors,k);
            if (c >= n) { return false; }
            used[c] = 1;
            if (c > max_color) { max_color = c; }
            for (nm_size_t j=0; j<k; j++) {
                auto s0 = (nm_size_t)at(starts,j), e0 = (nm_size_t)at(ends,j);
                auto s1 = (nm_size_t)at(starts,k), e1 = (nm_size_t)at(ends,k);
                auto lo = s0 > s1 ? s0 : s1;
                auto hi = e0 < e1 ? e0 : e1;
                if (lo < hi && at(colors,j) == at(colors,k)) { return false; }
            }
        }
        if (flagged > 0) {
            for (nm_size_t c=0; c<=max_color; c++) { if (!used[c]) { return false; } }
        }
        return flagged == 0 || max_color + 1 == expect_slots;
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
    template <typename ops_t, typename code_t, typename operands_t>
    long long run_program(const ops_t& ops, const code_t& opcodes, const operands_t& operands)
    {
        std::vector<long long> stack, slots((nm_size_t)len(ops), 0);
        auto pop = [&stack](){ auto v = stack.back(); stack.pop_back(); return v; };
        for (nm_size_t i=0; i<(nm_size_t)len(opcodes); i++) {
            auto op = (int)at(opcodes,i);
            auto arg = (nm_size_t)at(operands,i);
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
}

#define STACKIFY_SUBCASE(case_name, ...) \
SUBCASE(#case_name) \
{ \
    NMTOOLS_TESTING_USE_CASE(transform, stackify, case_name); \
    using namespace args; \
    auto result = nmtools::functional::stackify(__VA_ARGS__); \
    REQUIRE( nmtools::has_value(result) ); \
    auto out = nmtools::unwrap(result); \
    NMTOOLS_ASSERT_EQUAL( nmtools::get<0>(out), expect::schedule ); \
    NMTOOLS_ASSERT_EQUAL( nmtools::get<1>(out), expect::flags ); \
    NMTOOLS_ASSERT_EQUAL( nmtools::get<2>(out), expect::ids ); \
    NMTOOLS_ASSERT_EQUAL( nmtools::get<3>(out), expect::starts ); \
    NMTOOLS_ASSERT_EQUAL( nmtools::get<4>(out), expect::ends ); \
    NMTOOLS_ASSERT_EQUAL( nmtools::get<5>(out), expect::colors ); \
    NMTOOLS_ASSERT_EQUAL( nmtools::get<6>(out), expect::opcodes ); \
    NMTOOLS_ASSERT_EQUAL( nmtools::get<7>(out), expect::operands ); \
}

#define CONSTEXPR_STACKIFY_SUBCASE(case_name, ...) \
SUBCASE(#case_name) \
{ \
    NMTOOLS_TESTING_USE_CASE(transform, stackify, case_name); \
    using namespace args; \
    constexpr auto result = nmtools::functional::stackify(__VA_ARGS__); \
    REQUIRE( nmtools::has_value(result) ); \
    constexpr auto out = nmtools::unwrap(result); \
    NMTOOLS_ASSERT_EQUAL( nmtools::get<0>(out), expect::schedule ); \
    NMTOOLS_ASSERT_EQUAL( nmtools::get<1>(out), expect::flags ); \
    NMTOOLS_ASSERT_EQUAL( nmtools::get<2>(out), expect::ids ); \
    NMTOOLS_ASSERT_EQUAL( nmtools::get<3>(out), expect::starts ); \
    NMTOOLS_ASSERT_EQUAL( nmtools::get<4>(out), expect::ends ); \
    NMTOOLS_ASSERT_EQUAL( nmtools::get<5>(out), expect::colors ); \
    NMTOOLS_ASSERT_EQUAL( nmtools::get<6>(out), expect::opcodes ); \
    NMTOOLS_ASSERT_EQUAL( nmtools::get<7>(out), expect::operands ); \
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
    CHECK_MESSAGE( (stackify_hold(get<0>(out), get<1>(out), get<2>(out) \
        , get<3>(out), get<4>(out), get<5>(out), (nm_size_t)n \
        , slots_of(expect::colors))) \
        ,"permutation schedule, flags==ids set, half-open intervals, legal compact coloring with the reference slot count" ); \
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
    CHECK_MESSAGE( (run_program(expect::ops, get<6>(out), get<7>(out)) \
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

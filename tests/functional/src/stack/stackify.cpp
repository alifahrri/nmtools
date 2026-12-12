#include "nmtools/core/computational_graph.hpp"
#include "nmtools/core/transform/stackify.hpp"
#include "nmtools/array/ufuncs/add.hpp"
#include "nmtools/array/ufuncs/multiply.hpp"
#include "nmtools/array/ufuncs/sqrt.hpp"
#include "nmtools/array/random.hpp"
#include "nmtools/context/default.hpp"
#include "nmtools/testing/doctest.hpp"

namespace nm = nmtools;
namespace fn = nmtools::functional;
namespace view = nmtools::view;
namespace stack = nmtools::stack;

using namespace nmtools::literals;
using nmtools_array, nmtools_tuple, nmtools::unwrap;

TEST_CASE("stackify(case1)" * doctest::test_suite("transform"))
{
    auto gen = nm::random_engine();
    auto dtype = nm::float32;

    auto lhs_shape = array{3,4};
    auto rhs_shape = array{4};

    auto lhs = nm::random(lhs_shape,dtype,gen);
    auto rhs = nm::random(rhs_shape,dtype,gen);

    auto res = view::add(lhs,rhs);

    auto graph = fn::get_computational_graph(res);
    constexpr auto graph_v = nm::to_value_v<decltype(unwrap(graph))>;

    [[maybe_unused]]
    auto program = fn::stackify(graph_v);
    using program_t = decltype(unwrap(program));

    CHECK( nm::has_value(program) );
    CHECK( (nm::is_program_v<program_t> && !nm::is_tuple_v<program_t>) );
    CHECK_MESSAGE( true, stack::disassemble(unwrap(program)) );
}

TEST_CASE("stackify(case2)" * doctest::test_suite("transform"))
{
    auto gen = nm::random_engine();
    auto dtype = nm::float32;

    auto lhs_shape = array{3,4};
    auto rhs_shape = array{4};

    auto lhs = nm::random(lhs_shape,dtype,gen);
    auto rhs = nm::random(rhs_shape,dtype,gen);

    auto res = view::add(lhs,rhs);

    auto graph = unwrap(fn::get_computational_graph(res));

    [[maybe_unused]]
    auto program = fn::stackify(graph);
    using program_t = decltype(unwrap(program));

    CHECK( nm::has_value(program) );
    // doctest decomposes assertions itself , so && inside one CHECK is
    // forbidden -- one CHECK per condition
    CHECK( nm::is_program_v<program_t> );
    CHECK( nm::is_tuple_v<program_t> );
    CHECK_MESSAGE( true, stack::disassemble(unwrap(program)) );

    // roundtrip : feed the graph's own buffers back through the program
    // and compare against the view the graph was built from
    auto inputs = fn::graph_buffers(graph);
    auto out = stack::apply(unwrap(program), inputs);
    static_assert( nm::len_v<decltype(out)> == 1 );
    auto got = nm::get<0>(out);

    NMTOOLS_STATIC_CHECK_TRAIT( nmtools::meta::is_view, decltype(got) );
    NMTOOLS_ASSERT_CLOSE( got, res );
}

TEST_CASE("stackify(case3)" * doctest::test_suite("transform"))
{
    // (lhs + rhs) * scale : two compute nodes over three buffers
    auto gen = nm::random_engine();
    auto dtype = nm::float32;

    auto lhs_shape = array{3,4};
    auto rhs_shape = array{4};
    auto scale_shape = array{3,4};

    auto lhs = nm::random(lhs_shape,dtype,gen);
    auto rhs = nm::random(rhs_shape,dtype,gen);
    auto scale = nm::random(scale_shape,dtype,gen);

    auto res = view::multiply(view::add(lhs,rhs),scale);

    auto graph = unwrap(fn::get_computational_graph(res));

    [[maybe_unused]]
    auto program = fn::stackify(graph);
    using program_t = decltype(unwrap(program));

    CHECK( nm::has_value(program) );
    CHECK( nm::is_program_v<program_t> );
    CHECK( nm::is_tuple_v<program_t> );
    CHECK_MESSAGE( true, stack::disassemble(unwrap(program)) );

    auto inputs = fn::graph_buffers(graph);
    auto out = stack::apply(unwrap(program), inputs);
    static_assert( nm::len_v<decltype(out)> == 1 );
    auto got = nm::get<0>(out);

    NMTOOLS_ASSERT_CLOSE( got, res );
}

TEST_CASE("stackify(case4)" * doctest::test_suite("transform"))
{
    // broadcast on both sides : {3,1} + {1,4} -> {3,4}
    auto gen = nm::random_engine();
    auto dtype = nm::float32;

    auto lhs_shape = array{3,1};
    auto rhs_shape = array{1,4};

    auto lhs = nm::random(lhs_shape,dtype,gen);
    auto rhs = nm::random(rhs_shape,dtype,gen);

    auto res = view::add(lhs,rhs);

    auto graph = unwrap(fn::get_computational_graph(res));

    [[maybe_unused]]
    auto program = fn::stackify(graph);
    using program_t = decltype(unwrap(program));

    CHECK( nm::has_value(program) );
    CHECK( nm::is_program_v<program_t> );
    CHECK( nm::is_tuple_v<program_t> );
    CHECK_MESSAGE( true, stack::disassemble(unwrap(program)) );

    auto inputs = fn::graph_buffers(graph);
    auto out = stack::apply(unwrap(program), inputs);
    static_assert( nm::len_v<decltype(out)> == 1 );
    auto got = nm::get<0>(out);

    NMTOOLS_ASSERT_CLOSE( got, res );
}

TEST_CASE("stackify(case5)" * doctest::test_suite("transform"))
{
    // unary functor : a single buffer through sqrt
    auto gen = nm::random_engine();
    auto dtype = nm::float32;

    auto lhs_shape = array{3,4};

    auto lhs = nm::random(lhs_shape,dtype,gen);

    auto res = view::sqrt(lhs);

    auto graph = unwrap(fn::get_computational_graph(res));

    [[maybe_unused]]
    auto program = fn::stackify(graph);
    using program_t = decltype(unwrap(program));

    CHECK( nm::has_value(program) );
    CHECK( nm::is_program_v<program_t> );
    CHECK( nm::is_tuple_v<program_t> );
    CHECK_MESSAGE( true, stack::disassemble(unwrap(program)) );

    auto inputs = fn::graph_buffers(graph);
    auto out = stack::apply(unwrap(program), inputs);
    static_assert( nm::len_v<decltype(out)> == 1 );
    auto got = nm::get<0>(out);

    NMTOOLS_ASSERT_CLOSE( got, res );
}

TEST_CASE("stackify(case6)" * doctest::test_suite("transform"))
{
    // buffer reuse : lhs feeds two add nodes , so the program loads it
    // twice from the same inputs slot
    auto gen = nm::random_engine();
    auto dtype = nm::float32;

    auto lhs_shape = array{3,4};
    auto rhs_shape = array{4};

    auto lhs = nm::random(lhs_shape,dtype,gen);
    auto rhs = nm::random(rhs_shape,dtype,gen);

    auto res = view::add(view::add(lhs,rhs),lhs);

    auto graph = unwrap(fn::get_computational_graph(res));

    [[maybe_unused]]
    auto program = fn::stackify(graph);
    using program_t = decltype(unwrap(program));

    CHECK( nm::has_value(program) );
    CHECK( nm::is_program_v<program_t> );
    CHECK( nm::is_tuple_v<program_t> );
    CHECK_MESSAGE( true, stack::disassemble(unwrap(program)) );

    // structural contract : buffer reuse must emit explicit loads , not
    // node-applies -- three buffer nodes ( lhs , rhs , lhs again ) = three
    // LOADs . the applies count the broadcast_ufunc adds plus one
    // indexing() broadcast wrapper per operand ( 6 OPs ) ; under the old
    // OP-only design the loads were indistinguishable from those applies
    constexpr auto n_load = nm::meta::template_reduce<nm::len_v<program_t>>([](auto init, auto index){
        constexpr auto I = decltype(index)::value;
        using op_i = nm::remove_cvref_t<nm::at_t<program_t,I>>;
        return init + (op_i::code == stack::op_code::LOAD ? 1 : 0);
    }, 0);
    constexpr auto n_op = nm::meta::template_reduce<nm::len_v<program_t>>([](auto init, auto index){
        constexpr auto I = decltype(index)::value;
        using op_i = nm::remove_cvref_t<nm::at_t<program_t,I>>;
        return init + (op_i::code == stack::op_code::OP ? 1 : 0);
    }, 0);
    MESSAGE("instruction mix n_load=" << n_load << " n_op=" << n_op);
    CHECK( n_load == 3 ); // every buffer push is an explicit LOAD
    CHECK( n_op   == 6 ); // two adds + four broadcast wrappers

    auto inputs = fn::graph_buffers(graph);
    auto out = stack::apply(unwrap(program), inputs);
    static_assert( nm::len_v<decltype(out)> == 1 );
    auto got = nm::get<0>(out);

    NMTOOLS_ASSERT_CLOSE( got, res );
}
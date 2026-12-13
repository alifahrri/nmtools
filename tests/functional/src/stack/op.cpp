#include "nmtools/core/stack.hpp"
#include "nmtools/testing/doctest.hpp"
#include "nmtools/array/ufuncs/add.hpp"
#include "nmtools/array/ufuncs/multiply.hpp"
#include "nmtools/array/ufuncs/subtract.hpp"
#include "nmtools/context/default.hpp"

using namespace nmtools::literals;
namespace nm = nmtools;
namespace fn = nmtools::functional;
namespace stack = nmtools::stack;

namespace {
    // fwd_operand stores ndarrays on the stack as const pointers while
    // views and scalars stay by value ; fetch an element and normalize
    // pointer elements back to their value for comparison
    template <typename stack_t, typename index_t>
    constexpr decltype(auto) stack_at(const stack_t& stack, index_t index)
    {
        auto&& elem = nm::at(stack,index);
        if constexpr (nm::is_pointer_v<nm::remove_cvref_t<decltype(elem)>>) {
            return *elem;
        } else {
            return decltype(elem)(elem);
        }
    }
} // anonymous namespace

TEST_CASE("op(case1)" * doctest::test_suite("stack::op"))
{
    auto stack = nmtools_tuple{};
    auto slots = nmtools_tuple{};

    auto a = nmtools_array{1,2,3,4};
    auto b = nmtools_array{5,6,7,8};

    using a_t = decltype(a);
    using b_t = decltype(b);
    auto inputs = nmtools_tuple<const a_t&,const b_t&>{a,b};

    auto op1 = stack::load_t<nm::ct<0>>{};
    static_assert( nm::is_constant_instruction_v<decltype(op1)> );
    static_assert( nm::is_instruction_v<decltype(op1)> );

    auto [stack1,slots1,inputs1] = op1(stack,slots,inputs);

    CHECK( nm::len(stack1) == 1 );
    CHECK( nm::len(slots1) == 0 );

    auto op2 = stack::load_t<nm::ct<1>>{};
    static_assert( nm::is_constant_instruction_v<decltype(op2)> );

    auto [stack2,slots2,inputs2] = op2(stack1,slots1,inputs1);

    CHECK( nm::len(stack2) == 2 );
    CHECK( nm::len(slots2) == 0 );
    // arrays reach the stack as const pointers through fwd_operand ;
    // stack_at dereferences them back for comparison
    NMTOOLS_ASSERT_EQUAL( (stack_at(stack2,0_ct)), a );
    NMTOOLS_ASSERT_EQUAL( (stack_at(stack2,1_ct)), b );

    auto op3 = stack::op_t{fn::add,2_ct};
    static_assert( nm::is_constant_instruction_v<decltype(op3)> );

    auto [stack3,slots3,inputs3] = op3(stack2,slots2,inputs2);
    
    CHECK( nm::len(stack3) == 1 );
    CHECK( nm::len(slots3) == 0 );

    auto expected = nmtools::add(a,b);
    NMTOOLS_ASSERT_EQUAL( (stack_at(stack3,0_ct)), expected );

    auto program = nmtools_tuple{op1,op2,op3};
    auto [stack4,slots4,inputs4] = nm::template_reduce<nm::len_v<decltype(program)>>([&](auto init, auto i){
        auto op = nm::at(program,i);
        return op(init);
    }, nmtools_tuple{nmtools_tuple{},nmtools_tuple{},inputs});

    CHECK( nm::len(stack4) == 1 );
    CHECK( nm::len(slots4) == 0 );

    NMTOOLS_ASSERT_EQUAL( (stack_at(stack4,0_ct)), expected );
}
TEST_CASE("op(case2)" * doctest::test_suite("stack::op"))
{
    auto stack = nmtools_tuple{};
    auto slots = nmtools_tuple{};

    // shapes : a is [3,4] , b is [4] -> multiply broadcasts b over rows
    auto a = nmtools_array{
        nmtools_array{1,2,3,4},
        nmtools_array{5,6,7,8},
        nmtools_array{9,10,11,12}
    };
    auto b = nmtools_array{2,3,4,5};

    using a_t = decltype(a);
    using b_t = decltype(b);
    auto inputs = nmtools_tuple<const a_t&,const b_t&>{a,b};

    auto op1 = stack::load_t<nm::ct<0>>{};
    auto op2 = stack::load_t<nm::ct<1>>{};
    auto op3 = stack::op_t{fn::multiply,2_ct};

    static_assert( nm::is_constant_instruction_v<decltype(op1)> );
    static_assert( nm::is_constant_instruction_v<decltype(op2)> );
    static_assert( nm::is_constant_instruction_v<decltype(op3)> );

    auto [stack1,slots1,inputs1] = op1(stack,slots,inputs);
    auto [stack2,slots2,inputs2] = op2(stack1,slots1,inputs1);
    auto [stack3,slots3,inputs3] = op3(stack2,slots2,inputs2);

    CHECK( nm::len(stack3) == 1 );
    CHECK( nm::len(slots3) == 0 );

    auto expected = nmtools::multiply(a,b);
    NMTOOLS_ASSERT_EQUAL( (stack_at(stack3,0_ct)), expected );

    // same result through the program form
    auto program = nmtools_tuple{op1,op2,op3};
    auto [stack4,slots4,inputs4] = nm::template_reduce<nm::len_v<decltype(program)>>([&](auto init, auto i){
        auto op = nm::at(program,i);
        return op(init);
    }, nmtools_tuple{nmtools_tuple{},nmtools_tuple{},inputs});

    CHECK( nm::len(stack4) == 1 );
    CHECK( nm::len(slots4) == 0 );

    NMTOOLS_ASSERT_EQUAL( (stack_at(stack4,0_ct)), expected );
}

TEST_CASE("op(case3)" * doctest::test_suite("stack::op"))
{
    // SWAP alone : length preserved , top two exchanged
    auto stack = nmtools_tuple{};
    auto slots = nmtools_tuple{};

    auto a = nmtools_array{1,2,3,4};
    auto b = nmtools_array{5,6,7,8};

    using a_t = decltype(a);
    using b_t = decltype(b);
    auto inputs = nmtools_tuple<const a_t&,const b_t&>{a,b};

    auto op1 = stack::load_t<nm::ct<0>>{};
    auto op2 = stack::load_t<nm::ct<1>>{};
    auto op3 = stack::swap; // shuffles are standalone state transformers

    static_assert( nm::is_constant_instruction_v<decltype(op1)> );
    static_assert( nm::is_constant_instruction_v<decltype(op2)> );
    static_assert( nm::is_constant_instruction_v<decltype(op3)> );

    auto [stack1,slots1,inputs1] = op1(stack,slots,inputs);
    auto [stack2,slots2,inputs2] = op2(stack1,slots1,inputs1);
    auto [stack3,slots3,inputs3] = op3(stack2,slots2,inputs2);

    CHECK( nm::len(stack3) == 2 );
    CHECK( nm::len(slots3) == 0 );
    NMTOOLS_ASSERT_EQUAL( (stack_at(stack3,0_ct)), b );
    NMTOOLS_ASSERT_EQUAL( (stack_at(stack3,1_ct)), a );
}

TEST_CASE("op(case4)" * doctest::test_suite("stack::op"))
{
    // SWAP under a live value , then a non-commutative functor :
    // load x a b ; swap ; subtract computes second - top = b - a ,
    // leaving x untouched below . without the swap it would be a - b
    auto x = nmtools_array{100,200,300,400};
    auto a = nmtools_array{1,2,3,4};
    auto b = nmtools_array{5,6,7,8};

    using x_t = decltype(x);
    using a_t = decltype(a);
    using b_t = decltype(b);
    auto inputs = nmtools_tuple<const x_t&,const a_t&,const b_t&>{x,a,b};

    auto op1 = stack::load_t<nm::ct<0>>{};
    auto op2 = stack::load_t<nm::ct<1>>{};
    auto op3 = stack::load_t<nm::ct<2>>{};
    auto op4 = stack::swap;
    auto op5 = stack::op_t{fn::subtract,2_ct};

    static_assert( nm::is_constant_instruction_v<decltype(op1)> );
    static_assert( nm::is_constant_instruction_v<decltype(op2)> );
    static_assert( nm::is_constant_instruction_v<decltype(op3)> );
    static_assert( nm::is_constant_instruction_v<decltype(op4)> );
    static_assert( nm::is_constant_instruction_v<decltype(op5)> );

    auto program = nmtools_tuple{op1,op2,op3,op4,op5};
    auto [stack_v,slots_v,inputs_v] = nm::template_reduce<nm::len_v<decltype(program)>>([&](auto init, auto i){
        auto op = nm::at(program,i);
        return op(init);
    }, nmtools_tuple{nmtools_tuple{},nmtools_tuple{},inputs});

    CHECK( nm::len(stack_v) == 2 );
    CHECK( nm::len(slots_v) == 0 );

    NMTOOLS_ASSERT_EQUAL( (stack_at(stack_v,0_ct)), x );
    auto expected = nmtools::subtract(b,a); // [4,4,4,4]
    NMTOOLS_ASSERT_EQUAL( (stack_at(stack_v,1_ct)), expected );
}

TEST_CASE("op(case5)" * doctest::test_suite("stack::op"))
{
    // STORE appends slot 0 , GET copies it back ; GET does not consume
    auto stack = nmtools_tuple{};
    auto slots = nmtools_tuple{};

    auto a = nmtools_array{1,2,3,4};
    using a_t = decltype(a);
    auto inputs = nmtools_tuple<const a_t&>{a};

    auto op1 = stack::load_t<nm::ct<0>>{};
    auto st0 = stack::store_t{0_ct};
    auto gt0 = stack::get_t{0_ct};

    static_assert( nm::is_constant_instruction_v<decltype(op1)> );
    static_assert( nm::is_constant_instruction_v<decltype(st0)> );
    static_assert( nm::is_constant_instruction_v<decltype(gt0)> );

    auto [stack1,slots1,inputs1] = op1(stack,slots,inputs);
    auto [stack2,slots2,inputs2] = st0(stack1,slots1,inputs1);

    CHECK( nm::len(stack2) == 0 );
    CHECK( nm::len(slots2) == 1 );

    auto [stack3,slots3,inputs3] = gt0(stack2,slots2,inputs2);

    CHECK( nm::len(stack3) == 1 );
    CHECK( nm::len(slots3) == 1 ); // GET leaves the slot in place
    NMTOOLS_ASSERT_EQUAL( (stack_at(stack3,0_ct)), a );

    // a second GET yields another independent copy
    auto [stack4,slots4,inputs4] = gt0(stack3,slots3,inputs3);
    CHECK( nm::len(stack4) == 2 );
    NMTOOLS_ASSERT_EQUAL( (stack_at(stack4,0_ct)), a );
    NMTOOLS_ASSERT_EQUAL( (stack_at(stack4,1_ct)), a );
}

TEST_CASE("op(case6)" * doctest::test_suite("stack::op"))
{
    // the spill diamond : t = a + b is stored to slot 0 , reloaded under c
    // and subtracted , exactly the shape emit_stack produces for c - (a+b) ;
    // the trailing STORE 0 overwrites the existing slot instead of growing
    auto x = nmtools_array{1,2,3,4};
    auto y = nmtools_array{5,6,7,8};
    auto z = nmtools_array{30,40,50,60};

    using x_t = decltype(x);
    using y_t = decltype(y);
    using z_t = decltype(z);
    auto inputs = nmtools_tuple<const x_t&,const y_t&,const z_t&>{x,y,z};

    auto program = nmtools_tuple{
        stack::load_t<nm::ct<0>>{} ,  // load x
        stack::load_t<nm::ct<1>>{} ,  // load y
        stack::op_t{fn::add,2_ct} ,            // t = x + y
        stack::store_t{0_ct} ,                 // spill t
        stack::load_t<nm::ct<2>>{} ,  // load z
        stack::get_t{0_ct} ,                   // reload t
        stack::op_t{fn::subtract,2_ct} ,       // z - t
        stack::store_t{0_ct}                   // overwrite slot 0
    };
    static_assert( nm::is_program_v<decltype(program)> );
    auto [stack_v,slots_v,inputs_v] = nm::template_reduce<nm::len_v<decltype(program)>>([&](auto init, auto i){
        auto op = nm::at(program,i);
        static_assert( nm::is_constant_instruction_v<decltype(op)> );
        return op(init);
    }, nmtools_tuple{nmtools_tuple{},nmtools_tuple{},inputs});

    CHECK( nm::len(stack_v) == 0 );
    CHECK( nm::len(slots_v) == 1 ); // overwritten , not appended

    auto expected = nmtools::subtract(z, nmtools::add(x,y));
    NMTOOLS_ASSERT_EQUAL( (stack_at(slots_v,0_ct)), expected );
}

TEST_CASE("op(case7)" * doctest::test_suite("stack::op"))
{
    // TEE is write-through : the value survives on the stack and lands in
    // the slot ; here it spills (a) while a feeds the subtraction directly
    auto a = nmtools_array{1,2,3,4};
    auto b = nmtools_array{5,6,7,8};

    using a_t = decltype(a);
    using b_t = decltype(b);
    auto inputs = nmtools_tuple<const a_t&,const b_t&>{a,b};

    auto program = nmtools_tuple{
        stack::load_t<nm::ct<0>>{} ,  // load a
        stack::tee_t{0_ct} ,                   // slot 0 = a ; a stays on stack
        stack::load_t<nm::ct<1>>{} ,  // load b
        stack::op_t{fn::subtract,2_ct}         // a - b (second-from-top minus top)
    };
    static_assert( nm::is_program_v<decltype(program)> );
    auto [stack_v,slots_v,inputs_v] = nm::template_reduce<nm::len_v<decltype(program)>>([&](auto init, auto i){
        auto op = nm::at(program,i);
        return op(init);
    }, nmtools_tuple{nmtools_tuple{},nmtools_tuple{},inputs});

    CHECK( nm::len(stack_v) == 1 );
    CHECK( nm::len(slots_v) == 1 );

    NMTOOLS_ASSERT_EQUAL( (stack_at(stack_v,0_ct)), nmtools::subtract(a,b) );
    NMTOOLS_ASSERT_EQUAL( (stack_at(slots_v,0_ct)), a );

    // the stored copy is still reloadable afterwards
    auto [stack2,slots2,inputs2] = stack::get_t{0_ct}(stack_v,slots_v,inputs_v);
    CHECK( nm::len(stack2) == 2 );
    NMTOOLS_ASSERT_EQUAL( (stack_at(stack2,1_ct)), a );
}

TEST_CASE("op(case8)" * doctest::test_suite("stack::op"))
{
    // mnemonic disassembly of a program tuple covering every op kind
    auto program = nmtools_tuple{
        stack::load_t<nm::ct<0>>{} ,
        stack::load_t<nm::ct<1>>{} ,
        stack::op_t{fn::add,2_ct} ,
        stack::store_t{0_ct} ,
        stack::load_t<nm::ct<2>>{} ,
        stack::get_t{0_ct} ,
        stack::op_t{fn::subtract,2_ct} ,
        stack::tee_t{1_ct} ,
        stack::swap
    };
    static_assert( nm::is_program_v<decltype(program)> );
    auto str = stack::disassemble(program);
    MESSAGE("\n" << str);
    CHECK( str ==
        "0 LOAD 0\n1 LOAD 1\n2 fmap(broadcast_ufunc(add),2_ct)[{}]\n3 STORE 0\n4 LOAD 2\n5 GET 0\n6 fmap(broadcast_ufunc(subtract),2_ct)[{}]\n7 TEE 1\n8 SWAP\n" );
}

TEST_CASE("op(case9)" * doctest::test_suite("stack::op"))
{
    // runtime form : emit_stack's output is now one instruction stream ,
    // one value per instruction -- here the spill diamond for z - (x + y)
    // with a trailing shuffle . OP operands name graph nodes , so they
    // print as numbers
    auto program = nmtools_list<stack::instruction_t>{
        {stack::op_code::OP , 3} ,
        {stack::op_code::OP , 4} ,
        {stack::op_code::OP , 5} ,
        {stack::op_code::STORE , 0} ,
        {stack::op_code::OP , 6} ,
        {stack::op_code::GET , 0} ,
        {stack::op_code::OP , 7} ,
        {stack::op_code::TEE , 0} ,
        {stack::op_code::SWAP , 0}
    };
    static_assert( nm::is_program_v<decltype(program)> );

    auto str = stack::disassemble(program);
    MESSAGE("\n" << str);
    CHECK( str ==
        "0 OP 3\n"
        "1 OP 4\n"
        "2 OP 5\n"
        "3 STORE 0\n"
        "4 OP 6\n"
        "5 GET 0\n"
        "6 OP 7\n"
        "7 TEE 0\n"
        "8 SWAP\n" );
}

TEST_CASE("op(case10)" * doctest::test_suite("stack::op"))
{
    auto op = stack::swap;

    auto v_op = nm::to_value_v<decltype(op)>;
    
    static_assert( nm::is_instruction_v<decltype(v_op)> );
    CHECK( op == v_op );
    CHECK( v_op.code == stack::op_code::SWAP );
}

TEST_CASE("op(case11)" * doctest::test_suite("stack::op"))
{
    // to_value lowers every typed instruction to its runtime twin : opcode
    // plus operand . the functor of an op_t is dropped ( instruction_t has
    // no room for it ) ; loads keep their own LOAD opcode , so the lowering
    // never collides with applies on OP anymore

    {
        auto op = stack::store_t{0_ct};

        auto v_op = nm::to_value_v<decltype(op)>;

        static_assert( nm::is_instruction_v<decltype(v_op)> );
        // the raw conversion type is const-qualified ; the trait's const
        // specialization must recognize it without an auto binding
        static_assert( nm::is_instruction_v<decltype(nm::to_value_v<decltype(op)>)> );
        CHECK( op == v_op );
        CHECK( v_op.code == stack::op_code::STORE );
        CHECK( v_op.operand == 0 );
    }

    {
        auto op = stack::store_t{3_ct};

        auto v_op = nm::to_value_v<decltype(op)>;

        static_assert( nm::is_instruction_v<decltype(v_op)> );
        CHECK( op == v_op );
        CHECK( v_op.code == stack::op_code::STORE );
        CHECK( v_op.operand == 3 ); // operand survives the lowering
    }

    {
        auto op = stack::get_t{1_ct};

        auto v_op = nm::to_value_v<decltype(op)>;

        static_assert( nm::is_instruction_v<decltype(v_op)> );
        CHECK( op == v_op );
        CHECK( v_op.code == stack::op_code::GET );
        CHECK( v_op.operand == 1 );
    }

    {
        auto op = stack::tee_t{2_ct};

        auto v_op = nm::to_value_v<decltype(op)>;

        static_assert( nm::is_instruction_v<decltype(v_op)> );
        CHECK( op == v_op );
        CHECK( v_op.code == stack::op_code::TEE );
        CHECK( v_op.operand == 2 );
    }

    {
        auto op = stack::op_t{fn::add,5_ct};

        auto v_op = nm::to_value_v<decltype(op)>;

        static_assert( nm::is_instruction_v<decltype(v_op)> );
        CHECK( op == v_op );
        CHECK( v_op.code == stack::op_code::OP ); // functor dropped
        CHECK( v_op.operand == 5 );
    }

    {
        auto op = stack::load_t<nm::ct<4>>{};

        auto v_op = nm::to_value_v<decltype(op)>;

        static_assert( nm::is_instruction_v<decltype(v_op)> );
        CHECK( op == v_op );
        CHECK( v_op.code == stack::op_code::LOAD ); // explicit LOAD , not OP
        CHECK( v_op.operand == 4 );
    }

    // equality is operand-exact : a lowered store to another slot must not
    // compare equal , and neither may a typed op against a runtime
    // instruction carrying a different opcode
    CHECK(!( stack::store_t{1_ct} == nm::to_value_v<stack::store_t<nm::ct<2>>> ));
    CHECK(!( stack::get_t{0_ct} == nm::to_value_v<stack::store_t<nm::ct<0>>> ));
    // ... and an explicit load never equals the apply sharing its operand
    CHECK(!( nm::to_value_v<stack::load_t<nm::ct<4>>> == stack::instruction_t{stack::op_code::OP,4} ));
    CHECK(( nm::to_value_v<stack::load_t<nm::ct<4>>> == stack::instruction_t{stack::op_code::LOAD,4} ));
}

TEST_CASE("op(case12)" * doctest::test_suite("stack::op"))
{
    auto op1 = stack::load_t<nm::ct<0>>{};
    auto op2 = stack::load_t<nm::ct<1>>{};
    auto op3 = stack::op_t{fn::add,2_ct};
    auto program = nmtools_tuple{op1,op2,op3};
    constexpr auto v_program = nm::to_value_v<decltype(program)>;

    static_assert( nm::is_program_v<decltype(v_program)> && !nm::is_tuple_v<decltype(v_program)> );
    nm::template_for<nm::len_v<decltype(program)>>([&](auto i){
        auto op = nm::at(program,i);
        auto v_op = nm::at(v_program,i);
        CHECK( op == v_op );
    });

    // convert back to type
    auto t_program = nm::template_reduce<nm::len(v_program)>([&](auto init, auto i){
        constexpr auto v_op = nm::at(v_program,i);
        if constexpr (v_op.code == stack::op_code::OP) {
            constexpr auto I = decltype(i)::value;
            constexpr auto operand = v_op.operand;
            // for now, re-read fun_t from original program
            using fun_t = typename nm::at_t<decltype(program),I>::fun_type;
            return nm::utility::tuple_append(init,stack::op_t<fun_t,nm::ct<operand>>{});
        } else if constexpr (v_op.code == stack::op_code::LOAD) {
            constexpr auto operand = v_op.operand;
            return nm::utility::tuple_append(init,stack::load_t<nm::ct<operand>>{});
        } else if constexpr (v_op.code == stack::op_code::SWAP) {
            return nm::utility::tuple_append(init,stack::swap);
        }
    }, nmtools_tuple{});
    static_assert( nm::is_program_v<decltype(t_program)> && nm::is_tuple_v<decltype(t_program)> );
    nm::template_for<nm::len_v<decltype(t_program)>>([&](auto i){
        auto op = nm::at(program,i);
        auto t_op = nm::at(t_program,i);
        CHECK( op == t_op );
    });
}

TEST_CASE("op(case13)" * doctest::test_suite("stack::op"))
{
    // to_value on a program covering every op kind : slot ops , shuffles ,
    // applies and loads all lower to their runtime instruction , and the
    // lowered program disassembles like the hand-written runtime stream
    auto program = nmtools_tuple{
        stack::load_t<nm::ct<0>>{} ,   // LOAD 0
        stack::load_t<nm::ct<1>>{} ,   // LOAD 1
        stack::op_t{fn::add,2_ct} ,    // OP 2
        stack::store_t{0_ct} ,         // STORE 0
        stack::get_t{0_ct} ,           // GET 0
        stack::op_t{fn::subtract,2_ct} , // OP 2
        stack::tee_t{1_ct} ,           // TEE 1
        stack::swap                    // SWAP
    };
    constexpr auto v_program = nm::to_value_v<decltype(program)>;

    static_assert( nm::is_program_v<decltype(v_program)> && !nm::is_tuple_v<decltype(v_program)> );
    static_assert( nm::len_v<decltype(v_program)> == nm::len_v<decltype(program)> );

    // pin down one lowered instruction per op kind ; the element-wise
    // equality loop below covers the rest
    {
        constexpr auto v_op = nm::at(v_program,0_ct);
        static_assert( nm::is_instruction_v<nm::remove_cvref_t<decltype(v_op)>> );
        CHECK( v_op.code == stack::op_code::LOAD ); // loads keep LOAD
        CHECK( v_op.operand == 0 );
    }

    {
        constexpr auto v_op = nm::at(v_program,2_ct);
        static_assert( nm::is_instruction_v<nm::remove_cvref_t<decltype(v_op)>> );
        CHECK( v_op.code == stack::op_code::OP );
        CHECK( v_op.operand == 2 );
    }

    {
        constexpr auto v_op = nm::at(v_program,3_ct);
        CHECK( v_op.code == stack::op_code::STORE );
        CHECK( v_op.operand == 0 );
    }

    {
        constexpr auto v_op = nm::at(v_program,4_ct);
        CHECK( v_op.code == stack::op_code::GET );
        CHECK( v_op.operand == 0 );
    }

    {
        constexpr auto v_op = nm::at(v_program,6_ct);
        CHECK( v_op.code == stack::op_code::TEE );
        CHECK( v_op.operand == 1 );
    }

    {
        constexpr auto v_op = nm::at(v_program,7_ct);
        CHECK( v_op.code == stack::op_code::SWAP );
    }

    // every typed instruction equals its lowered twin element-wise
    nm::template_for<nm::len_v<decltype(program)>>([&](auto i){
        auto op = nm::at(program,i);
        auto v_op = nm::at(v_program,i);
        CHECK( op == v_op );
    });

    // the lowered program prints exactly like case9's hand-written stream
    auto str = stack::disassemble(v_program);
    MESSAGE("\n" << str);
    CHECK( str ==
        "0 LOAD 0\n"
        "1 LOAD 1\n"
        "2 OP 2\n"
        "3 STORE 0\n"
        "4 GET 0\n"
        "5 OP 2\n"
        "6 TEE 1\n"
        "7 SWAP\n" );
}

TEST_CASE("op(case14)" * doctest::test_suite("stack::op"))
{
    // full round trip on the spill diamond : value program -> rebuilt
    // typed program -> executed . the rebuilt program must compute the
    // same result as the original typed one ( case6 )
    auto x = nmtools_array{1,2,3,4};
    auto y = nmtools_array{5,6,7,8};
    auto z = nmtools_array{30,40,50,60};

    using x_t = decltype(x);
    using y_t = decltype(y);
    using z_t = decltype(z);
    auto inputs = nmtools_tuple<const x_t&,const y_t&,const z_t&>{x,y,z};

    auto program = nmtools_tuple{
        stack::load_t<nm::ct<0>>{} ,
        stack::load_t<nm::ct<1>>{} ,
        stack::op_t{fn::add,2_ct} ,
        stack::store_t{0_ct} ,
        stack::load_t<nm::ct<2>>{} ,
        stack::get_t{0_ct} ,
        stack::op_t{fn::subtract,2_ct}
    };
    constexpr auto v_program = nm::to_value_v<decltype(program)>;
    static_assert( nm::is_program_v<decltype(v_program)> && !nm::is_tuple_v<decltype(v_program)> );

    // convert back to type , restoring the operand from each lowered value
    auto t_program = nm::template_reduce<nm::len(v_program)>([&](auto init, auto i){
        constexpr auto v_op = nm::at(v_program,i);
        constexpr auto operand = v_op.operand;
        if constexpr (v_op.code == stack::op_code::OP) {
            constexpr auto I = decltype(i)::value;
            using fun_t = typename nm::at_t<decltype(program),I>::fun_type;
            return nm::utility::tuple_append(init,stack::op_t<fun_t,nm::ct<operand>>{});
        } else if constexpr (v_op.code == stack::op_code::STORE) {
            return nm::utility::tuple_append(init,stack::store_t<nm::ct<operand>>{});
        } else if constexpr (v_op.code == stack::op_code::GET) {
            return nm::utility::tuple_append(init,stack::get_t<nm::ct<operand>>{});
        } else if constexpr (v_op.code == stack::op_code::TEE) {
            return nm::utility::tuple_append(init,stack::tee_t<nm::ct<operand>>{});
        } else if constexpr (v_op.code == stack::op_code::LOAD) {
            return nm::utility::tuple_append(init,stack::load_t<nm::ct<operand>>{});
        } else if constexpr (v_op.code == stack::op_code::SWAP) {
            return nm::utility::tuple_append(init,stack::swap);
        }
    }, nmtools_tuple{});
    static_assert( nm::is_program_v<decltype(t_program)> && nm::is_tuple_v<decltype(t_program)> );
    static_assert( nm::len_v<decltype(t_program)> == nm::len_v<decltype(program)> );

    // element-wise equality against the original typed program
    nm::template_for<nm::len_v<decltype(t_program)>>([&](auto i){
        auto op = nm::at(program,i);
        auto t_op = nm::at(t_program,i);
        CHECK( op == t_op );
    });

    // and the rebuilt program still computes : the spill x + y lands in
    // slot 0 , z - (x + y) remains on the stack ( no trailing store )
    auto [stack_v,slots_v,inputs_v] = nm::template_reduce<nm::len_v<decltype(t_program)>>([&](auto init, auto i){
        auto op = nm::at(t_program,i);
        return op(init);
    }, nmtools_tuple{nmtools_tuple{},nmtools_tuple{},inputs});

    CHECK( nm::len(stack_v) == 1 );
    CHECK( nm::len(slots_v) == 1 );

    NMTOOLS_ASSERT_EQUAL( (stack_at(slots_v,0_ct)), nmtools::add(x,y) );

    auto expected = nmtools::subtract(z, nmtools::add(x,y));
    NMTOOLS_ASSERT_EQUAL( (stack_at(stack_v,0_ct)), expected );
}

TEST_CASE("op(case15)" * doctest::test_suite("stack::op"))
{
    // stack::apply runs a typed program from empty stack and slots and
    // hands back the resulting stack -- the test-side application loop as
    // one call ; subtract keeps its argument order : second minus top
    auto a = nmtools_array{1,2,3,4};
    auto b = nmtools_array{5,6,7,8};

    using a_t = decltype(a);
    using b_t = decltype(b);
    auto inputs = nmtools_tuple<const a_t&,const b_t&>{a,b};

    auto program = nmtools_tuple{
        stack::load_t<nm::ct<0>>{} ,   // load a
        stack::load_t<nm::ct<1>>{} ,   // load b
        stack::op_t{fn::subtract,2_ct}         // a - b
    };
    static_assert( nm::is_program_v<decltype(program)> );

    auto stack_v = stack::apply(program,inputs);

    CHECK( nm::len(stack_v) == 1 );
    NMTOOLS_ASSERT_EQUAL( (stack_at(stack_v,0_ct)), nmtools::subtract(a,b) );

    // with a swap before the apply the operands exchange : b - a
    auto swapped_program = nmtools_tuple{
        stack::load_t<nm::ct<0>>{} ,   // load a
        stack::load_t<nm::ct<1>>{} ,   // load b
        stack::swap ,
        stack::op_t{fn::subtract,2_ct}         // b - a
    };
    static_assert( nm::is_program_v<decltype(swapped_program)> );

    auto swapped_stack_v = stack::apply(swapped_program,inputs);

    CHECK( nm::len(swapped_stack_v) == 1 );
    NMTOOLS_ASSERT_EQUAL( (stack_at(swapped_stack_v,0_ct)), nmtools::subtract(b,a) );
}

TEST_CASE("op(case16)" * doctest::test_suite("stack::op"))
{
    // apply on a program that spills : slots live only inside the call ,
    // so the program ends with a GET to leave the result on the returned
    // stack -- z - (x + y) through slot 0
    auto x = nmtools_array{1,2,3,4};
    auto y = nmtools_array{5,6,7,8};
    auto z = nmtools_array{30,40,50,60};

    using x_t = decltype(x);
    using y_t = decltype(y);
    using z_t = decltype(z);
    auto inputs = nmtools_tuple<const x_t&,const y_t&,const z_t&>{x,y,z};

    auto program = nmtools_tuple{
        stack::load_t<nm::ct<0>>{} ,   // load x
        stack::load_t<nm::ct<1>>{} ,   // load y
        stack::op_t{fn::add,2_ct} ,            // t = x + y
        stack::store_t{0_ct} ,                 // spill t
        stack::load_t<nm::ct<2>>{} ,   // load z
        stack::get_t{0_ct} ,                   // reload t
        stack::op_t{fn::subtract,2_ct}         // z - t
    };
    static_assert( nm::is_program_v<decltype(program)> );

    auto stack_v = stack::apply(program,inputs);

    CHECK( nm::len(stack_v) == 1 );

    auto expected = nmtools::subtract(z, nmtools::add(x,y));
    NMTOOLS_ASSERT_EQUAL( (stack_at(stack_v,0_ct)), expected );
}
TEST_CASE("op(case17)" * doctest::test_suite("stack::op"))
{
    // explicit LOAD separates load and apply at the opcode level : the
    // same operand names an input under LOAD and a graph node under OP ,
    // so the two instructions must never share an opcode nor compare
    // equal against each other 's runtime twin
    using add_t = nm::remove_cvref_t<decltype(fn::add)>;

    static_assert( stack::load_t<nm::ct<2>>::code == stack::op_code::LOAD );
    static_assert( stack::op_t<add_t,nm::ct<2>>::code == stack::op_code::OP );
    static_assert( stack::load_t<nm::ct<2>>::code != stack::op_t<add_t,nm::ct<2>>::code );

    // operand-domain predicates : LOAD names an input , nothing else
    static_assert(  stack::takes_input(stack::op_code::LOAD) );
    static_assert( !stack::takes_node (stack::op_code::LOAD) );
    static_assert( !stack::takes_slot (stack::op_code::LOAD) );
    static_assert( !stack::is_shuffle (stack::op_code::LOAD) );
    static_assert(  stack::takes_node (stack::op_code::OP) && !stack::takes_input(stack::op_code::OP) );

    // runtime-twin equality across all four code/operand combinations
    CHECK(( stack::load_t<nm::ct<2>>{} == stack::instruction_t{stack::op_code::LOAD,2} ));
    CHECK(!( stack::load_t<nm::ct<2>>{} == stack::instruction_t{stack::op_code::LOAD,3} ));
    CHECK(!( stack::load_t<nm::ct<2>>{} == stack::instruction_t{stack::op_code::OP ,2} ));
    CHECK(!( stack::load_t<nm::ct<2>>{} == stack::load_t<nm::ct<3>>{} ));

    #ifdef NMTOOLS_HAS_STRING
    CHECK( nmtools_string(stack::mnemonic(stack::op_code::LOAD)) == nmtools_string("LOAD") );
    #endif
}

TEST_CASE("op(case18)" * doctest::test_suite("stack::op"))
{
    // explicit LOAD is decodable by the value -> type encoding without a
    // node table : OP still needs one to recover fun_t ( none_t stub ) ,
    // LOAD lowers straight to load_t
    constexpr auto result = nmtools_array{
        stack::instruction_t{stack::op_code::LOAD,0} ,
        stack::instruction_t{stack::op_code::LOAD,1} ,
        stack::instruction_t{stack::op_code::SWAP ,0}
    };
    constexpr auto encoded = nmtools_encode_program_vtype(result);
    // the macro yields a type-level as_value ; unwrap it to the tuple type
    using program_t = nm::type_t<decltype(encoded)>;

    static_assert( nm::is_program_v<program_t> );
    static_assert( nm::len_v<program_t> == 3 );
    static_assert( nm::is_same_v< nm::at_t<program_t,0>, stack::load_t<nm::ct<0>> > );
    static_assert( nm::is_same_v< nm::at_t<program_t,1>, stack::load_t<nm::ct<1>> > );

    // and an encoded program of default-constructed instructions executes :
    // both buffers reach the stack , then SWAP exchanges them
    auto a = nmtools_array{1,2,3,4};
    auto b = nmtools_array{5,6,7,8};

    using a_t = decltype(a);
    using b_t = decltype(b);
    auto inputs = nmtools_tuple<const a_t&,const b_t&>{a,b};

    constexpr program_t program{};
    auto stack_v = stack::apply(program,inputs);

    CHECK( nm::len(stack_v) == 2 );
    NMTOOLS_ASSERT_EQUAL( (stack_at(stack_v,0_ct)), b );
    NMTOOLS_ASSERT_EQUAL( (stack_at(stack_v,1_ct)), a );
}

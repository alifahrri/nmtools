#ifndef NMTOOLS_CORE_STACK_HPP
#define NMTOOLS_CORE_STACK_HPP

#include "nmtools/meta.hpp"
#include "nmtools/utility.hpp"
#include "nmtools/core/functor.hpp"
#include "nmtools/core/alias.hpp"

// encode a value instruction stream into a tuple of typed instructions :
// one element per instruction , dispatched by opcode . must be expanded
// where `result` is constexpr , as its elements become template
// arguments . OP carries none_t until the caller can supply a functor ;
// shuffles without a typed twin yet pass through unappended
#define nmtools_encode_program_vtype(result) \
nmtools::meta::template_reduce<nmtools::len(result)>([&](auto init, auto index){ \
    using nmtools::at; \
    constexpr auto I = decltype(index)::value; \
    using init_t = nmtools::meta::type_t<decltype(init)>; \
    constexpr auto instruction = at(result,I); \
    if constexpr (instruction.code == nmtools::stack::op_code::OP) { \
        using operand_t = nmtools::meta::ct<instruction.operand>; \
        /* TODO: fill the fun from the node */ \
        using op_t = nmtools::stack::op_t<nmtools::none_t,operand_t>; \
        using type = nmtools::meta::append_type_t<init_t,op_t>; \
        return nmtools::meta::as_value_v<type>; \
    } else if constexpr (instruction.code == nmtools::stack::op_code::SWAP) { \
        using operand_t = nmtools::meta::ct<instruction.operand>; \
        using op_t = nmtools::stack::swap_t<operand_t>; \
        using type = nmtools::meta::append_type_t<init_t,op_t>; \
        return nmtools::meta::as_value_v<type>; \
    } else if constexpr (instruction.code == nmtools::stack::op_code::GET) { \
        using operand_t = nmtools::meta::ct<instruction.operand>; \
        using op_t = nmtools::stack::get_t<operand_t>; \
        using type = nmtools::meta::append_type_t<init_t,op_t>; \
        return nmtools::meta::as_value_v<type>; \
    } else if constexpr (instruction.code == nmtools::stack::op_code::STORE) { \
        using operand_t = nmtools::meta::ct<instruction.operand>; \
        using op_t = nmtools::stack::store_t<operand_t>; \
        using type = nmtools::meta::append_type_t<init_t,op_t>; \
        return nmtools::meta::as_value_v<type>; \
    } else if constexpr (instruction.code == nmtools::stack::op_code::TEE) { \
        using operand_t = nmtools::meta::ct<instruction.operand>; \
        using op_t = nmtools::stack::tee_t<operand_t>; \
        using type = nmtools::meta::append_type_t<init_t,op_t>; \
        return nmtools::meta::as_value_v<type>; \
    } else if constexpr (instruction.code == nmtools::stack::op_code::LOAD) { \
        using operand_t = nmtools::meta::ct<instruction.operand>; \
        using op_t = nmtools::stack::load_t<operand_t>; \
        using type = nmtools::meta::append_type_t<init_t,op_t>; \
        return nmtools::meta::as_value_v<type>; \
    } else { \
        /* DUP/DROP/OVER/ROT : no typed form yet */ \
        return init; \
    } \
}, nmtools::meta::as_value_v<nmtools_tuple<>>)

namespace nmtools::stack
{
    // Instruction dialect for emitted stack programs.
    //
    // A program is a pair of parallel index arrays (opcodes, operands) --
    // the runtime form of an instruction that is either a value-level step
    // or a pure stack shuffle ;
    enum class op_code : int
    {
        // apply node `operand` to its arity values on the stack ;
        // arity 0 nodes (params/constants) push their value
        OP = 0,

        // shuffles ; operand unused (0). SWAP is emitted by the stackifier
        // whenever physical order disagrees with argument order ; DUP/DROP/
        // OVER/ROT complete the Forth-family toolbox and are reserved for
        // future passes (DUP can replace a self-pair spill, DROP discards
        // dead pushes)
        SWAP = 1,
        DUP = 2,
        DROP = 3,
        OVER = 4,
        ROT = 5,

        // slot accesses ; operand = slot number. STORE pops and writes the
        // value into its slot, GET pushes a copy back, TEE is the fused
        // STORE-then-GET of the same slot : write-through, value stays
        GET = 6,
        STORE = 7,
        TEE = 8,

        // load : push a copy of input buffer `operand` onto the stack .
        // distinct from OP whose operand names a graph node : LOAD needs
        // no functor and pops nothing , so the two must never share an
        // opcode ( see also takes_input )
        LOAD = 9
    };

    // OP is the only instruction whose operand names a graph node
    constexpr bool takes_node(op_code o) noexcept
    {
        return o == op_code::OP;
    }

    // GET/STORE/TEE name a stack slot with their operand
    constexpr bool takes_slot(op_code o) noexcept
    {
        return o == op_code::GET || o == op_code::STORE || o == op_code::TEE;
    }

    // LOAD names an input buffer with its operand ( not a node , not a slot )
    constexpr bool takes_input(op_code o) noexcept
    {
        return o == op_code::LOAD;
    }

    // pure shuffles never touch slots or nodes
    constexpr bool is_shuffle(op_code o) noexcept
    {
        return o == op_code::SWAP || o == op_code::DUP || o == op_code::DROP
            || o == op_code::OVER || o == op_code::ROT;
    }

    // TODO: add fun type especially for OP
    struct instruction_t
    {
        op_code code = op_code::OP;
        nm_index_t operand = 0;
    };

    constexpr auto operator==(const instruction_t& lhs, const instruction_t& rhs) noexcept
    {
        return lhs.code == rhs.code && lhs.operand == rhs.operand;
    }

    constexpr auto operator!=(const instruction_t& lhs, const instruction_t& rhs) noexcept
    {
        return !(lhs == rhs);
    }

    namespace detail
    {
        struct typed_instruction_t {};
    }

    // A program is a tuple of state transformers , each callable as
    // (stack, slots, inputs) -> (stack', slots', inputs') or on the packed
    // 3-tuple ; the stack itself is ordered bottom -> top .

    // shuffle : pure stack permutation of the top two values
    template <typename operand_t=ct<0>>
    struct swap_t : detail::typed_instruction_t
    {
        static_assert( operand_t::value == 0 );

        // always ct<0> ; present so every instruction exposes .operand
        operand_t operand = {};

        // opcode identity , shared name with instruction_t::code ; SWAP's
        // operand is always 0 ( static_assert above ) so it carries none
        static constexpr op_code code = op_code::SWAP;

        constexpr swap_t() {}
        constexpr swap_t(operand_t) {}

        template <typename stack_t, typename slots_t, typename inputs_t>
        constexpr auto operator()(const stack_t& stack, const slots_t& slots, const inputs_t& inputs) const noexcept
        {
            constexpr auto LEN = (nm_size_t)len_v<stack_t>;
            static_assert( LEN >= 2
                , "SWAP requires two values on the stack" );
            auto below     = utility::tuple_slice(stack,None,ct_v<LEN-2>);
            auto new_stack = append_operands(append_operands(below
                ,at(stack,ct_v<LEN-1>)),at(stack,ct_v<LEN-2>));
            return nmtools_tuple{new_stack,slots,inputs};
        }

        template <typename tuple_t>
        constexpr auto operator()(const tuple_t& tp) const noexcept
        {
            // assume tp is tuple of len_v 3

            auto [stack,slots,inputs] = tp;
            return (*this)(stack,slots,inputs);
        }

        template <typename other_operand_t>
        constexpr auto operator==([[maybe_unused]] const swap_t<other_operand_t> other) const noexcept
        {
            return operand_t::value == other_operand_t::value;
        }

        constexpr inline auto operator==(const instruction_t& other) const noexcept
        {
            return (other.code == op_code::SWAP) && (other.operand == operand_t::value);
        }
    };

    constexpr inline auto swap = swap_t<> {};

    // spill : pop the top value into slot k
    template <typename operand_t>
    struct store_t : detail::typed_instruction_t
    {
        // TODO: check operand is constant index

        static constexpr op_code code = op_code::STORE;

        operand_t operand = {};

        constexpr store_t() {}
        constexpr store_t(operand_t) {}

        template <typename stack_t, typename slots_t, typename inputs_t>
        constexpr auto operator()(const stack_t& stack, const slots_t& slots, const inputs_t& inputs) const noexcept
        {
            constexpr auto LEN   = (nm_size_t)len_v<stack_t>;
            constexpr auto NSLOT = (nm_size_t)len_v<slots_t>;
            constexpr auto K     = (nm_size_t)operand_t::value;
            static_assert( LEN >= 1
                , "STORE requires a value on the stack" );
            static_assert( K <= NSLOT
                , "STORE slot out of range" );
            auto popped    = at(stack,ct_v<LEN-1>);
            auto new_stack = utility::tuple_slice(stack,None,ct_v<LEN-1>);
            if constexpr (K == NSLOT) {
                auto new_slots = append_operands(slots,popped);
                return nmtools_tuple{new_stack,new_slots,inputs};
            } else {
                auto head = utility::tuple_slice(slots,None,ct_v<K>);
                auto tail = utility::tuple_slice(slots,ct_v<K+1>);
                auto new_slots = meta::template_reduce<(nm_size_t)len_v<decltype(tail)>>(
                    [&](auto init, auto index){
                        constexpr auto I = decltype(index)::value;
                        return append_operands(init,at(tail,ct_v<I>));
                    }
                    ,append_operands(head,popped));
                return nmtools_tuple{new_stack,new_slots,inputs};
            }
        }

        template <typename tuple_t>
        constexpr auto operator()(const tuple_t& tp) const noexcept
        {
            // assume tp is tuple of len_v 3

            auto [stack,slots,inputs] = tp;
            return (*this)(stack,slots,inputs);
        }

        template <typename other_operand_t>
        constexpr auto operator==([[maybe_unused]] const store_t<other_operand_t> other) const noexcept
        {
            return operand_t::value == other_operand_t::value;
        }

        constexpr inline auto operator==(const instruction_t& other) const noexcept
        {
            return (other.code == op_code::STORE) && (other.operand == operand_t::value);
        }
    };

    template <typename operand_t>
    store_t(const operand_t&) -> store_t<operand_t>;

    // reload : push a copy of slot k , leaving the slot in place
    template <typename operand_t>
    struct get_t : detail::typed_instruction_t
    {
        // TODO: check operand is constant index

        static constexpr op_code code = op_code::GET;

        operand_t operand = {};

        constexpr get_t() {}
        constexpr get_t(operand_t) {}

        template <typename stack_t, typename slots_t, typename inputs_t>
        constexpr auto operator()(const stack_t& stack, const slots_t& slots, const inputs_t& inputs) const noexcept
        {
            constexpr auto NSLOT = (nm_size_t)len_v<slots_t>;
            constexpr auto K     = (nm_size_t)operand_t::value;
            static_assert( K < NSLOT
                , "GET slot out of range" );
            auto new_stack = append_operands(stack,at(slots,ct_v<K>));
            return nmtools_tuple{new_stack,slots,inputs};
        }

        template <typename tuple_t>
        constexpr auto operator()(const tuple_t& tp) const noexcept
        {
            // assume tp is tuple of len_v 3

            auto [stack,slots,inputs] = tp;
            return (*this)(stack,slots,inputs);
        }

        template <typename other_operand_t>
        constexpr auto operator==([[maybe_unused]] const get_t<other_operand_t> other) const noexcept
        {
            return operand_t::value == other_operand_t::value;
        }

        constexpr inline auto operator==(const instruction_t& other) const noexcept
        {
            return (other.code == op_code::GET) && (other.operand == operand_t::value);
        }
    };

    template <typename operand_t>
    get_t(const operand_t&) -> get_t<operand_t>;

    // fused spill-and-reload : store slot k followed by get slot k , the
    // write-through form emit_stack uses for spilled roots
    template <typename operand_t>
    struct tee_t : detail::typed_instruction_t
    {
        operand_t operand = {};

        static constexpr op_code code = op_code::TEE;

        constexpr tee_t() {}
        constexpr tee_t(operand_t) {}

        template <typename stack_t, typename slots_t, typename inputs_t>
        constexpr auto operator()(const stack_t& stack, const slots_t& slots, const inputs_t& inputs) const noexcept
        {
            auto [new_stack,new_slots,new_inputs]
                = store_t<operand_t>{operand}(stack,slots,inputs);
            return get_t<operand_t>{operand}(new_stack,new_slots,new_inputs);
        }

        template <typename tuple_t>
        constexpr auto operator()(const tuple_t& tp) const noexcept
        {
            // assume tp is tuple of len_v 3

            auto [stack,slots,inputs] = tp;
            return (*this)(stack,slots,inputs);
        }

        template <typename other_operand_t>
        constexpr auto operator==([[maybe_unused]] const tee_t<other_operand_t> other) const noexcept
        {
            return operand_t::value == other_operand_t::value;
        }

        constexpr inline auto operator==(const instruction_t& other) const noexcept
        {
            return (other.code == op_code::TEE) && (other.operand == operand_t::value);
        }
    };

    template <typename operand_t>
    tee_t(const operand_t&) -> tee_t<operand_t>;

    // load : push a copy of input buffer `operand` , inputs stay intact .
    // the explicit counterpart of OP : same "put a value on the stack"
    // effect , but the operand indexes the input tuple instead of naming
    // a graph node , nothing is popped and no functor is involved .
    template <typename operand_t>
    struct load_t : detail::typed_instruction_t
    {
        // TODO: check operand is constant index

        static constexpr op_code code = op_code::LOAD;

        operand_t operand = {};

        constexpr load_t() {}
        constexpr load_t(operand_t) {}

        template <typename stack_t, typename slots_t, typename inputs_t>
        constexpr auto operator()(const stack_t& stack, const slots_t& slots, const inputs_t& inputs) const noexcept
        {
            constexpr auto NINPUT = (nm_size_t)len_v<inputs_t>;
            constexpr auto K      = (nm_size_t)operand_t::value;
            // inputs hold the buffers to push ; they are pushed as owned
            // values , never as alias views : the state tuple is copied
            // through every reduce step , so any pointer into it ( which
            // is what view::alias stores ) dangles before apply returns
            static_assert( K < NINPUT
                , "LOAD input index out of range" );
            auto new_stack = append_operands(stack, at(inputs,operand));
            return nmtools_tuple{new_stack,slots,inputs};
        }

        template <typename tuple_t>
        constexpr auto operator()(const tuple_t& tp) const noexcept
        {
            // assume tp is tuple of len_v 3

            auto [stack,slots,inputs] = tp;
            return (*this)(stack,slots,inputs);
        }

        template <typename other_operand_t>
        constexpr auto operator==([[maybe_unused]] const load_t<other_operand_t> other) const noexcept
        {
            return operand_t::value == other_operand_t::value;
        }

        constexpr inline auto operator==(const instruction_t& other) const noexcept
        {
            return (other.code == op_code::LOAD) && (other.operand == operand_t::value);
        }
    };

    template <typename operand_t>
    load_t(const operand_t&) -> load_t<operand_t>;

    // apply : pop the functor's arity in values , push the result
    template <typename fun_t, typename operand_t>
    struct op_t : detail::typed_instruction_t
    {
        // TODO: check operand is constant index

        static constexpr op_code code = op_code::OP;

        using fun_type = fun_t;
        using operand_type = operand_t;

        fun_t f = {};
        operand_t operand = {};

        constexpr op_t() {}

        constexpr op_t(const fun_t fun, const operand_t operand)
            : f(fun)
            , operand(operand)
        {}

        template <typename stack_t, typename slots_t, typename inputs_t>
        constexpr auto operator()(const stack_t& stack, const slots_t& slots, const inputs_t& inputs) const noexcept
        {
            static_assert( !is_none_v<fun_t> );
            constexpr auto N   = (nm_size_t)fun_t::arity;
            constexpr auto LEN = (nm_size_t)len_v<stack_t>;
            static_assert( LEN >= N
                , "functor requires its arity in values on the stack" );
            auto operands  = utility::tuple_slice(stack,ct_v<LEN-N>);
            auto rest      = utility::tuple_slice(stack,None,ct_v<LEN-N>);
            // ufunc-style functors report shape errors through an
            // optional ; unwrap keeps every stack element a bare view
            // TODO : propagate failure once the interpreter grows an
            // error channel instead of panicking on unwrap
            auto result = [&](auto&& r){
                if constexpr (is_maybe_v<remove_cvref_t<decltype(r)>>) {
                    return unwrap(r);
                } else {
                    return (r);
                }
            }(functional::apply_function(f,operands));
            // note : no is_view_v assertion here . with owned values on
            // the stack ( see load_t ) a functor may return an eagerly
            // computed value just as well as a lazy view ; both are
            // self-contained and can be pushed back
            auto new_stack = append_operands(rest,result);
            return nmtools_tuple{new_stack,slots,inputs};
        }

        template <typename tuple_t>
        constexpr auto operator()(const tuple_t& tp) const noexcept
        {
            // assume tp is tuple of len_v 3

            auto [stack,slots,inputs] = tp;
            return (*this)(stack,slots,inputs);
        }

        template <typename other_fun_t, typename other_operand_t>
        constexpr auto operator==([[maybe_unused]] const op_t<other_fun_t,other_operand_t> other) const noexcept
        {
            if constexpr (is_same_v<fun_t,other_fun_t>) {
                return operand_t::value == other_operand_t::value;
            } else {
                return false;
            }
        }

        constexpr inline auto operator==(const instruction_t& other) const noexcept
        {
            return (other.code == op_code::OP) && (other.operand == operand_t::value);
        }
    };

    template <typename fun_t, typename operand_t>
    op_t(const fun_t&, const operand_t&) -> op_t<fun_t,operand_t>;

    template <typename program_t, typename inputs_t
        , enable_if_t<is_program_v<program_t> && is_tuple_v<program_t>
            && is_tuple_v<inputs_t>, int> =0>
    constexpr auto apply(const program_t& program, const inputs_t& inputs)
    {
        constexpr auto N = len_v<program_t>;
        auto [new_stack,new_slots,new_inputs] = template_reduce<N>([&](auto init, auto i){
            auto op = at(program,i);
            return op(init);
        }, nmtools_tuple{nmtools_tuple{},nmtools_tuple{},inputs});
        (void)new_slots; (void)new_inputs;
        return new_stack;
    }
}

namespace nmtools::meta
{
    template <typename T>
    struct is_constant_instruction<T,enable_if_t<is_base_of_v<stack::detail::typed_instruction_t,T>>> : true_type {};

    template <>
    struct is_instruction<stack::instruction_t> : true_type {};

    template <typename T>
    struct is_program<T, enable_if_t<has_value_type_v<T> && !is_const_v<T>>>
        : is_instruction<typename T::value_type> {};

    // TODO: consider making is_constant_program
    template <template<typename...>typename tuple, typename...ops_t>
    struct is_program<tuple<ops_t...>,enable_if_t<is_tuple_v<tuple<ops_t...>> && (is_constant_instruction_v<ops_t> && ...)>>
        : meta::true_type {};
} // namespace nmtools::stack

namespace nmtools::meta
{
    template <typename operand_t>
    struct to_value<stack::swap_t<operand_t>>
    {
        static constexpr auto value = stack::instruction_t{stack::op_code::SWAP,operand_t::value};
    };

    template <typename operand_t>
    struct to_value<stack::store_t<operand_t>>
    {
        static constexpr auto value = stack::instruction_t{stack::op_code::STORE,operand_t::value};
    };

    template <typename operand_t>
    struct to_value<stack::get_t<operand_t>>
    {
        static constexpr auto value = stack::instruction_t{stack::op_code::GET,operand_t::value};
    };

    template <typename operand_t>
    struct to_value<stack::tee_t<operand_t>>
    {
        static constexpr auto value = stack::instruction_t{stack::op_code::TEE,operand_t::value};
    };

    template <typename operand_t>
    struct to_value<stack::load_t<operand_t>>
    {
        static constexpr auto value = stack::instruction_t{stack::op_code::LOAD,operand_t::value};
    };

    // TODO: propagate fun_t to the runtime instruction ; LOAD already has
    // its own opcode , so only the apply case stays ambiguous
    template <typename fun_t, typename operand_t>
    struct to_value<stack::op_t<fun_t,operand_t>>
    {
        static constexpr auto value = stack::instruction_t{stack::op_code::OP,operand_t::value};
    };

    template <template<typename...>typename tuple, typename...ops_t>
    struct to_value<
        tuple<ops_t...>, enable_if_t<is_program_v<tuple<ops_t...>> && is_tuple_v<tuple<ops_t...>>>
    > {
        using type = nmtools_array<stack::instruction_t,sizeof...(ops_t)>;
        static constexpr auto value = type{to_value_v<ops_t>...};
    };
}

namespace nmtools::stack
{
#if NMTOOLS_HAS_STRING

    template <typename operand_t>
    auto disassembled(const swap_t<operand_t>&)
    {
        return nmtools_string("SWAP");
    }

    template <typename operand_t>
    auto disassembled(const store_t<operand_t>& op)
    {
        auto str = nmtools_string("STORE ");
        str += utils::to_string(op.operand);
        return str;
    }

    template <typename operand_t>
    auto disassembled(const get_t<operand_t>& op)
    {
        auto str = nmtools_string("GET ");
        str += utils::to_string(op.operand);
        return str;
    }

    template <typename operand_t>
    auto disassembled(const tee_t<operand_t>& op)
    {
        auto str = nmtools_string("TEE ");
        str += utils::to_string(op.operand);
        return str;
    }

    template <typename operand_t>
    auto disassembled(const load_t<operand_t>& op)
    {
        auto str = nmtools_string("LOAD ");
        str += utils::to_string(op.operand);
        return str;
    }

    template <typename fun_t, typename operand_t>
    auto disassembled(const op_t<fun_t,operand_t>& op)
    {
        if constexpr (is_same_v<fun_t,none_t>) {
            // none_t maybe from emit stack without graph attribute
            auto str = nmtools_string("OP ");
            str += utils::to_string(op.operand);
            return str;
        } else {
            return utils::to_string(op.f);
        }
    }

    constexpr const char* mnemonic(op_code o) noexcept
    {
        switch (o) {
            case op_code::OP : return "OP";
            case op_code::SWAP : return "SWAP";
            case op_code::DUP : return "DUP";
            case op_code::DROP : return "DROP";
            case op_code::OVER : return "OVER";
            case op_code::ROT : return "ROT";
            case op_code::GET : return "GET";
            case op_code::STORE : return "STORE";
            case op_code::TEE : return "TEE";
            case op_code::LOAD : return "LOAD";
        }
        return "UNKNOWN";
    }

    inline
    auto disassembled(op_code code, nm_index_t operand)
    {
        auto str = nmtools_string(mnemonic(code));
        if (!is_shuffle(code)) {
            str += " ";
            str += utils::to_string(operand);
        }
        return str;
    }

    template <typename program_t>
    auto disassemble(const program_t& program)
    {
        if constexpr (is_tuple_v<program_t>) {
            return meta::template_reduce<(nm_size_t)len_v<program_t>>(
                [&](auto init, auto index)
                {
                    constexpr auto I = decltype(index)::value;
                    const auto& ins = at(program,ct_v<I>);
                    auto str = init;
                    str += utils::to_string((nm_size_t)I);
                    str += " ";
                    #if 0
                    if constexpr (is_constant_instruction_v<remove_cvref_t<decltype(ins)>>) {
                        str += disassembled(ins.code,ins.operand);
                    } else {
                        str += disassembled(ins);
                    }
                    #else
                    str += disassembled(ins);
                    #endif
                    str += "\n";
                    return str;
                }
                ,nmtools_string(""));
        } else {
            auto str = nmtools_string("");
            for (nm_size_t i = 0; i < (nm_size_t)len(program); i++) {
                const auto& ins = at(program,i);
                str += utils::to_string(i);
                str += " ";
                str += disassembled(ins.code,ins.operand);
                str += "\n";
            }
            return str;
        }
    }

#endif // NMTOOLS_HAS_STRING
}

#endif // NMTOOLS_CORE_STACK_HPP

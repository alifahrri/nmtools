#ifndef NMTOOLS_CORE_TRANSFORM_EMIT_STACK_HPP
#define NMTOOLS_CORE_TRANSFORM_EMIT_STACK_HPP

#include "nmtools/meta.hpp"
#include "nmtools/utility.hpp"
#include "nmtools/core/stack.hpp"
#include "nmtools/index/index_of.hpp"

namespace nmtools::functional
{
    struct emit_stack_t {};

    // Op-agnostic stack bytecode emission over the dialect in core/stack.hpp
    template <typename edges_t, typename schedule_t
        , typename ids_t, typename colors_t, typename roots_t>
    constexpr auto emit_stack([[maybe_unused]] const edges_t& edges
        , [[maybe_unused]] const schedule_t& schedule
        , [[maybe_unused]] const ids_t& ids
        , [[maybe_unused]] const colors_t& colors
        , [[maybe_unused]] const roots_t& roots
    ) {
        using result_t = resolve_optype_t<emit_stack_t,edges_t,schedule_t
            ,ids_t,colors_t,roots_t>;
        using namespace literals;

        if constexpr (is_fail_v<result_t>) {
            return result_t {};
        } else if constexpr (is_constant_adjacency_list_v<edges_t>
            && is_constant_index_array_v<schedule_t>
            && is_constant_index_array_v<ids_t>
            && is_constant_index_array_v<colors_t>
            && is_constant_index_array_v<roots_t>
        ) {
            return result_t {};
        } else {
            using return_t = nmtools_maybe<result_t>;
            auto result = result_t {};

            decltype(auto) m_edges = [&](){
                if constexpr (is_constant_adjacency_list_v<edges_t>) {
                    return to_value_v<edges_t>;
                } else {
                    return (edges);
                }
            }();
            decltype(auto) m_schedule = [&](){
                if constexpr (is_constant_index_array_v<schedule_t>) {
                    return to_value_v<schedule_t>;
                } else {
                    return (schedule);
                }
            }();
            decltype(auto) m_ids = [&](){
                if constexpr (is_constant_index_array_v<ids_t>) {
                    return to_value_v<ids_t>;
                } else {
                    return (ids);
                }
            }();
            [[maybe_unused]]
            decltype(auto) m_colors = [&](){
                if constexpr (is_constant_index_array_v<colors_t>) {
                    return to_value_v<colors_t>;
                } else {
                    return (colors);
                }
            }();
            decltype(auto) m_roots = [&](){
                if constexpr (is_constant_index_array_v<roots_t>) {
                    return to_value_v<roots_t>;
                } else {
                    return (roots);
                }
            }();

            auto n = len(edges);

            for (const auto& r : m_roots) {
                if ((nm_size_t)r >= (nm_size_t)n) {
                    return return_t{meta::Nothing};
                }
            }
            for (const auto& id : m_ids) {
                if ((nm_size_t)id >= (nm_size_t)n) {
                    return return_t{meta::Nothing};
                }
            }
            for (const auto& s : m_schedule) {
                if ((nm_size_t)s >= (nm_size_t)n) {
                    return return_t{meta::Nothing};
                }
            }

            using opcodes_t  = at_t<result_t,0>;
            using operands_t = at_t<result_t,1>;

            auto opcodes  = opcodes_t{};
            auto operands = operands_t{};

            for (const auto& s : m_schedule) {
                auto ops = at(m_edges,s);
                if ((nm_size_t)len(ops) == 0) {
                    auto op = stack::op_code::OP;
                    opcodes.push_back((nm_index_t)op);
                    operands.push_back(s);
                } else if ((nm_size_t)len(ops) == (nm_size_t)1) {
                    // check if operand in spilled / slots
                    auto slot_idx = index::index_of(m_ids,at(ops,0));
                    if (has_value(slot_idx)) {
                        auto op = stack::op_code::GET;
                        opcodes.push_back((nm_index_t)op);
                        operands.push_back(at(m_colors,unwrap(slot_idx)));
                    }
                    auto op = stack::op_code::OP;
                    opcodes.push_back((nm_index_t)op);
                    operands.push_back(s);
                } else {
                    // TODO: make sure binary
                    auto lhs_slot_idx = index::index_of(m_ids,at(ops,0));
                    auto rhs_slot_idx = index::index_of(m_ids,at(ops,1));
                    if (has_value(lhs_slot_idx) && has_value(rhs_slot_idx)) {
                        auto op = stack::op_code::GET;
                        opcodes.push_back((nm_index_t)op);
                        operands.push_back(at(m_colors,unwrap(lhs_slot_idx)));
                        opcodes.push_back((nm_index_t)op);
                        operands.push_back(at(m_colors,unwrap(rhs_slot_idx)));
                    } else if (has_value(lhs_slot_idx)) {
                        opcodes.push_back((nm_index_t)stack::op_code::GET);
                        operands.push_back(at(m_colors,unwrap(lhs_slot_idx)));
                        opcodes.push_back((nm_index_t)stack::op_code::SWAP);
                        operands.push_back(0);
                    } else if (has_value(rhs_slot_idx)) {
                        opcodes.push_back((nm_index_t)stack::op_code::GET);
                        operands.push_back(at(m_colors,unwrap(rhs_slot_idx)));
                    } else if ((nm_size_t)unwrap(index::index_of(m_schedule, at(ops,1)))
                            < (nm_size_t)unwrap(index::index_of(m_schedule, at(ops,0)))
                    ) {
                        // rhs scheduled first -> lhs sits on top ; restore argument order
                        opcodes.push_back((nm_index_t)stack::op_code::SWAP);
                        operands.push_back(0);
                    }
                    auto op = stack::op_code::OP;
                    opcodes.push_back((nm_index_t)op);
                    operands.push_back(s);
                }
                auto slot_idx = index::index_of(m_ids,s);
                if (has_value(slot_idx)) {
                    auto op = stack::op_code::STORE;
                    opcodes.push_back((nm_index_t)op);
                    operands.push_back(at(m_colors,unwrap(slot_idx)));
                }
            }

            for (const auto& r : m_roots) {
                auto slot_idx = index::index_of(m_ids,r);
                if (has_value(slot_idx)) {
                    auto op = stack::op_code::GET;
                    opcodes.push_back((nm_index_t)op);
                    operands.push_back(at(m_colors,unwrap(slot_idx)));
                }
            }

            auto& final_opcodes  = nmtools::get<0>(result);
            auto& final_operands = nmtools::get<1>(result);

            for (nm_size_t i=0; i<(nm_size_t)opcodes.size(); i++) {
                auto opcode  = at(opcodes,i);
                auto operand = at(operands,i);

                if (i<(nm_size_t)opcodes.size()-1) {
                    auto next_opcode  = at(opcodes,i+1);
                    auto next_operand = at(operands,i+1);

                    if ((opcode == (nm_index_t)stack::op_code::STORE)
                        && (next_opcode == (nm_index_t)stack::op_code::GET)
                        && (operand == next_operand)
                    ) {
                        final_opcodes.push_back((nm_index_t)stack::op_code::TEE);
                        final_operands.push_back(operand);
                        i++;
                        continue;
                    }
                }

                final_opcodes.push_back(opcode);
                final_operands.push_back(operand);
            }

            return return_t {result};
        }
    } // emit_stack
} // namespace nmtools::functional

namespace nmtools::meta
{
    namespace error
    {
        template <typename...>
        struct EMIT_STACK_UNSUPPORTED : detail::fail_t {};
        template <typename...>
        struct EMIT_STACK_INVALID : detail::fail_t {};
    }

    template <typename edges_t, typename schedule_t
        , typename ids_t, typename colors_t, typename roots_t>
    struct resolve_optype<
        void, functional::emit_stack_t, edges_t, schedule_t
        , ids_t, colors_t, roots_t
    > {
        static constexpr auto vtype = [](){
            if constexpr (!is_adjacency_list_v<edges_t>
                || !is_index_array_v<schedule_t>
                || !is_index_array_v<ids_t>
                || !is_index_array_v<colors_t>
                || !is_index_array_v<roots_t>
            ) {
                using type = error::EMIT_STACK_UNSUPPORTED<edges_t,schedule_t
                    ,ids_t,colors_t,roots_t>;
                return as_value_v<type>;
            } else if constexpr (is_constant_adjacency_list_v<edges_t>
                && is_constant_index_array_v<schedule_t>
                && is_constant_index_array_v<ids_t>
                && is_constant_index_array_v<colors_t>
                && is_constant_index_array_v<roots_t>
            ) {
                constexpr auto m_edges = [](){
                    if constexpr (is_tuple_v<edges_t> && (len_v<edges_t> == 0)) {
                        return nmtools_array<nmtools_static_vector<nm_index_t,0>,0>{};
                    } else {
                        return to_value_v<edges_t>;
                    }
                }();
                constexpr auto m_schedule = [](){
                    if constexpr (is_tuple_v<schedule_t> && (len_v<schedule_t> == 0)) {
                        return nmtools_array<nm_index_t,0>{};
                    } else {
                        return to_value_v<schedule_t>;
                    }
                }();
                constexpr auto m_ids = [](){
                    if constexpr (is_tuple_v<ids_t> && (len_v<ids_t> == 0)) {
                        return nmtools_array<nm_index_t,0>{};
                    } else {
                        return to_value_v<ids_t>;
                    }
                }();
                constexpr auto m_colors = [](){
                    if constexpr (is_tuple_v<colors_t> && (len_v<colors_t> == 0)) {
                        return nmtools_array<nm_index_t,0>{};
                    } else {
                        return to_value_v<colors_t>;
                    }
                }();
                constexpr auto m_roots = [](){
                    if constexpr (is_tuple_v<roots_t> && (len_v<roots_t> == 0)) {
                        return nmtools_array<nm_index_t,0>{};
                    } else {
                        return to_value_v<roots_t>;
                    }
                }();

                constexpr auto m_result = functional::emit_stack(m_edges
                    , m_schedule, m_ids, m_colors, m_roots);

                if constexpr (!has_value(m_result)) {
                    using type = error::EMIT_STACK_INVALID<edges_t,schedule_t
                        ,ids_t,colors_t,roots_t>;
                    return as_value_v<type>;
                } else {
                    constexpr auto result = unwrap(m_result);
                    using nmtools::get, nmtools::len, nmtools::at;
                    constexpr auto enc_opcodes = template_reduce<len(get<0>(result))>(
                        [&](auto init, auto index){
                            constexpr auto I = decltype(index)::value;
                            using init_t = type_t<decltype(init)>;
                            using type = append_type_t<init_t,ct<at(get<0>(result),I)>>;
                            return as_value_v<type>;
                        }, as_value_v<nmtools_tuple<>>);
                    constexpr auto enc_operands = template_reduce<len(get<1>(result))>(
                        [&](auto init, auto index){
                            constexpr auto I = decltype(index)::value;
                            using init_t = type_t<decltype(init)>;
                            using type = append_type_t<init_t,ct<at(get<1>(result),I)>>;
                            return as_value_v<type>;
                        }, as_value_v<nmtools_tuple<>>);
                    using type = nmtools_tuple<
                        type_t<decltype(enc_opcodes)>
                        ,type_t<decltype(enc_operands)>
                    >;
                    return as_value_v<type>;
                }
            } else {
                constexpr auto NUM_NODES = len_v<edges_t>;
                if constexpr (NUM_NODES >= 0) {
                    // a node emits at most 4 instructions plus one trailing
                    // root GET each, so 5n bounds the fused program
                    using prog_t = nmtools_static_vector<nm_index_t,NUM_NODES * 5>;
                    using type = nmtools_tuple<prog_t,prog_t>;
                    return as_value_v<type>;
                } else {
                    using prog_t = nmtools_list<nm_index_t>;
                    using type = nmtools_tuple<prog_t,prog_t>;
                    return as_value_v<type>;
                }
            }
        }();
        using type = type_t<decltype(vtype)>;
    }; // functional::emit_stack_t
} // namespace nmtools::meta

#endif // NMTOOLS_CORE_TRANSFORM_EMIT_STACK_HPP

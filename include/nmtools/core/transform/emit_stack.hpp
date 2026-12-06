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
        if constexpr (is_maybe_v<edges_t>
            || is_maybe_v<schedule_t>
            || is_maybe_v<ids_t>
            || is_maybe_v<colors_t>
            || is_maybe_v<roots_t>
        ) {
            using result_t = decltype(emit_stack(unwrap(edges),unwrap(schedule),unwrap(ids),unwrap(colors),unwrap(roots)));
            using return_t = conditional_t<is_maybe_v<result_t>,result_t,nmtools_maybe<result_t>>;
            return (has_value(edges) && has_value(schedule) && has_value(ids) && has_value(colors) && has_value(roots)
                ? return_t{emit_stack(unwrap(edges),unwrap(schedule),unwrap(ids),unwrap(colors),unwrap(roots))}
                : return_t{meta::Nothing}
            );
        } else {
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
                // should be constant program
                // none should be filled by the caller whenever applicable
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

                using program_t = remove_cvref_t<result_t>;
                using ins_t = stack::instruction_t;

                auto program = program_t{};

                for (const auto& s : m_schedule) {
                    auto ops = at(m_edges,s);
                    if ((nm_size_t)len(ops) == 0) {
                        program.push_back(ins_t{stack::op_code::OP,(nm_index_t)s});
                    } else if ((nm_size_t)len(ops) == (nm_size_t)1) {
                        // check if operand in spilled / slots
                        auto slot_idx = index::index_of(m_ids,at(ops,0));
                        if (has_value(slot_idx)) {
                            program.push_back(ins_t{stack::op_code::GET
                                ,(nm_index_t)at(m_colors,unwrap(slot_idx))});
                        }
                        program.push_back(ins_t{stack::op_code::OP,(nm_index_t)s});
                    } else {
                        // TODO: make sure binary
                        auto lhs_slot_idx = index::index_of(m_ids,at(ops,0));
                        auto rhs_slot_idx = index::index_of(m_ids,at(ops,1));
                        if (has_value(lhs_slot_idx) && has_value(rhs_slot_idx)) {
                            program.push_back(ins_t{stack::op_code::GET
                                ,(nm_index_t)at(m_colors,unwrap(lhs_slot_idx))});
                            program.push_back(ins_t{stack::op_code::GET
                                ,(nm_index_t)at(m_colors,unwrap(rhs_slot_idx))});
                        } else if (has_value(lhs_slot_idx)) {
                            program.push_back(ins_t{stack::op_code::GET
                                ,(nm_index_t)at(m_colors,unwrap(lhs_slot_idx))});
                            program.push_back(ins_t{stack::op_code::SWAP,0});
                        } else if (has_value(rhs_slot_idx)) {
                            program.push_back(ins_t{stack::op_code::GET
                                ,(nm_index_t)at(m_colors,unwrap(rhs_slot_idx))});
                        } else if ((nm_size_t)unwrap(index::index_of(m_schedule, at(ops,1)))
                                < (nm_size_t)unwrap(index::index_of(m_schedule, at(ops,0)))
                        ) {
                            // rhs scheduled first -> lhs sits on top ; restore argument order
                            program.push_back(ins_t{stack::op_code::SWAP,0});
                        }
                        program.push_back(ins_t{stack::op_code::OP,(nm_index_t)s});
                    }
                    auto slot_idx = index::index_of(m_ids,s);
                    if (has_value(slot_idx)) {
                        program.push_back(ins_t{stack::op_code::STORE
                            ,(nm_index_t)at(m_colors,unwrap(slot_idx))});
                    }
                }

                for (const auto& r : m_roots) {
                    auto slot_idx = index::index_of(m_ids,r);
                    if (has_value(slot_idx)) {
                        program.push_back(ins_t{stack::op_code::GET
                            ,(nm_index_t)at(m_colors,unwrap(slot_idx))});
                    }
                }

                auto& final_program = result;

                for (nm_size_t i=0; i<(nm_size_t)program.size(); i++) {
                    auto ins = at(program,i);

                    if (i<(nm_size_t)program.size()-1) {
                        auto next = at(program,i+1);

                        if ((ins.code == stack::op_code::STORE)
                            && (next.code == stack::op_code::GET)
                            && (ins.operand == next.operand)
                        ) {
                            final_program.push_back(ins_t{stack::op_code::TEE
                                ,(nm_index_t)ins.operand});
                            i++;
                            continue;
                        }
                    }

                    final_program.push_back(ins);
                }

                return return_t {result};
            }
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
                    return nmtools_encode_program_vtype(result);
                }
            } else {
                constexpr auto NUM_NODES = len_v<edges_t>;
                if constexpr (NUM_NODES >= 0) {
                    // a node emits at most 4 instructions plus one trailing
                    // root GET each, so 5n bounds the fused program
                    using prog_t = nmtools_static_vector<stack::instruction_t,NUM_NODES * 5>;
                    return as_value_v<prog_t>;
                } else {
                    using prog_t = nmtools_list<stack::instruction_t>;
                    return as_value_v<prog_t>;
                }
            }
        }();
        using type = type_t<decltype(vtype)>;
    }; // functional::emit_stack_t
} // namespace nmtools::meta

#endif // NMTOOLS_CORE_TRANSFORM_EMIT_STACK_HPP

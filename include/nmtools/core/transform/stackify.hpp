#ifndef NMTOOLS_CORE_TRANSFORM_STACKIFY_HPP
#define NMTOOLS_CORE_TRANSFORM_STACKIFY_HPP

#include "nmtools/meta.hpp"
#include "nmtools/utility.hpp"
#include "nmtools/core/stack.hpp"
#include "nmtools/core/transform/weights.hpp"
#include "nmtools/core/transform/schedule.hpp"
#include "nmtools/core/transform/spilled.hpp"
#include "nmtools/core/transform/live_intervals.hpp"
#include "nmtools/core/transform/emit_stack.hpp"
#include "nmtools/core/node.hpp"
#include "nmtools/network/digraph.hpp"
#include "nmtools/network/reverse.hpp"
#include "nmtools/network/interval_graph.hpp"
#include "nmtools/network/greedy_color.hpp"

namespace nmtools::functional
{
    struct stackify_t {};

    // The whole stackifier pipeline as one call : Sethi-Ullman weights, a
    // heaviest-first postorder schedule, spill detection, live intervals,
    // their interval graph, a DSATUR slot coloring, and (via emit_stack)
    // op-agnostic stack bytecode with STORE/GET fusion
    template <typename edges_t, typename roots_t>
    constexpr auto stackify([[maybe_unused]] const edges_t& edges
        , [[maybe_unused]] const roots_t& roots
    ) {
        if constexpr (is_maybe_v<remove_cvref_t<edges_t>>
            || is_maybe_v<remove_cvref_t<roots_t>>
        ) {
            using result_t = decltype(stackify(unwrap(edges), unwrap(roots)));
            using return_t = conditional_t<is_maybe_v<result_t>
                ,result_t,nmtools_maybe<result_t>>;
            return (has_value(edges) && has_value(roots))
                ? return_t{stackify(unwrap(edges), unwrap(roots))}
                : return_t{meta::Nothing};
        } else {
            using result_t = resolve_optype_t<stackify_t,edges_t,roots_t>;

            if constexpr (is_fail_v<result_t>) {
                return result_t {};
            } else if constexpr (is_constant_adjacency_list_v<edges_t>
                && is_constant_index_array_v<roots_t>
            ) {
                // TODO: assert result is typed instrcution
                return result_t {};
            } else {
                using return_t = nmtools_maybe<result_t>;

                decltype(auto) m_edges = [&](){
                    if constexpr (is_constant_adjacency_list_v<edges_t>) {
                        return to_value_v<edges_t>;
                    } else {
                        return (edges);
                    }
                }();
                decltype(auto) m_roots = [&](){
                    if constexpr (is_constant_index_array_v<roots_t>) {
                        return to_value_v<roots_t>;
                    } else {
                        return (roots);
                    }
                }();

                using m_edges_t = remove_cvref_t<decltype(m_edges)>;

                auto n = len(m_edges);

                // validate up front
                for (nm_size_t v=0; v<(nm_size_t)n; v++) {
                    auto const& row = at(m_edges,v);
                    if ((nm_size_t)len(row) > 2) {
                        return return_t{meta::Nothing};
                    }
                    for (const auto& o : row) {
                        if ((nm_size_t)o >= (nm_size_t)n) {
                            return return_t{meta::Nothing};
                        }
                    }
                }
                for (const auto& r : m_roots) {
                    if ((nm_size_t)r >= (nm_size_t)n) {
                        return return_t{meta::Nothing};
                    }
                }

                auto w = functional::weights(m_edges);
                auto sch_m = functional::schedule(m_edges, w, m_roots);
                if (!has_value(sch_m)) {
                    return return_t{meta::Nothing};
                }
                auto sch = unwrap(sch_m);

                auto fwd_vtype = [](){
                    constexpr auto N = len_v<m_edges_t>;
                    if constexpr (N >= 0) {
                        using rows_t = nmtools_static_vector<nm_index_t,(nm_size_t)N * 2>;
                        return as_value_v<nmtools_array<rows_t,(nm_size_t)N>>;
                    } else {
                        using rows_t = nmtools_list<nm_index_t>;
                        return as_value_v<nmtools_list<rows_t>>;
                    }
                }();
                using fwd_t = type_t<decltype(fwd_vtype)>;
                auto fwd = fwd_t {};
                if constexpr (is_resizable_v<fwd_t>) {
                    fwd.resize(n);
                }
                for (nm_size_t v=0; v<(nm_size_t)n; v++) {
                    for (const auto& o : at(m_edges,v)) {
                        at(fwd,(nm_size_t)o).push_back(v);
                    }
                }

                // pos : inverse of sch ; nodes missing from sch keep the
                // sentinel n, which live_intervals' permutation check turns
                // into the documented dead-node Nothing
                auto pos_vtype = [](){
                    constexpr auto N = len_v<m_edges_t>;
                    if constexpr (N >= 0) {
                        return as_value_v<nmtools_array<nm_index_t,(nm_size_t)N>>;
                    } else {
                        return as_value_v<nmtools_list<nm_index_t>>;
                    }
                }();
                using pos_t = type_t<decltype(pos_vtype)>;
                auto pos = pos_t {};
                if constexpr (is_resizable_v<pos_t>) {
                    pos.resize(n);
                }
                for (nm_size_t i=0; i<(nm_size_t)n; i++) {
                    at(pos,i) = (nm_index_t)n;
                }
                for (nm_size_t i=0; i<(nm_size_t)len(sch); i++) {
                    at(pos,(nm_size_t)at(sch,i)) = (nm_index_t)i;
                }

                auto flg = functional::spilled(fwd, m_roots);

                auto li_m = functional::live_intervals(fwd, pos, flg, m_roots);
                if (!has_value(li_m)) {
                    return return_t{meta::Nothing}; // dead node among others
                }
                auto li = unwrap(li_m);

                auto ig    = network::interval_graph(nmtools::get<1>(li), nmtools::get<2>(li));
                auto color = network::greedy_color(ig);
                auto prog  = functional::emit_stack(m_edges, sch, nmtools::get<0>(li), color, m_roots);

                return return_t {prog};
            }
        }
    } // stackify
} // namespace nmtools::functional

namespace nmtools::meta
{
    namespace error
    {
        template <typename...>
        struct STACKIFY_UNSUPPORTED : detail::fail_t {};
        template <typename...>
        struct STACKIFY_INVALID : detail::fail_t {};
    }

    template <typename edges_t, typename roots_t>
    struct resolve_optype<
        void, functional::stackify_t, edges_t, roots_t
    > {
        static constexpr auto vtype = [](){
            if constexpr (!is_adjacency_list_v<edges_t>
                || !is_index_array_v<roots_t>
            ) {
                using type = error::STACKIFY_UNSUPPORTED<edges_t,roots_t>;
                return as_value_v<type>;
            #if 1
            } else if constexpr (is_constant_adjacency_list_v<edges_t>
                && is_constant_index_array_v<roots_t>
            ) {
                constexpr auto m_edges = [](){
                    if constexpr (is_tuple_v<edges_t> && (len_v<edges_t> == 0)) {
                        return nmtools_array<nmtools_static_vector<nm_index_t,0>,0>{};
                    } else {
                        return to_value_v<edges_t>;
                    }
                }();
                constexpr auto m_roots = [](){
                    if constexpr (is_tuple_v<roots_t> && (len_v<roots_t> == 0)) {
                        return nmtools_array<nm_index_t,0>{};
                    } else {
                        return to_value_v<roots_t>;
                    }
                }();

                constexpr auto m_result = functional::stackify(m_edges, m_roots);

                if constexpr (!has_value(m_result)) {
                    using type = error::STACKIFY_INVALID<edges_t,roots_t>;
                    return as_value_v<type>;
                } else {
                    constexpr auto result = unwrap(m_result);
                    // the inner call ran the pipeline at compile time and
                    // reports a value stream ; encode it into the type so
                    // the value boundary can carry the program ( a plain
                    // result_t{} would ship an empty stream )
                    return nmtools_encode_program_vtype(result);
                }
            #endif
            } else {
                constexpr auto NUM_NODES = len_v<edges_t>;

                if constexpr (NUM_NODES >= 0) {
                    // schedule/ids/starts/ends/colors are bounded by n ;
                    // flags are exactly n ; a node emits at most 4
                    // instructions (GET GET/SWAP OP STORE) plus one trailing
                    // root GET each, so 5n bounds the fused program too
                    using prog_t = nmtools_static_vector<stack::instruction_t,NUM_NODES * 5>;
                    return as_value_v<prog_t>;
                } else {
                    using prog_t = nmtools_list<stack::instruction_t>;
                    return as_value_v<prog_t>;
                }
            }
        }();
        using type = type_t<decltype(vtype)>;
    }; // functional::stackify_t
} // namespace nmtools::meta

namespace nmtools::meta
{
    // TODO: move to meta/...hpp
    // specific tag for type resolver to tell the caller, usually call another function, to use auto
    // instead of forcing the resolver to spelling the type
    struct auto_infer_t {};
}

namespace nmtools
{
    using meta::auto_infer_t;
}

namespace nmtools::functional
{
    template <typename adjacency_list_t
        , typename node_ids_t
        , typename node_attributes_t
        , typename edge_attributes_t
        , typename multi_t>
    constexpr auto stackify(const network::base_digraph_t<adjacency_list_t,node_ids_t,node_attributes_t,edge_attributes_t,multi_t>& digraph)
    {
        using digraph_t = network::base_digraph_t<adjacency_list_t,node_ids_t,node_attributes_t,edge_attributes_t,multi_t>;
        using result_t  = resolve_optype_t<stackify_t,digraph_t>;

        if constexpr (is_same_v<result_t,auto_infer_t>) {
            const auto& fwd = digraph.adjacency_list;
            const auto n = (nm_size_t)len(fwd);

            // transpose
            auto edges_m = network::reverse(fwd);

            auto roots_vtype = [](){
                constexpr auto MAX_NODES = max_len_v<adjacency_list_t>;
                if constexpr (MAX_NODES >= 0) {
                    using type = nmtools_static_vector<nm_index_t,MAX_NODES>;
                    return as_value_v<type>;
                } else {
                    // TODO: use small vector
                    using type = nmtools_list<nm_index_t>;
                    return as_value_v<type>;
                }
            }();
            using roots_t = type_t<decltype(roots_vtype)>;

            // graphs with several outputs get several roots
            auto roots = roots_t{};
            if constexpr (is_tuple_v<remove_cvref_t<decltype(fwd)>>) {
                template_for<len_v<remove_cvref_t<decltype(fwd)>>>([&](auto i){
                    constexpr auto I = decltype(i)::value;
                    if ((nm_size_t)len(get<I>(fwd)) == 0) {
                        roots.push_back((nm_index_t)I);
                    }
                });
            } else {
                for (nm_size_t v=0; v<n; v++) {
                    if ((nm_size_t)len(at(fwd,v)) == 0) {
                        roots.push_back((nm_index_t)v);
                    }
                }
            }

            return stackify(edges_m,roots);
        } else if constexpr (is_program_v<result_t>
            && is_tuple_v<result_t>
            && is_tuple_v<node_attributes_t>
        ) {
            constexpr auto N = len_v<result_t>;
            return template_reduce<N>([&](auto init, auto index){
                constexpr auto I = decltype(index)::value;
                using type_i = at_t<result_t,I>;
                if constexpr (is_specialization_v<type_i,stack::op_t>) {
                    using operand_t = typename type_i::operand_type;
                    auto node = at(digraph.node_attributes,operand_t{});
                    if constexpr (is_buffer_node_v<decltype(node)>) {
                        return utility::tuple_append(init,stack::op_t{stack::tag::load_t{},operand_t{}});
                    } else {
                        return utility::tuple_append(init,stack::op_t{node.functor,operand_t{}});
                    }
                } else {
                    return utility::tuple_append(init,type_i{});
                }
            }, nmtools_tuple{});
        } else {
            return result_t{};
        }
    }
} // namespace nmtools::functional

namespace nmtools::meta
{
    template <typename adjacency_list_t
        , typename node_ids_t
        , typename node_attributes_t
        , typename edge_attributes_t
        , typename multi_t>
    struct resolve_optype<
        void, functional::stackify_t, network::base_digraph_t<adjacency_list_t,node_ids_t,node_attributes_t,edge_attributes_t,multi_t>
    > {
        static constexpr auto vtype = [](){
            if constexpr (!is_adjacency_list_v<adjacency_list_t>
                || !(is_index_array_v<node_ids_t> || is_none_v<node_ids_t>)
            ) {
                using type = error::STACKIFY_UNSUPPORTED<network::base_digraph_t<adjacency_list_t,node_ids_t,node_attributes_t,edge_attributes_t,multi_t>>;
                return as_value_v<type>;
            } else if constexpr (is_constant_adjacency_list_v<adjacency_list_t>
                && (is_constant_index_array_v<node_ids_t> || is_none_v<node_ids_t>)
                // TODO: check attributes is tuple or none
            ) {
                using network_t = network::base_digraph_t<adjacency_list_t,node_ids_t,node_attributes_t,edge_attributes_t,multi_t>;
                constexpr auto digraph  = to_value_v<network_t>;
                constexpr auto m_result = functional::stackify(digraph);
                if constexpr (has_value(m_result)) {
                    constexpr auto result = unwrap(m_result);
                    using nmtools::get, nmtools::len, nmtools::at;
                    return nmtools_encode_program_vtype(result);
                } else {
                    using type = error::STACKIFY_INVALID<network_t>;
                    return as_value_v<type>;
                }
            } else {
                using type = auto_infer_t;
                return as_value_v<type>;
            }
        }();
        using type = type_t<decltype(vtype)>;
    };
}

#endif // NMTOOLS_CORE_TRANSFORM_STACKIFY_HPP

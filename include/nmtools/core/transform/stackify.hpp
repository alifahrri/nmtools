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
        using result_t = resolve_optype_t<stackify_t,edges_t,roots_t>;

        if constexpr (is_fail_v<result_t>) {
            return result_t {};
        } else if constexpr (is_constant_adjacency_list_v<edges_t>
            && is_constant_index_array_v<roots_t>
        ) {
            // all inputs constant : the ladder already folded the result
            // into a tuple of eight constant index arrays (or rejected it),
            // not a maybe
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

            // validate up front : operands and roots in range, arity <= 2
            // (the emit dialect is binary ; weights/schedule would accept
            // more, emit_stack would silently ignore the extra operands)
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

            auto w_m = functional::weights(m_edges);
            if (!has_value(w_m)) {
                return return_t{meta::Nothing}; // cycle or bad operand
            }
            auto w = unwrap(w_m);

            auto sch_m = functional::schedule(m_edges, w, m_roots);
            if (!has_value(sch_m)) {
                return return_t{meta::Nothing};
            }
            auto sch = unwrap(sch_m);

            // fwd : transpose of m_edges with multiplicity (a*a counts
            // twice) ; a value has at most 2n consumer occurrences once
            // arity is capped, which bounds each fixed row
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

            auto flg_m = functional::spilled(fwd, m_roots);
            if (!has_value(flg_m)) {
                return return_t{meta::Nothing};
            }
            auto flg = unwrap(flg_m);

            auto li_m = functional::live_intervals(fwd, pos, flg, m_roots);
            if (!has_value(li_m)) {
                return return_t{meta::Nothing}; // dead node among others
            }
            auto li = unwrap(li_m);

            auto ig_m = network::interval_graph(nmtools::get<1>(li), nmtools::get<2>(li));
            if (!has_value(ig_m)) {
                return return_t{meta::Nothing};
            }
            auto ig = unwrap(ig_m);

            auto col_m = network::greedy_color(ig);
            if (!has_value(col_m)) {
                return return_t{meta::Nothing};
            }
            auto col = unwrap(col_m);

            // the interval members carry capacity n but only len(ids)
            // intervals ; greedy_color padded to n colours, and its pick
            // rule (saturation, degree, lowest index) provably colours the
            // isolated padding last, so the first len(ids) entries are the
            // real DSATUR colours
            auto prog_m = functional::emit_stack(m_edges, sch
                , nmtools::get<0>(li), col, m_roots);
            if (!has_value(prog_m)) {
                return return_t{meta::Nothing};
            }
            auto prog = unwrap(prog_m);

            // splice stage outputs into result_t ; containers may differ
            // in kind (array / static_vector / list) between stages, so
            // copy element-wise with an explicit count
            auto fill = [](auto& dst, auto const& src, nm_size_t count){
                using dst_t = remove_cvref_t<decltype(dst)>;
                using e_t = remove_cvref_t<decltype(at(dst,(nm_size_t)0))>;
                if constexpr (is_resizable_v<dst_t>) {
                    dst.resize(0);
                    for (nm_size_t i=0; i<count; i++) {
                        dst.push_back((e_t)at(src,i));
                    }
                } else {
                    for (nm_size_t i=0; i<count; i++) {
                        at(dst,i) = (e_t)at(src,i);
                    }
                }
            };

            auto k = (nm_size_t)len(nmtools::get<0>(li));

            auto result = result_t {};
            fill(nmtools::get<0>(result), sch, (nm_size_t)len(sch));
            fill(nmtools::get<1>(result), flg, (nm_size_t)n);
            fill(nmtools::get<2>(result), nmtools::get<0>(li), k);
            fill(nmtools::get<3>(result), nmtools::get<1>(li), k);
            fill(nmtools::get<4>(result), nmtools::get<2>(li), k);
            fill(nmtools::get<5>(result), col, k);
            fill(nmtools::get<6>(result), nmtools::get<0>(prog), (nm_size_t)len(nmtools::get<0>(prog)));
            fill(nmtools::get<7>(result), nmtools::get<1>(prog), (nm_size_t)len(nmtools::get<1>(prog)));
            return return_t {result};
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
                    using nmtools::get;
                    using nmtools::len;
                    using nmtools::at;
                    // six constant index arrays ; each row must be read
                    // through the constexpr variable directly -- lambda
                    // parameters are never constant expressions
                    constexpr auto enc_sched = template_reduce<len(get<0>(result))>(
                        [&](auto init, auto index){
                            constexpr auto I = decltype(index)::value;
                            using init_t = type_t<decltype(init)>;
                            using type = append_type_t<init_t,ct<at(get<0>(result),I)>>;
                            return as_value_v<type>;
                        }, as_value_v<nmtools_tuple<>>);
                    constexpr auto enc_flags = template_reduce<len(get<1>(result))>(
                        [&](auto init, auto index){
                            constexpr auto I = decltype(index)::value;
                            using init_t = type_t<decltype(init)>;
                            using type = append_type_t<init_t,ct<at(get<1>(result),I)>>;
                            return as_value_v<type>;
                        }, as_value_v<nmtools_tuple<>>);
                    constexpr auto enc_ids = template_reduce<len(get<2>(result))>(
                        [&](auto init, auto index){
                            constexpr auto I = decltype(index)::value;
                            using init_t = type_t<decltype(init)>;
                            using type = append_type_t<init_t,ct<at(get<2>(result),I)>>;
                            return as_value_v<type>;
                        }, as_value_v<nmtools_tuple<>>);
                    constexpr auto enc_starts = template_reduce<len(get<3>(result))>(
                        [&](auto init, auto index){
                            constexpr auto I = decltype(index)::value;
                            using init_t = type_t<decltype(init)>;
                            using type = append_type_t<init_t,ct<at(get<3>(result),I)>>;
                            return as_value_v<type>;
                        }, as_value_v<nmtools_tuple<>>);
                    constexpr auto enc_ends = template_reduce<len(get<4>(result))>(
                        [&](auto init, auto index){
                            constexpr auto I = decltype(index)::value;
                            using init_t = type_t<decltype(init)>;
                            using type = append_type_t<init_t,ct<at(get<4>(result),I)>>;
                            return as_value_v<type>;
                        }, as_value_v<nmtools_tuple<>>);
                    constexpr auto enc_colors = template_reduce<len(get<5>(result))>(
                        [&](auto init, auto index){
                            constexpr auto I = decltype(index)::value;
                            using init_t = type_t<decltype(init)>;
                            using type = append_type_t<init_t,ct<at(get<5>(result),I)>>;
                            return as_value_v<type>;
                        }, as_value_v<nmtools_tuple<>>);
                    constexpr auto enc_opcodes = template_reduce<len(get<6>(result))>(
                        [&](auto init, auto index){
                            constexpr auto I = decltype(index)::value;
                            using init_t = type_t<decltype(init)>;
                            using type = append_type_t<init_t,ct<at(get<6>(result),I)>>;
                            return as_value_v<type>;
                        }, as_value_v<nmtools_tuple<>>);
                    constexpr auto enc_operands = template_reduce<len(get<7>(result))>(
                        [&](auto init, auto index){
                            constexpr auto I = decltype(index)::value;
                            using init_t = type_t<decltype(init)>;
                            using type = append_type_t<init_t,ct<at(get<7>(result),I)>>;
                            return as_value_v<type>;
                        }, as_value_v<nmtools_tuple<>>);
                    using type = nmtools_tuple<
                        type_t<decltype(enc_sched)>
                        ,type_t<decltype(enc_flags)>
                        ,type_t<decltype(enc_ids)>
                        ,type_t<decltype(enc_starts)>
                        ,type_t<decltype(enc_ends)>
                        ,type_t<decltype(enc_colors)>
                        ,type_t<decltype(enc_opcodes)>
                        ,type_t<decltype(enc_operands)>
                    >;
                    return as_value_v<type>;
                }
            } else {
                constexpr auto NUM_NODES = len_v<edges_t>;

                if constexpr (NUM_NODES >= 0) {
                    // schedule/ids/starts/ends/colors are bounded by n ;
                    // flags are exactly n ; a node emits at most 4
                    // instructions (GET GET/SWAP OP STORE) plus one trailing
                    // root GET each, so 5n bounds the fused program too
                    using dyn_t = nmtools_static_vector<nm_index_t,NUM_NODES>;
                    using prog_t = nmtools_static_vector<nm_index_t,NUM_NODES * 5>;
                    using node_t = nmtools_array<nm_index_t,NUM_NODES>;
                    using type = nmtools_tuple<dyn_t,node_t,dyn_t,dyn_t,dyn_t,dyn_t,prog_t,prog_t>;
                    return as_value_v<type>;
                } else {
                    using dyn_t = nmtools_list<nm_index_t>;
                    using node_t = nmtools_list<nm_index_t>;
                    using type = nmtools_tuple<dyn_t,node_t,dyn_t,dyn_t,dyn_t,dyn_t,dyn_t,dyn_t>;
                    return as_value_v<type>;
                }
            }
        }();
        using type = type_t<decltype(vtype)>;
    }; // functional::stackify_t
} // namespace nmtools::meta

#endif // NMTOOLS_CORE_TRANSFORM_STACKIFY_HPP

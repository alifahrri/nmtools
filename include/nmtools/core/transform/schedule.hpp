#ifndef NMTOOLS_CORE_TRANSFORM_SCHEDULE_HPP
#define NMTOOLS_CORE_TRANSFORM_SCHEDULE_HPP

#include "nmtools/meta.hpp"
#include "nmtools/utility.hpp"

namespace nmtools::functional
{
    struct schedule_t {};

    // Postorder instruction schedule over REVERSE adjacency rows : edges[v]
    // lists the operands of v in argument order (same orientation as
    // functional::weights, whose output feeds this).
    template <typename edges_t, typename weights_t, typename roots_t>
    constexpr auto schedule([[maybe_unused]] const edges_t& edges
        , [[maybe_unused]] const weights_t& weights
        , [[maybe_unused]] const roots_t& roots
    ) {
        if constexpr (is_maybe_v<edges_t> || is_maybe_v<weights_t> || is_maybe_v<roots_t>) {
            using result_t = decltype(schedule(unwrap(edges),unwrap(weights),unwrap(roots)));
            using return_t = conditional_t<is_maybe_v<result_t>,result_t,nmtools_maybe<result_t>>;
            return (has_value(edges) && has_value(weights) && has_value(roots)
                ? return_t{schedule(unwrap(edges),unwrap(weights),unwrap(roots))}
                : return_t{meta::Nothing}
            );
        } else {
            using result_t = resolve_optype_t<schedule_t,edges_t,weights_t,roots_t>;

            if constexpr (is_fail_v<result_t>
                || is_constant_index_array_v<result_t>
            ) {
                return result_t {};
            } else {
                using return_t = nmtools_maybe<result_t>;

                auto result = result_t {};

                auto n = len(edges);

                if ((nm_size_t)len(weights) != (nm_size_t)n) {
                    return return_t{meta::Nothing};
                }

                decltype(auto) m_edges = [&](){
                    if constexpr (is_constant_adjacency_list_v<edges_t>) {
                        return to_value_v<edges_t>;
                    } else {
                        return (edges);
                    }
                }();

                for (const auto& neighbors : m_edges) {
                    for (const auto& neighbor : neighbors) {
                        if ((nm_size_t)neighbor >= (nm_size_t)n) {
                            return return_t{meta::Nothing};
                        }
                    }
                }

                for (const auto& r : roots) {
                    if ((nm_size_t)r >= (nm_size_t)n) {
                        return return_t{meta::Nothing};
                    }
                }

                auto flag_vtype = [](){
                    [[maybe_unused]]
                    constexpr auto MAX_NODES = max_len_v<edges_t>;
                    constexpr auto NUM_NODES = len_v<edges_t>;
                    if constexpr (NUM_NODES > 0) {
                        using type = nmtools_array<nm_bool_t,NUM_NODES>;
                        return as_value_v<type>;
                    } else if constexpr (MAX_NODES >= 0) {
                        using type = nmtools_static_vector<nm_bool_t,MAX_NODES>;
                        return as_value_v<type>;
                    } else {
                        // TODO: use small vector
                        using type = nmtools_list<nm_bool_t>;
                        return as_value_v<type>;
                    }
                }();
                using flag_t = type_t<decltype(flag_vtype)>;

                auto seen = flag_t {};
                if constexpr (is_resizable_v<flag_t>) {
                    seen.resize(n);
                }
                for (nm_size_t i=0; i<(nm_size_t)n; i++) {
                    at(seen,i) = false;
                }

                auto best_unvisited_child = [&](auto v){
                    nm_index_t best_w = -1;
                    nm_index_t best   = -1;
                    for (const auto& o : at(m_edges,v)) {
                        auto w_o = at(weights,o);
                        if (!at(seen,o) && ((nm_index_t)w_o > (nm_index_t)best_w)) {
                            best_w = w_o;
                            best = o;
                        }
                    }
                    return best;
                };

                auto stack_vtype = [](){
                    // DFS stack depth is bounded by the node count, never by
                    // max row length ; static_vector::push_back silently drops
                    // when full, so the bound must be n, not max arity
                    constexpr auto NUM_NODES = len_v<edges_t>;
                    constexpr auto MAX_NODES = max_len_v<edges_t>;
                    if constexpr (NUM_NODES > 0) {
                        using type = nmtools_static_vector<nm_size_t,NUM_NODES>;
                        return as_value_v<type>;
                    } else if constexpr (NUM_NODES == 0) {
                        // empty graph : nothing is ever pushed ; a real vector
                        // type keeps the function constexpr-eligible on every
                        // compiler (nmtools_list is not, under gcc < 13)
                        using type = nmtools_static_vector<nm_size_t,0>;
                        return as_value_v<type>;
                    } else if constexpr (MAX_NODES >= 0) {
                        using type = nmtools_static_vector<nm_size_t,MAX_NODES>;
                        return as_value_v<type>;
                    } else {
                        // TODO: use small vector
                        using type = nmtools_list<nm_size_t>;
                        return as_value_v<type>;
                    }
                }();
                using stack_t = type_t<decltype(stack_vtype)>;
                
                for (const auto& r : roots) {
                    if (at(seen,r)) {
                        continue;
                    }
                    auto stack = stack_t{};
                    stack.push_back(r);
                    at(seen,r) = true;
                    while (stack.size()) {
                        auto v = stack.back();
                        auto c = best_unvisited_child(v);
                        if (c >= 0) {
                            at(seen,c) = true;
                            stack.push_back(c);
                        } else {
                            result.push_back(v);
                            stack.pop_back();
                        }
                    }
                }
                return return_t {result};
            }
        }
    } // schedule
} // namespace nmtools::functional

namespace nmtools::meta
{
    namespace error
    {
        template <typename...>
        struct SCHEDULE_UNSUPPORTED : detail::fail_t {};
        template <typename...>
        struct SCHEDULE_INVALID : detail::fail_t {};
    }

    template <typename edges_t, typename weights_t, typename roots_t>
    struct resolve_optype<
        void, functional::schedule_t, edges_t, weights_t, roots_t
    > {
        static constexpr auto vtype = [](){
            if constexpr (!is_adjacency_list_v<edges_t>
                || !is_index_array_v<weights_t>
                || !is_index_array_v<roots_t>
            ) {
                using type = error::SCHEDULE_UNSUPPORTED<edges_t,weights_t,roots_t>;
                return as_value_v<type>;
            } else {
                constexpr auto NUM_NODES = len_v<edges_t>;
                [[maybe_unused]]
                constexpr auto B_NUM_NODES = max_len_v<edges_t>;

                if constexpr ((NUM_NODES >= 0) && (len_v<weights_t> >= 0)
                    && (len_v<weights_t> != NUM_NODES)
                ) {
                    using type = error::SCHEDULE_INVALID<edges_t,weights_t,roots_t>;
                    return as_value_v<type>;
                } else if constexpr (is_constant_adjacency_list_v<edges_t>
                    && is_constant_index_array_v<weights_t>
                    && is_constant_index_array_v<roots_t>
                ) {
                    constexpr auto m_edges = [](){
                        if constexpr (is_tuple_v<edges_t> && (len_v<edges_t> == 0)) {
                            return nmtools_array<nmtools_static_vector<nm_index_t,0>,0>{};
                        } else {
                            return to_value_v<edges_t>;
                        }
                    }();
                    constexpr auto m_weights = [](){
                        if constexpr (is_tuple_v<weights_t> && (len_v<weights_t> == 0)) {
                            return nmtools_array<nm_index_t,0>{};
                        } else {
                            return to_value_v<weights_t>;
                        }
                    }();
                    constexpr auto m_roots = [](){
                        if constexpr (is_tuple_v<roots_t> && (len_v<roots_t> == 0)) {
                            return nmtools_array<nm_index_t,0>{};
                        } else {
                            return to_value_v<roots_t>;
                        }
                    }();

                    constexpr auto m_result = functional::schedule(
                        m_edges, m_weights, m_roots);

                    if constexpr (!has_value(m_result)) {
                        using type = error::SCHEDULE_INVALID<edges_t,weights_t,roots_t>;
                        return as_value_v<type>;
                    } else {
                        constexpr auto result = unwrap(m_result);
                        using nmtools::len;
                        using nmtools::at;
                        constexpr auto schedule_vtype = template_reduce<len(result)>([&](auto init, auto index){
                            constexpr auto I = decltype(index)::value;
                            using init_t = type_t<decltype(init)>;
                            using type = append_type_t<init_t,ct<at(result,I)>>;
                            return as_value_v<type>;
                        }, as_value_v<nmtools_tuple<>>);
                        using type = type_t<decltype(schedule_vtype)>;
                        return as_value_v<type>;
                    }
                } else if constexpr (NUM_NODES >= 0) {
                    using type = nmtools_static_vector<nm_index_t,NUM_NODES>;
                    return as_value_v<type>;
                } else if constexpr (B_NUM_NODES >= 0) {
                    using type = nmtools_static_vector<nm_index_t,B_NUM_NODES>;
                    return as_value_v<type>;
                } else {
                    using type = nmtools_list<nm_index_t>;
                    return as_value_v<type>;
                }
            }
        }();
        using type = type_t<decltype(vtype)>;
    }; // functional::schedule_t
} // namespace nmtools::meta

#endif // NMTOOLS_CORE_TRANSFORM_SCHEDULE_HPP

#ifndef NMTOOLS_NETWORK_MULTI_SOURCE_DIJKSTRA_HPP
#define NMTOOLS_NETWORK_MULTI_SOURCE_DIJKSTRA_HPP

#include "nmtools/meta.hpp"
#include "nmtools/utility.hpp"
#include "nmtools/index/contains.hpp"

namespace nmtools::tag
{
    struct multi_source_dijkstra_t {};
}

namespace nmtools::network
{
    template <typename adjacency_list_t, typename source_idx_t, typename weights_t>
    constexpr auto multi_source_dijkstra([[maybe_unused]] const adjacency_list_t& adjacency_list
        , [[maybe_unused]] const source_idx_t& source_idx
        , [[maybe_unused]] const weights_t& weights)
    {
        if constexpr (is_maybe_v<adjacency_list_t> || is_maybe_v<source_idx_t> || is_maybe_v<weights_t>) {
            using result_t = decltype(multi_source_dijkstra(unwrap(adjacency_list),unwrap(source_idx),unwrap(weights)));
            using return_t = conditional_t<is_maybe_v<result_t>,result_t,nmtools_maybe<result_t>>;
            return (has_value(adjacency_list) && has_value(source_idx) && has_value(weights)
                ? return_t{multi_source_dijkstra(unwrap(adjacency_list),unwrap(source_idx),unwrap(weights))}
                : return_t{meta::Nothing}
            );
        } else {
            using result_t = resolve_optype_t<tag::multi_source_dijkstra_t,adjacency_list_t,source_idx_t,weights_t>;

            if constexpr (!is_fail_v<result_t>
                && !is_constant_adjacency_list_v<result_t>
            ) {
                using index_t = nm_size_t;
                constexpr index_t INF = numeric_limits<index_t>::max();

                constexpr auto MAX_NODES = max_len_v<adjacency_list_t>;
                auto vec_vtype = [&](){
                    if constexpr (MAX_NODES >= 0) {
                        using type = nmtools_static_vector<index_t,MAX_NODES>;
                        return as_value_v<type>;
                    } else {
                        using type = nmtools_list<index_t>;
                        return as_value_v<type>;
                    }
                }();
                using vec_t = type_t<decltype(vec_vtype)>;
                using return_t = nmtools_maybe<result_t>;

                decltype(auto) sources = [&](){
                    if constexpr (is_constant_index_v<source_idx_t>) {
                        return nmtools_array{to_value_v<source_idx_t>};
                    } else if constexpr (is_index_array_v<source_idx_t>) {
                        if constexpr (is_constant_index_array_v<source_idx_t>) {
                            return (to_value_v<source_idx_t>);
                        } else {
                            return (source_idx);
                        }
                    } else {
                        return nmtools_array{source_idx};
                    }
                }();
                decltype(auto) adj = [&](){
                    if constexpr (is_constant_adjacency_list_v<adjacency_list_t>) {
                        return (to_value_v<adjacency_list_t>);
                    } else {
                        return (adjacency_list);
                    }
                }();
                decltype(auto) w = [&](){
                    if constexpr (is_constant_adjacency_list_v<weights_t>) {
                        return (to_value_v<weights_t>);
                    } else {
                        return (weights);
                    }
                }();

                const index_t n = (index_t)len(adj);

                if (n == 0) {
                    return return_t{meta::Nothing};
                }
                // weights must be parallel to adjacency rows
                if ((index_t)len(w) != n) {
                    return return_t{meta::Nothing};
                }
                for (index_t u = 0; u < n; ++u) {
                    if ((index_t)len(at(w,u)) != (index_t)len(at(adj,u))) {
                        return return_t{meta::Nothing};
                    }
                }
                // negative weights rejected up-front ( dijkstra precondition )
                for (const auto& row : w) {
                    for (const auto& w : row) {
                        if (w < 0) {
                            return return_t{meta::Nothing};
                        }
                    }
                }
                // sources non-empty and every source in range
                if ((index_t)len(sources) == 0) {
                    return return_t{meta::Nothing};
                }
                for (const auto& s : sources) {
                    if (!((index_t)s < n)) {
                        return return_t{meta::Nothing};
                    }
                }

                vec_t dist{}, pred{};
                dist.resize(n);
                pred.resize(n);
                for (index_t v = 0; v < n; ++v) {
                    dist[v] = INF;
                    pred[v] = INF;
                }
                for (const auto& s : sources) {   // duplicates collapse to same init
                    dist[(index_t)s] = 0;
                    pred[(index_t)s] = INF;       // sources keep predecessor INF
                }

                auto settled = vec_t {};

                for (;;) {
                    auto u = nm_index_t{-1};
                    for (nm_size_t i=0; i<(nm_size_t)n; i++) {
                        if (index::contains(settled,i)) {
                            continue;
                        }
                        if (u < 0) {
                            u = i;
                        } else if (at(dist,i) < at(dist,u)) {
                            u = i;
                        }
                    }
                    // TODO: handle floating point weights
                    if ((u < 0) || (at(dist,u) == INF)) {
                        break;
                    }
                    settled.push_back(u);

                    const auto& neighbors = at(adj,u);
                    const auto& u_weights = at(w,u);
                    for (nm_size_t i=0; i<(nm_size_t)len(neighbors); i++) {
                        auto v = at(neighbors,i);
                        auto w = at(u_weights,i);
                        if (at(dist,u)+w < at(dist,v)) {
                            at(dist,v) = at(dist,u) + w;
                            at(pred,v) = u;
                        }
                    }
                }

                return return_t{result_t{dist,pred}};
            } else {
                return result_t{};
            }
        }
    }
} // nmtools::network

namespace nmtools::meta
{
    namespace error
    {
        template <typename...>
        struct MULTI_SOURCE_DIJKSTRA_UNSUPPORTED : detail::fail_t {};
        template <typename...>
        struct MULTI_SOURCE_DIJKSTRA_INVALID : detail::fail_t {};
    }

    template <typename adjacency_list_t, typename source_idx_t, typename weights_t>
    struct resolve_optype<
        void, tag::multi_source_dijkstra_t, adjacency_list_t, source_idx_t, weights_t
    > {
        static constexpr auto vtype = [](){
            if constexpr (!is_adjacency_list_v<adjacency_list_t>
                || !(is_index_v<source_idx_t> || is_index_array_v<source_idx_t>)
            ) {
                using type = error::MULTI_SOURCE_DIJKSTRA_UNSUPPORTED<adjacency_list_t,source_idx_t,weights_t>;
                return as_value_v<type>;
            } else if constexpr (is_constant_adjacency_list_v<adjacency_list_t>
                && (is_constant_index_v<source_idx_t> || is_constant_index_array_v<source_idx_t>)
            ) {
                constexpr auto adjacency_list = to_value_v<adjacency_list_t>;
                constexpr auto source_idx     = to_value_v<source_idx_t>;
                constexpr auto weights        = to_value_v<weights_t>;
                constexpr auto m_result = network::multi_source_dijkstra(adjacency_list,source_idx,weights);
                if constexpr (has_value(m_result)) {
                    using nmtools::at, nmtools::len;
                    constexpr auto NN = max_len_v<adjacency_list_t>;
                    constexpr auto result = unwrap(m_result);
                    constexpr auto dist_arr = nmtools::get<0>(result);
                    constexpr auto pred_arr = nmtools::get<1>(result);
                    auto dist_vtype = template_reduce<NN>([&](auto init, auto index){
                        constexpr auto J = decltype(index)::value;
                        constexpr auto V = at(dist_arr,J);
                        using init_t = type_t<decltype(init)>;
                        using type = append_type_t<init_t,ct<V>>;
                        return as_value_v<type>;
                    }, as_value_v<nmtools_tuple<>>);
                    auto pred_vtype = template_reduce<NN>([&](auto init, auto index){
                        constexpr auto J = decltype(index)::value;
                        constexpr auto V = at(pred_arr,J);
                        using init_t = type_t<decltype(init)>;
                        using type = append_type_t<init_t,ct<V>>;
                        return as_value_v<type>;
                    }, as_value_v<nmtools_tuple<>>);
                    using dist_t = type_t<decltype(dist_vtype)>;
                    using pred_t = type_t<decltype(pred_vtype)>;
                    using type = nmtools_tuple<dist_t,pred_t>;
                    return as_value_v<type>;
                } else {
                    using type = error::MULTI_SOURCE_DIJKSTRA_INVALID<adjacency_list_t,source_idx_t,weights_t>;
                    return as_value_v<type>;
                }
            } else {
                constexpr auto MAX_NODES = max_len_v<adjacency_list_t>;
                using index_t = nm_size_t;
                auto inner_vtype = [&](){
                    if constexpr (MAX_NODES >= 0) {
                        using type = nmtools_static_vector<index_t,MAX_NODES>;
                        return as_value_v<type>;
                    } else {
                        // TODO: use small vector
                        using type = nmtools_list<index_t>;
                        return as_value_v<type>;
                    }
                }();
                using inner_t = type_t<decltype(inner_vtype)>;
                using type = nmtools_tuple<inner_t,inner_t>;
                return as_value_v<type>;
            }
        }();
        using type = type_t<decltype(vtype)>;
    };
}

#endif // NMTOOLS_NETWORK_MULTI_SOURCE_DIJKSTRA_HPP

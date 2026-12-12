#ifndef NMTOOLS_NETWORK_BFS_LAYERS_HPP
#define NMTOOLS_NETWORK_BFS_LAYERS_HPP

#include "nmtools/meta.hpp"
#include "nmtools/utility.hpp"
#include "nmtools/index/contains.hpp"

namespace nmtools::tag
{
    struct bfs_layers_t {};
}

namespace nmtools::network
{
    template <typename adjacency_list_t, typename source_idx_t>
    constexpr auto bfs_layers([[maybe_unused]] const adjacency_list_t& adjacency_list
        , [[maybe_unused]] const source_idx_t& source_idx)
    {
        if constexpr (is_maybe_v<adjacency_list_t> || is_maybe_v<source_idx_t>) {
            using result_t = decltype(bfs_layers(unwrap(adjacency_list),unwrap(source_idx)));
            using return_t = conditional_t<is_maybe_v<result_t>,result_t,nmtools_maybe<result_t>>;
            return (has_value(adjacency_list) && has_value(source_idx)
                ? return_t{bfs_layers(unwrap(adjacency_list),unwrap(source_idx))}
                : return_t{meta::Nothing}
            );
        } else {
            using result_t = resolve_optype_t<tag::bfs_layers_t,adjacency_list_t,source_idx_t>;

            if constexpr (!is_fail_v<result_t>
                && !is_constant_adjacency_list_v<result_t>
            ) {
                auto result = result_t {};

                using index_t = nm_size_t;
                auto id_list_vtype = [](){
                    constexpr auto MAX_NODES = max_len_v<adjacency_list_t>;
                    if constexpr (MAX_NODES >= 0) {
                        using type = nmtools_static_vector<index_t,MAX_NODES>;
                        return as_value_v<type>;
                    } else {
                        // TODO: use small vector
                        using type = nmtools_list<index_t>;
                        return as_value_v<type>;
                    }
                }();
                using id_list_t = type_t<decltype(id_list_vtype)>;
                
                auto visited  = id_list_t{};
                auto frontier = id_list_t{};
                decltype(auto) sources = [&](){
                    if constexpr (is_index_array_v<source_idx_t>) {
                        return (source_idx);
                    } else {
                        return nmtools_array{source_idx};
                    }
                }();
                decltype(auto) adj = [&](){
                    if constexpr (is_constant_adjacency_list_v<adjacency_list_t>) {
                        return to_value_v<adjacency_list_t>;
                    } else {
                        return (adjacency_list);
                    }
                }();
                auto valid = true;
                auto n = len(adjacency_list);
                for (const auto& s : sources) {
                    valid &= ((index_t)s < (index_t)n);
                    if (!valid) {
                        break;
                    }
                    if (!index::contains(visited,s)) {
                        visited.push_back(s);
                        frontier.push_back(s);
                    }
                }

                using return_t = nmtools_maybe<result_t>;
                if (!valid || (n == 0)) {
                    return return_t{meta::Nothing};
                }

                while (frontier.size()) {
                    result.push_back(frontier);
                    auto next = id_list_t {};

                    for (const auto& u : frontier) {
                        for (const auto& w : at(adj,u)) {
                            if (!index::contains(visited,w)) {
                                visited.push_back(w);
                                next.push_back(w);
                            }
                        }
                    }
                    frontier = next;
                }

                return return_t{result};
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
        struct BFS_LAYERS_UNSUPPORTED : detail::fail_t {};
        template <typename...>
        struct BFS_LAYERS_INVALID : detail::fail_t {};
    }

    template <typename adjacency_list_t, typename source_idx_t>
    struct resolve_optype<
        void, tag::bfs_layers_t, adjacency_list_t, source_idx_t
    > {
        static constexpr auto vtype = [](){
            if constexpr (!is_adjacency_list_v<adjacency_list_t>
                || !(is_index_v<source_idx_t> || is_index_array_v<source_idx_t>)
            ) {
                using type = error::BFS_LAYERS_UNSUPPORTED<adjacency_list_t,source_idx_t>;
                return as_value_v<type>;
            } else if constexpr (is_constant_adjacency_list_v<adjacency_list_t>
                && (is_constant_index_v<source_idx_t> || is_constant_index_array_v<source_idx_t>)
            ) {
                constexpr auto adjacency_list = to_value_v<adjacency_list_t>;
                constexpr auto source_idx     = to_value_v<source_idx_t>;
                constexpr auto m_result = network::bfs_layers(adjacency_list,source_idx);
                if constexpr (has_value(m_result)) {
                    using nmtools::at, nmtools::len;
                    constexpr auto result = unwrap(m_result);
                    return template_reduce<len(result)>([&](auto init, auto index){
                        constexpr auto I = decltype(index)::value;
                        using init_t = type_t<decltype(init)>;
                        constexpr auto inner = at(result,I);
                        auto inner_vtype = template_reduce<len(inner)>([&](auto init, auto index){
                            constexpr auto J = decltype(index)::value;
                            constexpr auto V = at(inner,J);
                            using init_t = type_t<decltype(init)>;
                            using type = append_type_t<init_t,ct<V>>;
                            return as_value_v<type>;
                        }, as_value_v<nmtools_tuple<>>);
                        using inner_t = type_t<decltype(inner_vtype)>;
                        using type = append_type_t<init_t,inner_t>;
                        return as_value_v<type>;
                    }, as_value_v<nmtools_tuple<>>);
                } else {
                    using type = error::BFS_LAYERS_INVALID<adjacency_list_t,source_idx_t>;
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
                if constexpr (MAX_NODES >= 0) {
                    using type = nmtools_static_vector<inner_t,MAX_NODES>;
                    return as_value_v<type>;
                } else {
                    // TODO: use small vector
                    using type = nmtools_list<inner_t>;
                    return as_value_v<type>;
                }
            }
        }();
        using type = type_t<decltype(vtype)>;
    };
}

#endif // NMTOOLS_NETWORK_BFS_LAYERS_HPP
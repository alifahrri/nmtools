#ifndef NMTOOLS_NETWORK_REVERSE_HPP
#define NMTOOLS_NETWORK_REVERSE_HPP

#include "nmtools/meta.hpp"
#include "nmtools/utility.hpp"

namespace nmtools::tag
{
    struct reverse_t {};
} // namespace nmtools::tag

namespace nmtools::network
{
    /**
     * @brief reverse every edge direction of a directed adjacency list
     *
     * transpose semantics : u is in result[v] iff v is in adj_list[u]. Parallel
     * edges are kept (one entry per edge , MultiDiGraph semantics) and each
     * row lists its sources in ascending node index order , which is the
     * order the transpose visits them. The number of nodes is preserved.
     * An edge targeting a node outside [0, num_nodes) yields meta::Nothing,
     * where networkx would silently create that node.
     */
    template <typename adjacency_list_t>
    constexpr auto reverse(const adjacency_list_t& adj_list)
    {
        if constexpr (is_maybe_v<adjacency_list_t>) {
            using result_t = decltype(reverse(unwrap(adj_list)));
            using return_t = conditional_t<is_maybe_v<result_t>,result_t,nmtools_maybe<result_t>>;
            return (has_value(adj_list)
                ? return_t{reverse(unwrap(adj_list))}
                : return_t{meta::Nothing}
            );
        } else {
            using result_t = resolve_optype_t<tag::reverse_t,adjacency_list_t>;

            if constexpr (!is_fail_v<result_t>
                && !is_constant_adjacency_list_v<result_t>
            ) {
                auto num_nodes = len(adj_list);

                auto result = result_t {};
                if constexpr (is_resizable_v<result_t>) {
                    result.resize(num_nodes);
                }

                // one pass over the forward edges , appending each source to
                // its target row ; sources are visited in ascending order so
                // every row comes out sorted without an extra pass
                auto valid = true;
                for (nm_size_t u=0; (u<(nm_size_t)num_nodes) && valid; u++) {
                    const auto& neighbors = at(adj_list,u);
                    for (nm_size_t j=0; (j<(nm_size_t)len(neighbors)) && valid; j++) {
                        auto v = (nm_size_t)at(neighbors,j);
                        if (v >= (nm_size_t)num_nodes) {
                            valid = false;
                        } else {
                            at(result,v).push_back((nm_index_t)u);
                        }
                    }
                }

                using return_t = nmtools_maybe<result_t>;
                return valid ? return_t{result} : return_t{meta::Nothing};
            } else {
                auto result = result_t {};
                return result;
            }
        }
    } // reverse
} // namespace nmtools::network

namespace nmtools::meta
{
    namespace error
    {
        template <typename...>
        struct REVERSE_UNSUPPORTED : detail::fail_t {};
        template <typename...>
        struct REVERSE_INVALID : detail::fail_t {};
    }

    template <typename adjacency_list_t>
    struct resolve_optype<
        void, tag::reverse_t, adjacency_list_t
    > {
        static constexpr auto vtype = [](){
            if constexpr (!is_adjacency_list_v<adjacency_list_t>) {
                using type = error::REVERSE_UNSUPPORTED<adjacency_list_t>;
                return as_value_v<type>;
            } else if constexpr (is_constant_adjacency_list_v<adjacency_list_t>) {
                constexpr auto adjacency_list = to_value_v<adjacency_list_t>;
                constexpr auto m_result = network::reverse(adjacency_list);
                if constexpr (has_value(m_result)) {
                    constexpr auto result = unwrap(m_result);
                    using nmtools::at, nmtools::len;
                    return template_reduce<len(result)>([&](auto init, auto index){
                        using init_t = type_t<decltype(init)>;
                        constexpr auto I = decltype(index)::value;
                        auto inner_vtype = template_reduce<len(at(result,I))>([&](auto init, auto index){
                            using init_t = type_t<decltype(init)>;
                            constexpr auto J = decltype(index)::value;
                            using type = append_type_t<init_t,ct<at(at(result,I),J)>>;
                            return as_value_v<type>;
                        }, as_value_v<nmtools_tuple<>>);
                        using inner_t = type_t<decltype(inner_vtype)>;
                        using type = append_type_t<init_t,inner_t>;
                        return as_value_v<type>;
                    }, as_value_v<nmtools_tuple<>>);
                } else {
                    using type = error::REVERSE_INVALID<adjacency_list_t>;
                    return as_value_v<type>;
                }
            } else {
                constexpr auto NUM_NODES = len_v<adjacency_list_t>;
                constexpr auto B_NUM_NODES = max_len_v<adjacency_list_t>;

                // TODO: deduce index type from adjacency_list_t
                using index_t = nm_index_t;

                // rows keep parallel edges , so a row can hold every edge of
                // the graph at worst ; when the maximum row length is known
                // at compile time that bounds a row by nodes * max_row_len ,
                // otherwise fall back to one entry per node (simple graphs)
                if constexpr (NUM_NODES >= 0) {
                    constexpr auto CAP = NUM_NODES * (B_NUM_NODES >= 0 ? B_NUM_NODES : 1);
                    using inner_type = nmtools_static_vector<index_t,CAP>;
                    using outer_type = nmtools_array<inner_type,NUM_NODES>;
                    using type = outer_type;
                    return as_value_v<type>;
                } else if constexpr (B_NUM_NODES >= 0) {
                    using inner_type = nmtools_static_vector<index_t,B_NUM_NODES*B_NUM_NODES>;
                    using outer_type = nmtools_static_vector<inner_type,B_NUM_NODES>;
                    using type = outer_type;
                    return as_value_v<type>;
                } else {
                    // TODO: use small vector
                    using inner_type = nmtools_list<index_t>;
                    using outer_type = nmtools_list<inner_type>;
                    using type = outer_type;
                    return as_value_v<type>;
                }
            }
        }();
        using type = type_t<decltype(vtype)>;
    }; // tag::reverse_t
} // namespace nmtools::meta

#endif // NMTOOLS_NETWORK_REVERSE_HPP

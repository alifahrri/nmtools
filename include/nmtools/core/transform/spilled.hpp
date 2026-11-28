#ifndef NMTOOLS_CORE_TRANSFORM_SPILLED_HPP
#define NMTOOLS_CORE_TRANSFORM_SPILLED_HPP

#include "nmtools/meta.hpp"
#include "nmtools/utility.hpp"

namespace nmtools::functional
{
    struct spilled_t {};

    // Spilled-value detection over FORWARD adjacency rows : edges[u] lists
    // the consumers of u WITH multiplicity (a self-pairing operand appears
    // twice, matching networkx out_degree on multi-graphs).
    template <typename edges_t, typename roots_t>
    constexpr auto spilled([[maybe_unused]] const edges_t& edges
        , [[maybe_unused]] const roots_t& roots
    ) {
        using result_t = resolve_optype_t<spilled_t,edges_t,roots_t>;

        if constexpr (is_fail_v<result_t>
            || is_constant_index_array_v<result_t>
        ) {
            return result_t {};
        } else {
            using return_t = nmtools_maybe<result_t>;

            auto result = result_t {};

            auto n = len(edges);

            decltype(auto) m_edges = [&](){
                if constexpr (is_constant_adjacency_list_v<edges_t>) {
                    return to_value_v<edges_t>;
                } else {
                    return (edges);
                }
            }();
            decltype(auto) m_roots = [&](){
                if constexpr (is_constant_index_array_v<roots_t>) {
                    return to_value_v<edges_t>;
                } else {
                    return (roots);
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

            if constexpr (is_resizable_v<result_t>) {
                result.resize(n);
            }

            for (nm_size_t i=0; i<(nm_size_t)n; i++) {
                auto deg = len(at(m_edges,i));

                for (const auto& r : m_roots) {
                    if ((nm_size_t)r == (nm_size_t)i) {
                        deg += 1;
                    }
                    at(result,i) = (deg > 1);
                }
            }

            return return_t {result};
        }
    } // spilled
} // namespace nmtools::functional

namespace nmtools::meta
{
    namespace error
    {
        template <typename...>
        struct SPILLED_UNSUPPORTED : detail::fail_t {};
        template <typename...>
        struct SPILLED_INVALID : detail::fail_t {};
    }

    template <typename edges_t, typename roots_t>
    struct resolve_optype<
        void, functional::spilled_t, edges_t, roots_t
    > {
        static constexpr auto vtype = [](){
            if constexpr (!is_adjacency_list_v<edges_t>
                || !is_index_array_v<roots_t>
            ) {
                using type = error::SPILLED_UNSUPPORTED<edges_t,roots_t>;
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

                constexpr auto m_result = functional::spilled(m_edges, m_roots);

                if constexpr (!has_value(m_result)) {
                    using type = error::SPILLED_INVALID<edges_t,roots_t>;
                    return as_value_v<type>;
                } else {
                    constexpr auto result = unwrap(m_result);
                    using nmtools::len;
                    using nmtools::at;
                    constexpr auto spilled_vtype = template_reduce<len(result)>([&](auto init, auto index){
                        constexpr auto I = decltype(index)::value;
                        using init_t = type_t<decltype(init)>;
                        using type = append_type_t<init_t,ct<at(result,I)>>;
                        return as_value_v<type>;
                    }, as_value_v<nmtools_tuple<>>);
                    using type = type_t<decltype(spilled_vtype)>;
                    return as_value_v<type>;
                }
            } else {
                [[maybe_unused]]
                constexpr auto MAX_NODES = max_len_v<edges_t>;
                constexpr auto NUM_NODES = len_v<edges_t>;
                if constexpr (NUM_NODES >= 0) {
                    using type = nmtools_array<nm_index_t,NUM_NODES>;
                    return as_value_v<type>;
                } else if constexpr (MAX_NODES >= 0) {
                    using type = nmtools_static_vector<nm_index_t,MAX_NODES>;
                    return as_value_v<type>;
                } else {
                    using type = nmtools_list<nm_index_t>;
                    return as_value_v<type>;
                }
            }
        }();
        using type = type_t<decltype(vtype)>;
    }; // functional::spilled_t
} // namespace nmtools::meta

#endif // NMTOOLS_CORE_TRANSFORM_SPILLED_HPP

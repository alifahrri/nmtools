#ifndef NMTOOLS_CORE_TRANSFORM_WEIGHTS_HPP
#define NMTOOLS_CORE_TRANSFORM_WEIGHTS_HPP

#include "nmtools/meta.hpp"
#include "nmtools/utility.hpp"
#include "nmtools/network/topological_sort.hpp"

namespace nmtools::functional
{
    struct weights_t {};

    // Sethi-Ullman subtree weights over reverse adjacency rows : edges[v]
    // lists the operands of v in argument order, so the row length is the
    // arity and the column index is the argument index.
    template <typename edges_t>
    constexpr auto weights([[maybe_unused]] const edges_t& edges)
    {
        using result_t = resolve_optype_t<weights_t,edges_t>;

        if constexpr (is_fail_v<result_t>
            || is_constant_index_array_v<result_t>
        ) {
            return result_t {};
        } else {
            using return_t = nmtools_maybe<result_t>;

            auto result = result_t {};

            auto n = len(edges);

            for (const auto& neighbors : edges) {
                for (const auto& neighbor : neighbors) {
                    if ((nm_size_t)neighbor >= (nm_size_t)n) {
                        return return_t{meta::Nothing};
                    }
                }
            }

            auto m_order = network::topological_sort(edges);
            if (!has_value(m_order)) {
                return return_t{meta::Nothing};
            }
            auto order = unwrap(m_order);

            if constexpr (is_resizable_v<result_t>) {
                result.resize(n);
            }

            for (nm_index_t i=(n-1); i>=0; i--) {
                auto v = at(order,i);
                if (!len(at(edges,v))) {
                    at(result,v) = 1;
                } else {
                    auto ops = at(edges,v);
                    auto weight = 1;
                    for (nm_size_t j=0; j<(nm_size_t)len(ops); j++) {
                        auto op = at(ops,j);
                        weight = ((nm_size_t)weight > (nm_size_t)(at(result,op)+j) ? weight : (at(result,op)+j));
                    }
                    at(result,v) = weight;
                }
            }

            return return_t {result};
        }
    } // weights
} // namespace nmtools::functional

namespace nmtools::meta
{
    namespace error
    {
        template <typename...>
        struct WEIGHTS_UNSUPPORTED : detail::fail_t {};
        template <typename...>
        struct WEIGHTS_INVALID : detail::fail_t {};
    }

    template <typename edges_t>
    struct resolve_optype<
        void, functional::weights_t, edges_t
    > {
        static constexpr auto vtype = [](){
            if constexpr (!is_adjacency_list_v<edges_t>) {
                using type = error::WEIGHTS_UNSUPPORTED<edges_t>;
                return as_value_v<type>;
            } else if constexpr (is_constant_adjacency_list_v<edges_t>) {
                constexpr auto edges    = to_value_v<edges_t>;
                constexpr auto m_result = functional::weights(edges);
                if constexpr (!has_value(m_result)) {
                    using type = error::WEIGHTS_INVALID<edges_t>;
                    return as_value_v<type>;
                } else {
                    constexpr auto result = unwrap(m_result);
                    using nmtools::len, nmtools::at;
                    return template_reduce<len(result)>([&](auto init, auto index){
                        constexpr auto I = decltype(index)::value;
                        using init_t = type_t<decltype(init)>;
                        using type = append_type_t<init_t,ct<at(result,I)>>;
                        return as_value_v<type>;
                    }, as_value_v<nmtools_tuple<>>);
                }
            } else {
                constexpr auto NUM_NODES = len_v<edges_t>;
                [[maybe_unused]]
                constexpr auto B_NUM_NODES = max_len_v<edges_t>;
                if constexpr (NUM_NODES >= 0) {
                    using type = nmtools_array<nm_index_t,NUM_NODES>;
                    return as_value_v<type>;
                } else if constexpr (B_NUM_NODES >= 0) {
                    using type = nmtools_static_vector<nm_index_t,B_NUM_NODES>;
                    return as_value_v<type>;
                } else {
                    // TODO: use small vector
                    using type = nmtools_list<nm_index_t>;
                    return as_value_v<type>;
                }
            }
        }();
        using type = type_t<decltype(vtype)>;
    }; // functional::weights_t
} // namespace nmtools::meta

#endif // NMTOOLS_CORE_TRANSFORM_WEIGHTS_HPP

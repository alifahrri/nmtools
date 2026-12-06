#ifndef NMTOOLS_CORE_TRANSFORM_LIVE_INTERVALS_HPP
#define NMTOOLS_CORE_TRANSFORM_LIVE_INTERVALS_HPP

#include "nmtools/meta.hpp"
#include "nmtools/utility.hpp"
#include "nmtools/index/contains.hpp"

namespace nmtools::functional
{
    struct live_intervals_t {};

    // Half-open live intervals [start, end) of the spilled values, in
    // schedule order.
    template <typename edges_t, typename position_t, typename spilled_t, typename roots_t>
    constexpr auto live_intervals([[maybe_unused]] const edges_t& edges
        , [[maybe_unused]] const position_t& position
        , [[maybe_unused]] const spilled_t& spilled
        , [[maybe_unused]] const roots_t& roots
    ) {
        if constexpr (is_maybe_v<edges_t>
            || is_maybe_v<position_t>
            || is_maybe_v<spilled_t>
            || is_maybe_v<roots_t>
        ) {
            using result_t = decltype(live_intervals(unwrap(edges),unwrap(position),unwrap(spilled),unwrap(roots)));
            using return_t = conditional_t<is_maybe_v<result_t>,result_t,nmtools_maybe<result_t>>;
            return (has_value(edges) && has_value(position) && has_value(spilled) && has_value(roots)
                ? return_t{live_intervals(unwrap(edges),unwrap(position),unwrap(spilled),unwrap(roots))}
                : return_t{meta::Nothing}
            );
        } else {
            using result_t = resolve_optype_t<live_intervals_t,edges_t,position_t,spilled_t,roots_t>;
            using namespace literals;

            if constexpr (is_fail_v<result_t>) {
                return result_t {};
            } else if constexpr (is_constant_adjacency_list_v<edges_t>
                && is_constant_index_array_v<position_t>
                && is_constant_index_array_v<spilled_t>
                && is_constant_index_array_v<roots_t>
            ) {
                // result_t is a
                // tuple of three constant index arrays, not a maybe
                return result_t {};
            } else {
                using return_t = nmtools_maybe<result_t>;

                auto result = result_t {};

                auto n = len(edges);

                decltype(auto) m_edges = [&](){
                    if constexpr (is_tuple_v<edges_t> && (len_v<edges_t> == 0)) {
                        // to_value_v on an empty tuple cannot know the caller
                        // wanted adjacency rows ; hand it the row-array shape
                        return nmtools_array<nmtools_static_vector<nm_index_t,0>,0>{};
                    } else if constexpr (is_constant_adjacency_list_v<edges_t>) {
                        return to_value_v<edges_t>;
                    } else {
                        return (edges);
                    }
                }();
                decltype(auto) m_roots = [&](){
                    if constexpr (is_tuple_v<roots_t> && (len_v<roots_t> == 0)) {
                        return nmtools_array<nm_index_t,0>{};
                    } else if constexpr (is_constant_index_array_v<roots_t>) {
                        return to_value_v<roots_t>;
                    } else {
                        return (roots);
                    }
                }();

                auto& ids    = at(result,0_ct);
                auto& starts = at(result,1_ct);
                auto& ends   = at(result,2_ct);

                if (((nm_size_t)len(position) != n) || ((nm_size_t)len(spilled) != n)) {
                    return return_t{meta::Nothing};
                }

                for (nm_size_t i=0; i<(nm_size_t)n; i++) {
                    auto p_i = at(position,i);
                    if (((nm_size_t)p_i < (nm_size_t)0) || ((nm_size_t)p_i >= (nm_size_t)n)) {
                        return return_t{meta::Nothing};
                    }
                    for (const auto& c : at(m_edges,i)) {
                        if ((nm_size_t)c >= (nm_size_t)n) {
                            return return_t{meta::Nothing};
                        }
                    }
                }

                for (const auto& r : m_roots) {
                    if ((nm_size_t)r >= (nm_size_t)n) {
                        return return_t{meta::Nothing};
                    }
                }

                auto atp_vtype = [](){
                    [[maybe_unused]]
                    constexpr auto MAX_LEN = max_len_v<edges_t>;
                    constexpr auto LEN = len_v<edges_t>;
                    if constexpr (LEN > 0) {
                        using type = nmtools_array<nm_index_t,LEN>;
                        return as_value_v<type>;
                    } else if constexpr (MAX_LEN > 0) {
                        using type = nmtools_static_vector<nm_index_t,MAX_LEN>;
                        return as_value_v<type>;
                    } else {
                        // TODO: use small vector
                        using type = nmtools_list<nm_index_t>;
                        return as_value_v<type>;
                    }
                }();
                using atp_t = type_t<decltype(atp_vtype)>;

                auto atp = atp_t {};

                if constexpr (is_resizable_v<atp_t>) {
                    atp.resize(n);
                }

                for (nm_size_t i=0; i<(nm_size_t)n; i++) {
                    at(atp,i) = -1;
                }

                for (nm_size_t i=0; i<(nm_size_t)n; i++) {
                    auto p = at(position,i);
                    if ((p < 0) || ((nm_size_t)p >= (nm_size_t)n)) {
                        return return_t{meta::Nothing};
                    }
                    // check for collision
                    if (at(atp,p) != -1) {
                        return return_t{meta::Nothing};
                    }
                    at(atp,p) = i;
                }

                for (nm_size_t i=0; i<(nm_size_t)n; i++) {
                    auto u = at(atp,i);
                    if (!at(spilled,u)) {
                        continue;
                    }
                    auto end = i;
                    for (const auto& c : at(m_edges,u)) {
                        end = ((nm_size_t)end > (nm_size_t)at(position,c) ? end : at(position,c));
                    }
                    if (index::contains(m_roots,i)) {
                        end = (end > n ? end : n);
                    }
                    ids.push_back(u);
                    starts.push_back(i);
                    ends.push_back(end);
                }

                return return_t {result};
            }
        }
    } // live_intervals
} // namespace nmtools::functional

namespace nmtools::meta
{
    namespace error
    {
        template <typename...>
        struct LIVE_INTERVALS_UNSUPPORTED : detail::fail_t {};
        template <typename...>
        struct LIVE_INTERVALS_INVALID : detail::fail_t {};
    }

    template <typename edges_t, typename position_t, typename spilled_t, typename roots_t>
    struct resolve_optype<
        void, functional::live_intervals_t, edges_t, position_t, spilled_t, roots_t
    > {
        static constexpr auto vtype = [](){
            if constexpr (!is_adjacency_list_v<edges_t>
                || !is_index_array_v<position_t>
                || !is_index_array_v<spilled_t>
                || !is_index_array_v<roots_t>
            ) {
                using type = error::LIVE_INTERVALS_UNSUPPORTED<edges_t,position_t,spilled_t,roots_t>;
                return as_value_v<type>;
            } else if constexpr (is_constant_adjacency_list_v<edges_t>
                && is_constant_index_array_v<position_t>
                && is_constant_index_array_v<spilled_t>
                && is_constant_index_array_v<roots_t>
            ) {
                constexpr auto m_edges = [](){
                    if constexpr (is_tuple_v<edges_t> && (len_v<edges_t> == 0)) {
                        return nmtools_array<nmtools_static_vector<nm_index_t,0>,0>{};
                    } else {
                        return to_value_v<edges_t>;
                    }
                }();
                constexpr auto m_position = [](){
                    if constexpr (is_tuple_v<position_t> && (len_v<position_t> == 0)) {
                        return nmtools_array<nm_index_t,0>{};
                    } else {
                        return to_value_v<position_t>;
                    }
                }();
                constexpr auto m_spilled = [](){
                    if constexpr (is_tuple_v<spilled_t> && (len_v<spilled_t> == 0)) {
                        return nmtools_array<nm_index_t,0>{};
                    } else {
                        return to_value_v<spilled_t>;
                    }
                }();
                constexpr auto m_roots = [](){
                    if constexpr (is_tuple_v<roots_t> && (len_v<roots_t> == 0)) {
                        return nmtools_array<nm_index_t,0>{};
                    } else {
                        return to_value_v<roots_t>;
                    }
                }();

                constexpr auto m_result = functional::live_intervals(
                    m_edges, m_position, m_spilled, m_roots);

                if constexpr (!has_value(m_result)) {
                    using type = error::LIVE_INTERVALS_INVALID<edges_t,position_t,spilled_t,roots_t>;
                    return as_value_v<type>;
                } else {
                    constexpr auto result = unwrap(m_result);
                    using nmtools::get;
                    using nmtools::len;
                    using nmtools::at;
                    constexpr auto ids_vtype = template_reduce<len(get<0>(result))>([&](auto init, auto index){
                        constexpr auto I = decltype(index)::value;
                        using init_t = type_t<decltype(init)>;
                        using type = append_type_t<init_t,ct<at(get<0>(result),I)>>;
                        return as_value_v<type>;
                    }, as_value_v<nmtools_tuple<>>);
                    constexpr auto starts_vtype = template_reduce<len(get<1>(result))>([&](auto init, auto index){
                        constexpr auto I = decltype(index)::value;
                        using init_t = type_t<decltype(init)>;
                        using type = append_type_t<init_t,ct<at(get<1>(result),I)>>;
                        return as_value_v<type>;
                    }, as_value_v<nmtools_tuple<>>);
                    constexpr auto ends_vtype = template_reduce<len(get<2>(result))>([&](auto init, auto index){
                        constexpr auto I = decltype(index)::value;
                        using init_t = type_t<decltype(init)>;
                        using type = append_type_t<init_t,ct<at(get<2>(result),I)>>;
                        return as_value_v<type>;
                    }, as_value_v<nmtools_tuple<>>);
                    using type = nmtools_tuple<
                        type_t<decltype(ids_vtype)>
                        ,type_t<decltype(starts_vtype)>
                        ,type_t<decltype(ends_vtype)>
                    >;
                    return as_value_v<type>;
                }
            } else {
                constexpr auto NUM_NODES = len_v<edges_t>;
                [[maybe_unused]]
                constexpr auto B_NUM_NODES = max_len_v<edges_t>;

                if constexpr ((NUM_NODES >= 0) && (len_v<position_t> >= 0)
                    && (len_v<position_t> != NUM_NODES)
                ) {
                    using type = error::LIVE_INTERVALS_INVALID<edges_t,position_t,spilled_t,roots_t>;
                    return as_value_v<type>;
                } else if constexpr ((NUM_NODES >= 0) && (len_v<spilled_t> >= 0)
                    && (len_v<spilled_t> != NUM_NODES)
                ) {
                    using type = error::LIVE_INTERVALS_INVALID<edges_t,position_t,spilled_t,roots_t>;
                    return as_value_v<type>;
                } else if constexpr (NUM_NODES >= 0) {
                    using elem_t = nmtools_static_vector<nm_index_t,NUM_NODES>;
                    using type = nmtools_tuple<elem_t,elem_t,elem_t>;
                    return as_value_v<type>;
                } else if constexpr (B_NUM_NODES >= 0) {
                    using elem_t = nmtools_static_vector<nm_index_t,B_NUM_NODES>;
                    using type = nmtools_tuple<elem_t,elem_t,elem_t>;
                    return as_value_v<type>;
                } else {
                    // TODO: use small vector
                    using elem_t = nmtools_list<nm_index_t>;
                    using type = nmtools_tuple<elem_t,elem_t,elem_t>;
                    return as_value_v<type>;
                }
            }
        }();
        using type = type_t<decltype(vtype)>;
    }; // functional::live_intervals_t
} // namespace nmtools::meta

#endif // NMTOOLS_CORE_TRANSFORM_LIVE_INTERVALS_HPP

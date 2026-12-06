#ifndef NMTOOLS_META_BITS_TRAITS_IS_PROGRAM_HPP
#define NMTOOLS_META_BITS_TRAITS_IS_PROGRAM_HPP

#include "nmtools/meta/common.hpp"

namespace nmtools::meta
{
    template <typename T, typename=void>
    struct is_program : false_type {};

    template <typename T>
    struct is_program<T&> : is_program<T> {};

    template <typename T>
    struct is_program<const T> : is_program<T> {};

    template <typename T>
    constexpr inline auto is_program_v = is_program<T>::value;
}

namespace nmtools
{
    using meta::is_program_v;
}

#endif // NMTOOLS_META_BITS_TRAITS_IS_PROGRAM_HPP
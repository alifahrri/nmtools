#ifndef NMTOOLS_META_BITS_TRAITS_IS_INSTRUCTION_HPP
#define NMTOOLS_META_BITS_TRAITS_IS_INSTRUCTION_HPP

#include "nmtools/meta/common.hpp"

namespace nmtools::meta
{
    template <typename T, typename=void>
    struct is_constant_instruction : false_type {};

    template <typename T>
    struct is_constant_instruction<T&> : is_constant_instruction<T> {};

    template <typename T>
    struct is_constant_instruction<const T> : is_constant_instruction<T> {};

    template <typename T>
    constexpr inline auto is_constant_instruction_v = is_constant_instruction<T>::value;

    template <typename T, typename=void>
    struct is_instruction : is_constant_instruction<T> {};

    template <typename T>
    struct is_instruction<const T> : is_instruction<T> {};

    template <typename T>
    struct is_instruction<T&> : is_instruction<T> {};

    template <typename T>
    constexpr inline auto is_instruction_v = is_instruction<T>::value;
}

namespace nmtools
{
    using meta::is_constant_instruction_v;
    using meta::is_instruction_v;
}

#endif // NMTOOLS_META_BITS_TRAITS_IS_INSTRUCTION_HPP
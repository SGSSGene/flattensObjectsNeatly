// SPDX-FileCopyrightText: 2024 Simon Gene Gottlieb
// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once

#include "traits.h"

#include <type_traits>

namespace fon {

// enums with a fixed underlying type (enum class, enum E : int) can hold every value of that
// type; for all others, values outside the range of their enumerators are undefined behavior
template <typename T>
concept has_fixed_underlying_type_v = std::is_enum_v<T>
                                      and requires { T{std::underlying_type_t<T>{}}; };

// converter functions
template <typename T>
    requires (std::is_enum_v<T>)
struct proxy<T> {
    static_assert(has_fixed_underlying_type_v<T>,
                  "fon: enums need a fixed underlying type, e.g. enum E : int { ... } or enum class E { ... }");

    static constexpr void reflect(auto& visitor, auto& self) {
        using UT = std::underlying_type_t<T>;
        auto val = static_cast<UT>(self);
        visitor % val;
        self = T {val};
    }
    static constexpr void reflect(auto& visitor, auto const& self) {
        using UT = std::underlying_type_t<T>;
        auto val = static_cast<UT>(self);
        return visitor % val;
    }
};

}

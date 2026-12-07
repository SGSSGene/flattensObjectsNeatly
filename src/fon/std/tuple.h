// SPDX-FileCopyrightText: 2024 Simon Gene Gottlieb
// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once

#include "../proxy.h"

#include <cstddef>
#include <cstdint>
#include <tuple>

namespace fon {

template <typename ...Args>
struct proxy<std::tuple<Args...>> {
    static constexpr void reflect(auto& visitor, auto& self) {
        reflect_impl<0>(visitor, self);
    }

    template <size_t N>
    static constexpr void reflect_impl(auto& visitor, auto& self) {
        if constexpr (N < sizeof...(Args)) {
            visitor[static_cast<uint64_t>(N)] % std::get<N>(self); // fixed width key for portable binary format
            reflect_impl<N+1>(visitor, self);
        }
    }

};

}

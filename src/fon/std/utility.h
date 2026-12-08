// SPDX-FileCopyrightText: 2024 Simon Gene Gottlieb
// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once

#include "../proxy.h"

#include <utility>

namespace fon {

template <typename T1, typename T2>
struct proxy<std::pair<T1, T2>> {
    // the keys are ints (unlike std::tuple's uint64_t); kept for compatibility with existing
    // binary data, which is only portable if int has the same size everywhere
    static_assert(sizeof(int) == 4, "fon: std::pair keys are stored as int, which is expected to be 32bit");

    static constexpr void reflect(auto& visitor, auto& self) {
        visitor[0] % self.first;
        visitor[1] % self.second;
    }
};

}

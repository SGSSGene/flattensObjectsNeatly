// SPDX-FileCopyrightText: 2024 Simon Gene Gottlieb
// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once

#include "../proxy.h"

#include <filesystem>
#include <string>

namespace fon {

template <>
struct proxy<std::filesystem::path> {
    // paths are stored as UTF-8 strings, independent of the native encoding (on POSIX, u8string()
    // returns the native bytes unchanged, which need not be valid UTF-8)
    static void reflect(auto& visitor, auto& self) {
        std::string str;
        visitor % str;
        self = std::filesystem::path{std::u8string{str.begin(), str.end()}};
    }

    static void reflect(auto& visitor, auto const& self) {
        auto u8str = self.u8string();
        std::string str{u8str.begin(), u8str.end()};
        visitor % str;
    }
};

}

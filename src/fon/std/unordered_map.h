// SPDX-FileCopyrightText: 2024 Simon Gene Gottlieb
// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once

#include "../proxy.h"

#include <cstddef>
#include <stdexcept>
#include <unordered_map>
#include <utility>

namespace fon {

template <typename Key, typename Value, typename ...Args>
struct proxy<std::unordered_map<Key, Value, Args...>> {
    static constexpr void reflect(auto& visitor, auto& self) {
        size_t totalCount {};
        visitor % fon::Map{[&](size_t len) { // init write
            totalCount = len;
            self.clear();
        }, [&](auto& cb) { // write each element
            for (size_t i{0}; i < totalCount; ++i) {
                auto key   = getEmpty<Key>();
                auto value = getEmpty<Value>();
                cb(key, value);
                if (!self.try_emplace(std::move(key), std::move(value)).second) {
                    throw std::runtime_error("duplicate key in map");
                }
            }
        }};
    }

    static constexpr void reflect(auto& visitor, auto const& self) {
        visitor % fon::Map{[&]() { // init read
            return self.size();
        }, [&](auto& cb) { // read each element
            for (auto const& [key, value] : self) {
                cb(key, value);
            }
        }};
    }
};

}

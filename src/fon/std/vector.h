// SPDX-FileCopyrightText: 2024 Simon Gene Gottlieb
// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once

#include "../proxy.h"

#include <cstddef>
#include <vector>

namespace fon {

template <typename T, typename ...Args>
struct proxy<std::vector<T, Args...>> {
    static constexpr void reflect(auto& visitor, auto& self) {
        visitor % fon::List{[&](size_t len) { // init write
            self.clear();
            self.reserve(len);
            for (size_t i{0}; i < len; ++i) {
                self.emplace_back(getEmpty<T>());
            }
        }, [&](auto& cb) { // write each element
            for (size_t i{0}; i < self.size(); ++i) {
                cb(i, self[i]);
            }
        }};
    }

    static constexpr void reflect(auto& visitor, auto const& self) {
        visitor % fon::List{[&]() { // init read
            return self.size();
        }, [&](auto& cb) { // read each element
            for (size_t i{0}; i < self.size(); ++i) {
                cb(i, self[i]);
            }
        }};
    }
};


// std::vector<bool> does not provide references to its elements
template <typename ...Args>
struct proxy<std::vector<bool, Args...>> {
    static constexpr void reflect(auto& visitor, auto& self) {
        visitor % fon::List{[&](size_t len) { // init write
            self.clear();
            self.resize(len);
        }, [&](auto& cb) { // write each element
            for (size_t i{0}; i < self.size(); ++i) {
                bool value{};
                cb(i, value);
                self[i] = value;
            }
        }};
    }

    static constexpr void reflect(auto& visitor, auto const& self) {
        visitor % fon::List{[&]() { // init read
            return self.size();
        }, [&](auto& cb) { // read each element
            for (size_t i{0}; i < self.size(); ++i) {
                bool value = self[i];
                cb(i, value);
            }
        }};
    }
};

}

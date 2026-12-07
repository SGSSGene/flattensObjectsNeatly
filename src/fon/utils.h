// SPDX-FileCopyrightText: 2024 Simon Gene Gottlieb
// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once

#include "Visitor.h"
#include "traits.h"

#include <array>
#include <limits>
#include <stdexcept>
#include <string>
#include <string_view>
#include <type_traits>
#include <vector>

namespace fon {

template<class... Ts> struct overloaded : Ts... { using Ts::operator()...; };

namespace detail {
// converts a map or struct key into a path element used by fon::filter
template <typename Key>
auto to_path_element(Key const& key) -> std::string {
    if constexpr (std::is_arithmetic_v<Key>) {
        return std::to_string(key);
    } else if constexpr (std::is_constructible_v<std::string, Key const&>) {
        return std::string{key};
    } else {
        []<bool flag = false>() {
            static_assert(flag, "fon: key type can not be converted to a path element (filter)");
        }();
        return {};
    }
}

#ifdef __SIZEOF_INT128__
// conversion of 128bit integers from and to decimal strings
template <typename T>
requires (std::is_same_v<T, __int128_t>
         || std::is_same_v<T, __uint128_t>)
auto to_string(T v) -> std::string {
    if (v == 0) {
        return "0";
    }
    bool sign = false;
    if constexpr (std::is_signed_v<T> || std::is_same_v<T, __int128_t>) {
        sign = (v < 0);
    }

    // 39 digits + sign + '\0'
    auto buffer = std::array<char, 41>{};
    auto ptr = &buffer[40];
    *ptr = '\0';
    while (v != 0) {
        *--ptr = '0' + std::abs(int(v % 10));
        v = v / 10;
    }
    if (sign) {
        --ptr;
        *ptr = '-';
    }
    return std::string{ptr};
}
template <typename T>
requires (std::is_same_v<T, __int128_t>
         || std::is_same_v<T, __uint128_t>)
auto from_string(std::string_view s) -> T {
    auto fail = [&]() {
        throw std::runtime_error("invalid 128bit integer \"" + std::string{s} + "\"");
    };
    T v{0};

    bool sign = false;
    auto iter = s.begin();
    auto end  = s.end();
    if (iter != end and *iter == '-') {
        if constexpr (std::is_same_v<T, __uint128_t>) {
            fail();
        }
        sign = true;
        ++iter;
    }
    if (iter == end) {
        fail();
    }
    // accumulate negative values directly, -min() is not representable
    while (iter != end) {
        if (*iter < '0' or *iter > '9') {
            fail();
        }
        auto d = static_cast<T>(*iter - '0');
        if constexpr (std::is_same_v<T, __int128_t>) {
            if (sign) {
                if (v < (std::numeric_limits<T>::min() + d) / 10) {
                    fail();
                }
                v = v * 10 - d;
                ++iter;
                continue;
            }
        }
        if (v > (std::numeric_limits<T>::max() - d) / 10) {
            fail();
        }
        v = v * 10 + d;
        ++iter;
    }
    return v;
}
#endif
}

template <typename Target, typename CB, typename T>
void filter(CB cb, T const& t) {
    std::vector<std::string> keys;
    fon::visit([&]<typename Visitor, typename ValueT>(Visitor& visitor, ValueT& obj) {

        if constexpr (std::is_same_v<ValueT, Target const>
                      || std::is_same_v<ValueT, Target>
                      || std::is_base_of_v<Target, ValueT>
                      || std::is_base_of_v<Target const, ValueT>) {
            //!TODO How can we do this without const_cast and breaking many rules :-(
            cb(keys, const_cast<Target&>(static_cast<Target const&>(obj)));
        } else if constexpr (std::is_arithmetic_v<ValueT>
                      or std::is_same_v<std::string, std::remove_const_t<ValueT>>) {
            // leaf
        } else if constexpr (fon::has_list_adapter_v<ValueT>) {
            auto adapter = fon::list_adapter{obj};
            adapter.visit([&](size_t key, auto& value) {
                keys.emplace_back(std::to_string(key));
                visitor % value;
                keys.pop_back();
            });
        } else if constexpr (fon::has_map_adapter_v<ValueT>) {
            auto adapter = fon::map_adapter{obj};
            adapter.visit([&](auto& key, auto& value) {
                visitor % key;
                keys.emplace_back(detail::to_path_element(key));
                visitor % value;
                keys.pop_back();
            });
        } else if constexpr (fon::has_struct_adapter_v<ValueT>) {
            auto adapter = fon::struct_adapter{obj};
            adapter.visit([&](auto& key, auto& value) {
                visitor % key;

                keys.emplace_back(detail::to_path_element(key));
                visitor % value;
                keys.pop_back();
            }, [&](auto& value) {
                visitor % value;
            });
        } else if constexpr (std::is_pointer_v<ValueT>) {
            // leaf
        } else {
            []<bool flag = false>() {
                static_assert(fon::has_reflect_v<ValueT>, "fon: reflect or proxy missing (filter)");
            }();
        }
    }, t);
}

}

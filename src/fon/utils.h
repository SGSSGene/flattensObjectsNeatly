// SPDX-FileCopyrightText: 2024 Simon Gene Gottlieb
// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once

#include "Visitor.h"
#include "traits.h"

#include <array>
#include <charconv>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <limits>
#include <memory>
#include <stdexcept>
#include <string>
#include <string_view>
#include <type_traits>
#include <typeindex>
#include <typeinfo>
#include <unordered_map>
#include <unordered_set>
#include <utility>
#include <vector>

namespace fon {

template<class... Ts> struct overloaded : Ts... { using Ts::operator()...; };

namespace detail {
// escapes '~' and '/' like JSON Pointer (RFC 6901), so joined paths are unique
inline auto escape_path_element(std::string_view element) -> std::string {
    auto result = std::string{};
    result.reserve(element.size());
    for (auto c : element) {
        if (c == '~') {
            result += "~0";
        } else if (c == '/') {
            result += "~1";
        } else {
            result += c;
        }
    }
    return result;
}

// converts a map or struct key into a path element used by fon::filter
template <typename Key>
auto to_path_element(Key const& key) -> std::string {
    if constexpr (std::is_floating_point_v<Key>) {
        // shortest representation that reads back exactly (std::to_string rounds to 6 decimals)
        auto buffer = std::array<char, 64>{};
        auto [end, ec] = std::to_chars(buffer.data(), buffer.data() + buffer.size(), key);
        return std::string{buffer.data(), end};
    } else if constexpr (std::is_arithmetic_v<Key>) {
        return std::to_string(key);
    } else if constexpr (std::is_constructible_v<std::string, Key const&>) {
        return escape_path_element(std::string{key});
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

// types a backend stores as a whole (e.g. Json::Value), filter does not look inside them
template <typename T>
constexpr bool is_opaque_v = false;

// elements that can serve as their own path element (independent of the iteration order)
template <typename T>
constexpr bool is_path_key_v = std::is_integral_v<T> or std::is_same_v<T, std::string>;

template <typename T>
constexpr bool is_unordered_set_v = false;
template <typename ...Args>
constexpr bool is_unordered_set_v<std::unordered_set<Args...>> = true;

template <typename T>
constexpr bool is_keyed_unordered_set_v = false;
template <typename T, typename ...Args>
constexpr bool is_keyed_unordered_set_v<std::unordered_set<T, Args...>> = is_path_key_v<T>;
}

// calls cb(keys, Target const& obj) for every object inside t that is a Target
// (or derived from it), keys being the path to the object.
// Elements of a std::unordered_set are addressed by their value if possible, since
// their position changes when the set is rebuilt. If StableOnly is set, elements
// without such a key are skipped, as no path to them survives a round trip.
template <typename Target, bool StableOnly = false, typename CB, typename T>
void filter(CB cb, T const& t) {
    std::vector<std::string> keys;
    fon::visit([&]<typename Visitor, typename ValueT>(Visitor& visitor, ValueT const& obj) {

        using PlainTarget = std::remove_const_t<Target>;
        constexpr bool isTarget = std::is_same_v<ValueT, PlainTarget>
                                  || std::is_base_of_v<PlainTarget, ValueT>;
        if constexpr (isTarget) {
            cb(keys, static_cast<Target const&>(obj));
        }
        // continue into the object, it might contain further targets (e.g. recursive types)
        if constexpr (std::is_arithmetic_v<ValueT>
                      or std::is_same_v<std::string, std::remove_const_t<ValueT>>) {
            // leaf
        } else if constexpr (detail::is_keyed_unordered_set_v<ValueT>) {
            for (auto const& value : obj) {
                keys.emplace_back(detail::to_path_element(value));
                visitor % value;
                keys.pop_back();
            }
        } else if constexpr (StableOnly and detail::is_unordered_set_v<ValueT>) {
            // no stable path to these elements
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
        } else if constexpr (std::is_pointer_v<ValueT> or isTarget or detail::is_opaque_v<ValueT>) {
            // leaf (targets without reflect, e.g. Json::Value, are not entered)
        } else {
            []<bool flag = false>() {
                static_assert(fon::has_reflect_v<ValueT>, "fon: reflect or proxy missing (filter)");
            }();
        }
    }, t);
}


namespace detail {

inline auto join_path(std::vector<std::string> const& keys) -> std::string {
    std::string path;
    for (auto const& k : keys) {
        path += "/" + k;
    }
    return path;
}

// pushes a path element for the lifetime of the guard (used for error messages)
struct PathGuard final {
    std::vector<std::string>& path;

    PathGuard(std::vector<std::string>& path, std::string element)
        : path{path}
    {
        path.push_back(std::move(element));
    }
    PathGuard(PathGuard const&) = delete;
    auto operator=(PathGuard const&) -> PathGuard& = delete;
    ~PathGuard() {
        path.pop_back();
    }
};

// Serialization: maps addresses to their paths inside root.
// The paths for one pointer type are collected with a single traversal.
template <typename Root>
struct PointerPaths {
    Root const& root;
    std::unordered_map<std::type_index, std::shared_ptr<void>> cache{};

    // returns nullptr if ptr does not point into root
    template <typename UT>
    auto find(UT const* ptr) -> std::string const* {
        using Map = std::unordered_map<void const*, std::string>;
        auto& entry = cache[typeid(UT*)];
        if (!entry) {
            auto map = std::make_shared<Map>();
            fon::filter<UT, /*StableOnly=*/true>([&](auto& keys, auto& obj) {
                map->try_emplace(static_cast<void const*>(&obj), join_path(keys));
            }, root);
            entry = map;
        }
        auto const& map = *static_cast<Map const*>(entry.get());
        auto iter = map.find(static_cast<void const*>(ptr));
        return iter != map.end() ? &iter->second : nullptr;
    }
};

// deserialize<T>(input) returns its result by value. Small trivially copyable types are returned
// in registers (x86-64, AArch64, RISC-V: up to two pointers in size), so the result is always a
// copy and pointers into the object itself would dangle. Others rely on copy elision.
template <typename T>
constexpr bool returned_in_registers_v = std::is_trivially_copyable_v<T> and sizeof(T) <= 2 * sizeof(void*);

[[noreturn]] inline void throw_pointer_into_root() {
    throw std::runtime_error("error deserializing (a raw pointer points into the loaded object itself, "
                             "which can not be returned by value; use deserialize(input, out) instead)");
}

// Deserialization: raw pointers are set to a unique placeholder (the pointer
// might live in a temporary that is copied into its final place) and are
// resolved after deserialization with two traversals per pointer type.
template <typename Root>
struct PointerFixups {
    Root& root; // not const: the const_casts below only touch objects inside root
    static_assert(!std::is_const_v<Root>, "fon: pointers can only be fixed in a non-const root");
    size_t nextPlaceholder{1};
    bool targetsRoot{false}; // a pointer was set to the root object or one of its direct members
    std::unordered_map<std::type_index, std::shared_ptr<void>> pending{};
    std::vector<std::function<void()>> resolvers{};

    template <typename Ptr>
    void add(Ptr& obj, std::string path) {
        using Map = std::unordered_map<std::uintptr_t, std::string>; // placeholder -> path
        auto& entry = pending[typeid(Ptr)];
        if (!entry) {
            auto map = std::make_shared<Map>();
            entry = map;
            resolvers.push_back([this, map]() {
                using UT = std::remove_pointer_t<Ptr>;
                auto targets = std::unordered_map<std::string, Ptr>{};
                fon::filter<UT, /*StableOnly=*/true>([&]<typename Obj>(auto& keys, Obj const& target) {
                    targets.try_emplace(join_path(keys), &const_cast<Obj&>(target));
                }, root);
                fon::filter<Ptr>([&](auto& /*keys*/, Ptr const& ptr) {
                    auto iter = map->find(reinterpret_cast<std::uintptr_t>(ptr));
                    if (iter != map->end()) {
                        auto target = targets.find(iter->second);
                        if (target == targets.end()) {
                            throw std::runtime_error("error deserializing (pointer target \"" + iter->second + "\" not found)");
                        }
                        const_cast<Ptr&>(ptr) = target->second;
                        // inside the storage of root itself, not in memory owned by it (e.g. vector elements)
                        auto addr  = static_cast<void const*>(target->second);
                        auto first = static_cast<void const*>(std::addressof(root));
                        auto last  = static_cast<void const*>(std::addressof(root) + 1);
                        if (!std::less<>{}(addr, first) and std::less<>{}(addr, last)) {
                            targetsRoot = true;
                        }
                    }
                }, root);
            });
        }
        auto placeholder = static_cast<std::uintptr_t>(nextPlaceholder++);
        static_cast<Map*>(entry.get())->try_emplace(placeholder, std::move(path));
        obj = reinterpret_cast<Ptr>(placeholder);
    }

    void resolve() {
        for (auto& r : resolvers) {
            r();
        }
    }
};

}

}

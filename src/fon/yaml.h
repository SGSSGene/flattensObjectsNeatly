// SPDX-FileCopyrightText: 2024 Simon Gene Gottlieb
// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once

#include "Visitor.h"
#include "proxy.h"
#include "traits.h"
#include "utils.h"

#include <algorithm>
#include <charconv>
#include <cstddef>
#include <cstdint>
#include <exception>
#include <limits>
#include <stdexcept>
#include <string>
#include <string_view>
#include <type_traits>
#include <utility>
#include <vector>
#include <yaml-cpp/yaml.h>

template <>
inline constexpr bool fon::detail::is_opaque_v<YAML::Node> = true;

namespace fon::yaml {

namespace details {

template <typename T>
auto serialize(T const& _input) -> YAML::Node {
    auto& input = _input;

    YAML::Node top;

    auto pointerPaths = fon::detail::PointerPaths<T>{_input};

    fon::visit([&]<typename Visitor, typename ValueT>(Visitor& visitor, ValueT const& obj) {

        auto stackVisit = [&](auto& obj) {
            YAML::Node a = top;
            top.reset();
            visitor % obj;
            YAML::Node b = top;
            top.reset(a);
            return b;
        };

        // Interpret int8_t and uint8_t as ints not chars
        if constexpr (std::is_same_v<ValueT, int8_t>
                    or std::is_same_v<ValueT, uint8_t>) {
            top = static_cast<int16_t>(obj);
        } else if constexpr (std::is_same_v<ValueT, wchar_t>
                             or std::is_same_v<ValueT, char8_t>
                             or std::is_same_v<ValueT, char16_t>
                             or std::is_same_v<ValueT, char32_t>) {
            // yaml-cpp has no conversion for these, store them as integers (like json)
            top = static_cast<int64_t>(obj);
#ifdef __SIZEOF_INT128__
        } else if constexpr (std::is_same_v<ValueT, __int128_t>
                             or std::is_same_v<ValueT, __uint128_t>) {
            top = fon::detail::to_string(obj);
#endif
        } else if constexpr (std::is_arithmetic_v<ValueT>
                      or std::is_same_v<std::string, ValueT>
                      or std::is_same_v<YAML::Node, ValueT>) {
            top = obj;
        } else if constexpr (std::is_same_v<ValueT, std::string_view>
                            or std::is_same_v<ValueT, char const*>) {
            top = std::string{obj};
        } else if constexpr (fon::has_list_adapter_v<ValueT>) {
            auto adapter = fon::list_adapter{obj};
            adapter.visit([&](size_t /*key*/, auto& value) {
                auto right = stackVisit(value);
                top.push_back(right);
            });
        } else if constexpr (fon::has_map_adapter_v<ValueT>) {
            auto adapter = fon::map_adapter{obj};
            adapter.visit([&](auto& key, auto& value) {
                auto left  = stackVisit(key);
                auto right = stackVisit(value);
                top[left] = right;
            });
        } else if constexpr (fon::has_struct_adapter_v<ValueT>) {
            auto adapter = fon::struct_adapter{obj};
            adapter.visit([&](auto& key, auto& value) {
                auto left  = stackVisit(key);
                auto right = stackVisit(value);
                top[left] = right;
            }, [&](auto& value) {
                top = stackVisit(value);
            });
        } else if constexpr (std::is_pointer_v<ValueT>) {
            if (obj == nullptr) {
                return; // stored as null
            }
            auto key = pointerPaths.find(obj);
            if (!key) {
                throw std::runtime_error("error serializing (pointer to object outside of serialized data)");
            }
            top = *key;
        } else {
            []<bool flag = false>() {
                static_assert(fon::has_reflect_v<ValueT>, "fon: reflect or proxy missing (serialization)");
            }();
        }
    }, input);

    return top;
}


struct yaml_error : std::runtime_error {
    // node positions are only known if the node was parsed from text
    yaml_error(std::string s, YAML::Node const& node)
        : runtime_error(node.Mark().is_null()
                        ? s
                        : s + " in line " + std::to_string(node.Mark().line) + ":" + std::to_string(node.Mark().column) + " (" + std::to_string(node.Mark().pos) + ")")
    {}
};

struct StackGuard final {
    std::vector<YAML::Node>& stack;

    StackGuard(std::vector<YAML::Node>& stack, YAML::Node n)
        : stack{stack}
    {
        stack.push_back(n);
    }
    void reset(YAML::Node n) {
        stack.pop_back();
        stack.push_back(n);
    }
    ~StackGuard() {
        stack.pop_back();
    }
};

// loads into res, returns true if a raw pointer was set to point into res itself
template <typename T>
auto load(YAML::Node root, T& res, fon::keys keyMode) -> bool {
    std::vector<YAML::Node> nodeStack{root};

    auto pointerFixups = fon::detail::PointerFixups<T>{res};
    auto path = std::vector<std::string>{}; // path of the current node, for error messages
    fon::visit([&]<typename Visitor, typename ValueT>(Visitor& visitor, ValueT& obj) {
        // const: the non-const operator[] would modify the caller's input (e.g. turn null into a map)
        YAML::Node const top = nodeStack.back();

        if (not top.IsDefined()) {
            return;
        }
        if constexpr (std::is_pointer_v<ValueT>) {
            if (top.IsNull()) {
                obj = nullptr;
                return;
            }
        }

        try {
            if constexpr (std::is_same_v<YAML::Node, ValueT>) {
                obj = top;
            } else if constexpr (std::is_arithmetic_v<ValueT>
                      or std::is_same_v<std::string, ValueT>) {
                if constexpr (std::is_same_v<ValueT, int8_t>
                              or std::is_same_v<ValueT, uint8_t>
                              or std::is_same_v<ValueT, int16_t>
                              or std::is_same_v<ValueT, uint16_t>
                              or std::is_same_v<ValueT, int32_t>
                              or std::is_same_v<ValueT, uint32_t>
                              or std::is_same_v<ValueT, wchar_t>
                              or std::is_same_v<ValueT, char8_t>
                              or std::is_same_v<ValueT, char16_t>
                              or std::is_same_v<ValueT, char32_t>) {
                    auto v = top.template as<int64_t>();
                    if (v < std::numeric_limits<ValueT>::min() or v > std::numeric_limits<ValueT>::max()) {
                        throw std::runtime_error("value out of range");
                    }
                    obj = static_cast<ValueT>(v);
#ifdef __SIZEOF_INT128__
                } else if constexpr (std::is_same_v<ValueT, __int128_t>
                                     or std::is_same_v<ValueT, __uint128_t>) {
                    obj = fon::detail::from_string<ValueT>(top.as<std::string>());
#endif
                } else if constexpr (std::is_same_v<ValueT, std::string>) {
                    // yaml-cpp converts null nodes to the string "null"
                    if (!top.IsScalar()) {
                        throw std::runtime_error("expected a string");
                    }
                    obj = top.Scalar();
                } else {
                    // !TODO no check, we just hope it works
                    obj = top.template as<ValueT>();
                }
            } else if constexpr (fon::has_list_adapter_v<ValueT>) {
                // empty lists are saved as null
                if (!top.IsSequence() and !top.IsNull()) {
                    throw std::runtime_error("expected a sequence");
                }
                auto adapter = fon::list_adapter<ValueT>{obj, top.size()};
                adapter.visit([&](size_t idx, auto& value) {
                    auto g = StackGuard{nodeStack, top[idx]};
                    auto p = fon::detail::PathGuard{path, std::to_string(idx)};
                    visitor % value;
                });
            } else if constexpr (fon::has_map_adapter_v<ValueT>) {
                // empty maps are saved as null
                if (!top.IsMap() and !top.IsNull()) {
                    throw std::runtime_error("expected a map");
                }
                auto adapter = fon::map_adapter<ValueT>{obj, top.size()};
                auto iter = top.begin();
                adapter.visit([&](auto& key, auto& value) {
                    auto p = fon::detail::PathGuard{path, iter->first.Scalar()};
                    auto g = StackGuard{nodeStack, iter->first};
                    visitor % key;
                    g.reset(iter->second);
                    visitor % value;
                    ++iter;
                });
            } else if constexpr (fon::has_struct_adapter_v<ValueT>) {
                auto adapter = fon::struct_adapter{obj};
                auto knownKeys = std::vector<std::string>{};
                bool forwarded{false}; // proxies forwarding to another representation (e.g. std::map) have no keys of their own
                adapter.visit([&](auto& key, auto& value) {
                    //!TODO
                    //!WORKAROUND for bug: https://github.com/jbeder/yaml-cpp/issues/979
                    // the key as string, its scalar value (not its yaml text, which may be quoted)
                    auto fakeKey = [&]() {
                        auto keyNode = serialize(key);
                        if (keyNode.IsScalar()) {
                            return keyNode.Scalar();
                        }
                        YAML::Emitter emit;
                        emit << keyNode;
                        return std::string{emit.c_str()};
                    }();
                    // sequences are accepted for integer keys (e.g. std::tuple), looked up by index
                    auto child = [&]() -> YAML::Node {
                        if (top.IsSequence()) {
                            size_t idx{};
                            auto last = fakeKey.data() + fakeKey.size();
                            auto [ptr, ec] = std::from_chars(fakeKey.data(), last, idx);
                            if (ec == std::errc{} and ptr == last and idx < top.size()) {
                                return top[idx];
                            }
                        }
                        return top[fakeKey]; // undefined if missing
                    }();
                    if (keyMode == fon::keys::strict) {
                        if (!child.IsDefined()) {
                            throw std::runtime_error("missing key \"" + fakeKey + "\"");
                        }
                        knownKeys.push_back(fakeKey);
                    }
                    auto g = StackGuard{nodeStack, child};
                    auto p = fon::detail::PathGuard{path, fakeKey};
                    visitor % value;
                }, [&](auto& value) {
                    forwarded = true;
                    visitor % value;
                });
                if (keyMode == fon::keys::strict and !forwarded) {
                    if (top.IsMap()) {
                        auto seenKeys = std::vector<std::string>{};
                        for (auto const& entry : top) {
                            auto name = entry.first.Scalar();
                            if (std::find(knownKeys.begin(), knownKeys.end(), name) == knownKeys.end()) {
                                throw std::runtime_error("unknown key \"" + name + "\"");
                            }
                            // yaml-cpp keeps duplicate keys, lookups find the first one
                            if (std::find(seenKeys.begin(), seenKeys.end(), name) != seenKeys.end()) {
                                throw std::runtime_error("duplicate key \"" + name + "\"");
                            }
                            seenKeys.push_back(std::move(name));
                        }
                    } else if (top.IsSequence()) {
                        if (top.size() > knownKeys.size()) {
                            throw std::runtime_error("unknown key \"" + std::to_string(knownKeys.size()) + "\"");
                        }
                    } else if (!top.IsNull()) {
                        // structs with keys already reported a missing key, this is one without keys (saved as null)
                        throw std::runtime_error("expected a map");
                    }
                }
            } else if constexpr (std::is_pointer_v<ValueT>) {
                std::string key = top.as<std::string>();
                pointerFixups.add(obj, std::move(key));
            } else {
                []<bool flag = false>() {
                    static_assert(fon::has_reflect_v<ValueT>, "fon: reflect or proxy missing (deserialization)");
                }();
            }
        } catch(yaml_error const&) {
            throw;
        } catch(std::exception const& e) {
            std::throw_with_nested(yaml_error("error reading yaml at \"" + fon::detail::join_path(path) + "\": " + e.what(), top));
        } catch(...) {
            std::throw_with_nested(yaml_error("error reading yaml at \"" + fon::detail::join_path(path) + "\"", top));
        }
    }, res);

    // add missing pointers
    pointerFixups.resolve();

    return pointerFixups.targetsRoot;
}

// loads into an existing object, raw pointers may point to out and its members
// if it throws, out is partially loaded and its raw pointers may be invalid: assign it before use
template <typename T>
void deserialize(YAML::Node root, T& out, fon::keys keyMode = fon::keys::strict) {
    load(std::move(root), out, keyMode);
}

template <typename T>
auto deserialize(YAML::Node root, fon::keys keyMode = fon::keys::strict) -> T {
    auto res = getEmpty<T>();
    if (load(std::move(root), res, keyMode) and fon::detail::returned_in_registers_v<T>) {
        fon::detail::throw_pointer_into_root();
    }
    return res;
}

}

using details::serialize;
using details::deserialize;

}

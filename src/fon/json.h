// SPDX-FileCopyrightText: 2024 Simon Gene Gottlieb
// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once

#include "Visitor.h"
#include "proxy.h"
#include "traits.h"
#include "utils.h"

#include <algorithm>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <exception>
#include <json/json.h>
#include <limits>
#include <memory>
#include <stdexcept>
#include <string>
#include <string_view>
#include <type_traits>
#include <utility>
#include <vector>

template <>
inline constexpr bool fon::detail::is_opaque_v<Json::Value> = true;

namespace fon::json {

namespace detail {

template <typename Key>
auto to_json_key(Key const& key) -> std::string {
    if constexpr (std::is_same_v<Key, std::string>
                or std::is_same_v<Key, std::string_view>
                or std::is_same_v<Key, char const*>) {
        return key;
    } else if constexpr (std::is_arithmetic_v<Key>) {
        return std::to_string(key);
    } else {
        []<bool flag = false>() {
            static_assert(flag, "unknow type for key");
        }();
    }
    return "";
}



// json member names are strings, keys that are not saved as strings
// (numbers, structs, ...) are stored as compact json text
inline auto to_member_name(Json::Value const& key) -> std::string {
    if (key.isString()) {
        return key.asString();
    }
    auto builder = Json::StreamWriterBuilder{};
    builder["indentation"] = "";
    return Json::writeString(builder, key);
}

template <typename T>
auto serialize(T const& _input) -> Json::Value {
    auto& input = _input;

    Json::Value top;

    auto pointerPaths = fon::detail::PointerPaths<T>{_input};

    fon::visit([&]<typename Visitor, typename ValueT>(Visitor& visitor, ValueT const& obj) {

        // visits obj with an empty top and returns the result, without copying the parent
        auto stackVisit = [&](auto& obj) {
            Json::Value parent;
            parent.swap(top);
            visitor % obj;
            Json::Value child;
            child.swap(top);
            top.swap(parent);
            return child;
        };

        // Interpret int8_t and uint8_t as ints not chars
        if constexpr (std::is_same_v<ValueT, int8_t>
                    or std::is_same_v<ValueT, uint8_t>) {
            top = static_cast<int16_t>(obj);
#ifdef __SIZEOF_INT128__
        } else if constexpr (std::is_same_v<ValueT, __int128_t>
                             or std::is_same_v<ValueT, __uint128_t>) {
            // Json::Value has no 128bit integers, store them as string
            top = fon::detail::to_string(obj);
#endif
        } else if constexpr (std::is_arithmetic_v<ValueT>
                      or std::is_same_v<std::string, ValueT>
                      or std::is_same_v<Json::Value, ValueT>) {
            if constexpr (std::is_integral_v<ValueT> and not std::is_same_v<ValueT, bool>) {
                // Json::Value has no constructor for every integer type (e.g. long on
                // 32-bit or Windows, long long, char), convert to 64bit explicitly
                static_assert(sizeof(ValueT) <= sizeof(int64_t), "integer type too large for json");
                if constexpr (std::is_signed_v<ValueT>) {
                    top = Json::Int64(obj);
                } else {
                    top = Json::UInt64(obj);
                }
            } else if constexpr (std::is_floating_point_v<ValueT>) {
                static_assert(!std::is_same_v<ValueT, long double>, "fon: long double is not supported by json (jsoncpp stores doubles), use double");
                // json has no NaN/infinity (jsoncpp writes NaN as null), store them as strings
                if (std::isnan(obj)) {
                    top = "NaN";
                } else if (std::isinf(obj)) {
                    top = obj > 0 ? "Infinity" : "-Infinity";
                } else {
                    top = obj;
                }
            } else {
                top = obj;
            }
        } else if constexpr (std::is_same_v<ValueT, std::string_view>
                            or std::is_same_v<ValueT, char const*>) {
            top = std::string{obj};
        } else if constexpr (fon::has_list_adapter_v<ValueT>) {
            auto adapter = fon::list_adapter{obj};
            top = Json::arrayValue;
            adapter.visit([&](size_t /*key*/, auto& value) {
                auto right = stackVisit(value);
                top.append(std::move(right));
            });
        } else if constexpr (fon::has_map_adapter_v<ValueT>) {
            auto adapter = fon::map_adapter{obj};
            top = Json::objectValue;
            adapter.visit([&](auto& key, auto& value) {
                auto left  = stackVisit(key);
                auto right = stackVisit(value);
                top[to_member_name(left)] = std::move(right);
            });
        } else if constexpr (fon::has_struct_adapter_v<ValueT>) {
            auto adapter = fon::struct_adapter{obj};
            top = Json::objectValue;
            adapter.visit([&](auto& key, auto& value) {
                auto right = stackVisit(value);
                top[to_json_key(key)] = std::move(right);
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


struct json_error : std::runtime_error {
    // node offsets are only known if the node was parsed from text
    json_error(std::string s, Json::Value const& node)
        : runtime_error{node.getOffsetLimit() > 0
                        ? s + " (offset " + std::to_string(node.getOffsetStart()) + ")"
                        : s}
    {}
};

// keeps pointers to the visited nodes, the nodes must outlive the guard
struct StackGuard final {
    std::vector<Json::Value const*>& stack;

    StackGuard(std::vector<Json::Value const*>& stack, Json::Value const& n)
        : stack{stack}
    {
        stack.push_back(&n);
    }
    StackGuard(std::vector<Json::Value const*>& stack, Json::Value&& n) = delete;
    void reset(Json::Value const& n) {
        stack.pop_back();
        stack.push_back(&n);
    }
    void reset(Json::Value&& n) = delete;
    ~StackGuard() {
        stack.pop_back();
    }
};

// loads into res, returns true if a raw pointer was set to point into res itself
template <typename T>
auto load(Json::Value const& root, T& res, fon::keys keyMode) -> bool {
    // nullSingleton marks missing keys, a root that is the singleton (e.g. doc["missing"] of a
    // const doc) is an explicit null instead
    auto const explicitNull = Json::Value{};
    std::vector<Json::Value const*> nodeStack{&root != &Json::Value::nullSingleton() ? &root : &explicitNull};

    auto pointerFixups = fon::detail::PointerFixups<T>{res};
    auto path = std::vector<std::string>{}; // path of the current node, for error messages
    fon::visit([&]<typename Visitor, typename ValueT>(Visitor& visitor, ValueT& obj) {
        auto const& top = *nodeStack.back();

        if (top.isNull()) {
            // an explicit null, not a missing key (which yields nullSingleton)
            bool const isExplicit = &top != &Json::Value::nullSingleton();
            bool skip = true;
            if constexpr (std::is_pointer_v<ValueT>) {
                if (isExplicit) {
                    obj = nullptr;
                }
            } else if constexpr (std::is_same_v<ValueT, Json::Value>) {
                if (isExplicit) {
                    obj = top;
                }
            } else if constexpr (fon::has_struct_adapter_v<ValueT>
                                 and !fon::has_list_adapter_v<ValueT>
                                 and !fon::has_map_adapter_v<ValueT>) {
                // strict: a null struct is checked for its keys below (proxies forward to
                // the next visit, e.g. std::optional, which still accepts null)
                skip = !(isExplicit and keyMode == fon::keys::strict);
            } else if constexpr (std::is_arithmetic_v<ValueT> or std::is_same_v<ValueT, std::string>) {
                // strict: null is not a value of a scalar, the type check below reports it
                skip = !(isExplicit and keyMode == fon::keys::strict);
            }
            if (skip) {
                return;
            }
        }

        try {
            if constexpr (std::is_same_v<Json::Value, ValueT>) {
                obj = top;
            } else if constexpr (std::is_arithmetic_v<ValueT>
                      or std::is_same_v<std::string, ValueT>) {
                // jsoncpp's as*() convert between types (e.g. 2.7 -> 2), check the type first
                auto requireType = [&](bool ok, char const* expected) {
                    if (!ok) {
                        throw std::runtime_error(std::string{"expected "} + expected);
                    }
                };
                if constexpr (std::is_same_v<ValueT, bool>) {
                    requireType(top.isBool(), "a boolean");
                    obj = top.asBool();
                } else if constexpr (std::is_integral_v<ValueT>
                                     and sizeof(ValueT) < sizeof(int64_t)) {
                    // all smaller integer types, including char, wchar_t, char8_t, ...
                    requireType(top.isInt64(), "an integer");
                    auto v = top.asInt64();
                    if (v < std::numeric_limits<ValueT>::min() or v > std::numeric_limits<ValueT>::max()) {
                        throw std::runtime_error("value out of range");
                    }
                    obj = static_cast<ValueT>(v);
                } else if constexpr (std::is_integral_v<ValueT>
                                     and std::is_signed_v<ValueT>
                                     and sizeof(ValueT) == sizeof(int64_t)) {
                    // int64_t, long, long long
                    requireType(top.isInt64(), "a 64bit integer");
                    obj = static_cast<ValueT>(top.asInt64());
                } else if constexpr (std::is_integral_v<ValueT>
                                     and std::is_unsigned_v<ValueT>
                                     and sizeof(ValueT) == sizeof(uint64_t)) {
                    // uint64_t, unsigned long, unsigned long long
                    requireType(top.isUInt64(), "an unsigned 64bit integer");
                    obj = static_cast<ValueT>(top.asUInt64());
#ifdef __SIZEOF_INT128__
                } else if constexpr (std::is_same_v<ValueT, __int128_t>
                                     or std::is_same_v<ValueT, __uint128_t>) {
                    obj = fon::detail::from_string<ValueT>(top.asString());
#endif
                } else if constexpr (std::is_same_v<ValueT, float>
                                     or std::is_same_v<ValueT, double>) {
                    if (top.isString()) {
                        auto str = top.asString();
                        if (str == "NaN") {
                            obj = std::numeric_limits<ValueT>::quiet_NaN();
                        } else if (str == "Infinity") {
                            obj = std::numeric_limits<ValueT>::infinity();
                        } else if (str == "-Infinity") {
                            obj = -std::numeric_limits<ValueT>::infinity();
                        } else {
                            throw std::runtime_error("invalid floating point value \"" + str + "\"");
                        }
                    } else {
                        requireType(top.isNumeric(), "a number");
                        auto v = top.asDouble();
                        if (std::isfinite(v) and std::abs(v) > std::numeric_limits<ValueT>::max()) {
                            throw std::runtime_error("value out of range");
                        }
                        obj = static_cast<ValueT>(v);
                    }
                } else if constexpr (std::is_same_v<ValueT, std::string>) {
                    requireType(top.isString(), "a string");
                    obj = top.asString();
                } else {
                    static_assert(!std::is_same_v<ValueT, long double>, "fon: long double is not supported by json (jsoncpp stores doubles), use double");
                    []<bool flag = false>() {
                        static_assert(flag, "no known way to parse this datatype");
                    }();
                }
            } else if constexpr (fon::has_list_adapter_v<ValueT>) {
                if (!top.isArray()) {
                    throw std::runtime_error("expected an array");
                }
                auto adapter = fon::list_adapter<ValueT>{obj, top.size()};
                adapter.visit([&](size_t idx, auto& value) {
                    auto g = StackGuard{nodeStack, top[Json::ArrayIndex(idx)]};
                    auto p = fon::detail::PathGuard{path, std::to_string(idx)};
                    visitor % value;
                });
            } else if constexpr (fon::has_map_adapter_v<ValueT>) {
                if (!top.isObject()) {
                    throw std::runtime_error("expected an object");
                }
                auto adapter = fon::map_adapter<ValueT>{obj, top.size()};
                auto members = top.getMemberNames();
                auto iter = begin(members);
                adapter.visit([&](auto& key, auto& value) {
                    // keys not saved as strings are stored as json text (see to_member_name)
                    using Key = std::remove_cvref_t<decltype(key)>;
                    static bool const keyIsString = serialize(getEmpty<Key>()).isString();
                    auto keyNode = Json::Value{*iter};
                    // NaN and infinities are saved as strings (see serialize), not as json text
                    bool const isNonFinite = *iter == "NaN" or *iter == "Infinity" or *iter == "-Infinity";
                    if (!keyIsString and !isNonFinite) {
                        auto builder = Json::CharReaderBuilder{};
                        builder["failIfExtra"] = true;
                        auto reader = std::unique_ptr<Json::CharReader>{builder.newCharReader()};
                        auto errs = std::string{};
                        if (!reader->parse(iter->data(), iter->data() + iter->size(), &keyNode, &errs)) {
                            throw std::runtime_error("invalid map key \"" + *iter + "\"");
                        }
                    }
                    auto p = fon::detail::PathGuard{path, *iter};
                    auto g = StackGuard{nodeStack, keyNode};
                    visitor % key;
                    g.reset(top[*iter]);
                    visitor % value;
                    ++iter;
                });
            } else if constexpr (fon::has_struct_adapter_v<ValueT>) {
                auto adapter = fon::struct_adapter{obj};
                auto knownKeys = std::vector<std::string>{};
                bool forwarded{false}; // proxies forwarding to another representation (e.g. std::map) have no keys of their own
                adapter.visit([&](auto& key, auto& value) {
                    auto name = to_json_key(key);
                    if (keyMode == fon::keys::strict) {
                        if (!top.isObject() or !top.isMember(name)) {
                            throw std::runtime_error("missing key \"" + name + "\"");
                        }
                        knownKeys.push_back(name);
                    }
                    auto g = StackGuard{nodeStack, top[name]};
                    auto p = fon::detail::PathGuard{path, name};
                    visitor % value;
                }, [&](auto& value) {
                    forwarded = true;
                    visitor % value;
                });
                if (keyMode == fon::keys::strict and !forwarded) {
                    if (top.isObject()) {
                        for (auto const& name : top.getMemberNames()) {
                            if (std::find(knownKeys.begin(), knownKeys.end(), name) == knownKeys.end()) {
                                throw std::runtime_error("unknown key \"" + name + "\"");
                            }
                        }
                    } else if (!top.isNull()) {
                        // structs with keys already reported a missing key, this is one without keys
                        throw std::runtime_error("expected an object");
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
        } catch(json_error const&) {
            throw;
        } catch(std::exception const& e) {
            std::throw_with_nested(json_error("error reading json at \"" + fon::detail::join_path(path) + "\": " + e.what(), top));
        } catch(...) {
            std::throw_with_nested(json_error("error reading json at \"" + fon::detail::join_path(path) + "\"", top));
        }
    }, res);

    // add missing pointers
    pointerFixups.resolve();

    return pointerFixups.targetsRoot;
}

// loads into an existing object, raw pointers may point to out and its members
// if it throws, out is partially loaded and its raw pointers may be invalid: assign it before use
template <typename T>
void deserialize(Json::Value const& root, T& out, fon::keys keyMode = fon::keys::strict) {
    load(root, out, keyMode);
}

template <typename T>
auto deserialize(Json::Value const& root, fon::keys keyMode = fon::keys::strict) -> T {
    auto res = getEmpty<T>();
    if (load(root, res, keyMode) and fon::detail::returned_in_registers_v<T>) {
        fon::detail::throw_pointer_into_root();
    }
    return res;
}

}

using detail::serialize;
using detail::deserialize;

}

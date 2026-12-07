// SPDX-FileCopyrightText: 2024 Simon Gene Gottlieb
// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once

#include "Visitor.h"
#include "proxy.h"
#include "traits.h"
#include "utils.h"

#include <cassert>
#include <json/json.h>
#include <functional>

namespace fon::json {

namespace detail {

struct Pointer {
    virtual ~Pointer() {}
};
template <typename T>
struct PointerT : Pointer {
    T const* ptr;
};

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


template <typename T>
auto serialize(T const& _input, [[maybe_unused]] Json::Value start = {}) -> Json::Value {
    auto& input = _input;

    Json::Value top;

    std::vector<std::unique_ptr<Pointer>> pointers;

    fon::visit([&]<typename Visitor, typename ValueT>(Visitor& visitor, ValueT const& obj) {

        auto stackVisit = [&](auto& obj) {
            Json::Value a = top;
            top.clear();
            visitor % obj;
            Json::Value b = top;
            top.swap(a);
            return b;
        };

        // Interpret int8_t and uint8_t as ints not chars
        if constexpr (std::is_same_v<ValueT, int8_t>
                    or std::is_same_v<ValueT, uint8_t>) {
            top = static_cast<int16_t>(obj);
        } else if constexpr (std::is_same_v<ValueT, __int128_t>
                             or std::is_same_v<ValueT, __uint128_t>) {
            // Json::Value has no 128bit integers, store them as string
            top = to_string(obj);
        } else if constexpr (std::is_arithmetic_v<ValueT>
                      or std::is_same_v<std::string, ValueT>
                      or std::is_same_v<Json::Value, ValueT>) {
            if constexpr (std::is_same_v<long long, ValueT>) {
                []<bool flag = false>() { // convert long long to int64_t
                    static_assert(sizeof(long long) == sizeof(int64_t), "long long and int64_t must have the same size");
                }();
                top = int64_t(obj);
            } else if constexpr (std::is_same_v<unsigned long long, ValueT>) {
                []<bool flag = false>() { // convert long long to int64_t
                    static_assert(sizeof(unsigned long long) == sizeof(uint64_t), "unsigned long long and uint64_t must have the same size");
                }();
                top = uint64_t(obj);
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
                top.append(right);
            });
        } else if constexpr (fon::has_map_adapter_v<ValueT>) {
            auto adapter = fon::map_adapter{obj};
            top = Json::objectValue;
            adapter.visit([&](auto& key, auto& value) {
                auto left  = stackVisit(key);
                auto right = stackVisit(value);
                top[left.asString()] = right;
            });
        } else if constexpr (fon::has_struct_adapter_v<ValueT>) {
            auto adapter = fon::struct_adapter{obj};
            top = Json::objectValue;
            adapter.visit([&](auto& key, auto& value) {
                auto right = stackVisit(value);
                top[to_json_key(key)] = right;
            }, [&](auto& value) {
                top = stackVisit(value);
            });
        } else if constexpr (std::is_pointer_v<ValueT>) {
            using UT = std::remove_pointer_t<ValueT>;
            fon::filter<UT>([&](auto& keys, auto& obj2) {
                if (&obj2 == obj) {
                    std::string key;
                    for (auto const& k : keys) {
                        key += "/" + k;
                    }
                    top = key;
                }
            }, _input);
        } else {
            []<bool flag = false>() {
                static_assert(fon::has_reflect_v<ValueT>, "fon: reflect or proxy missing (serialization)");
            }();
        }
    }, input);

    return top;
}


struct json_error : std::runtime_error {
    json_error(std::string s, Json::Value const& /*node*/)
        : runtime_error{s}
//        : runtime_error(s + " in line " + std::to_string(node.Mark().line) + ":" + std::to_string(node.Mark().column) + " (" + std::to_string(node.Mark().pos) + ")")
    {}
};

struct StackGuard final {
    std::vector<Json::Value>& stack;

    StackGuard(std::vector<Json::Value>& stack, Json::Value n)
        : stack{stack}
    {
        stack.push_back(n);
    }
    void reset(Json::Value n) {
        stack.pop_back();
        stack.push_back(n);
    }
    ~StackGuard() {
        stack.pop_back();
    }
};

template <typename T>
auto deserialize(Json::Value root) -> T {

    auto res = getEmpty<T>();
    std::vector<Json::Value> nodeStack{root};

    std::vector<std::function<void()>> fixPointers;
    fon::visit([&]<typename Visitor, typename ValueT>(Visitor& visitor, ValueT& obj) {
        auto top = nodeStack.back();

        if (top.isNull()) {
            return;
        }

        try {
            if constexpr (std::is_same_v<Json::Value, ValueT>) {
                obj = top;
            } else if constexpr (std::is_arithmetic_v<ValueT>
                      or std::is_same_v<std::string, ValueT>) {
                if constexpr (std::is_same_v<ValueT, int8_t>
                              or std::is_same_v<ValueT, uint8_t>
                              or std::is_same_v<ValueT, int16_t>
                              or std::is_same_v<ValueT, uint16_t>
                              or std::is_same_v<ValueT, int32_t>
                              or std::is_same_v<ValueT, uint32_t>) {
                    auto v = top.asInt64();
                    if (v < std::numeric_limits<ValueT>::min() or v > std::numeric_limits<ValueT>::max()) {
                        throw std::runtime_error("value out of range");
                    }
                    obj = v;
                } else if constexpr (std::is_same_v<ValueT, int64_t>
                                     or std::is_same_v<ValueT, long long>) {
                    []<bool flag = false>() { // convert long long to int64_t
                        static_assert(sizeof(long long) == sizeof(int64_t), "long long and int64_t must have the same size");
                    }();
                    obj = top.asInt64();
                } else if constexpr (std::is_same_v<ValueT, uint64_t>
                                     or std::is_same_v<ValueT, unsigned long long>) {
                    []<bool flag = false>() { // convert long long to int64_t
                        static_assert(sizeof(unsigned long long) == sizeof(uint64_t), "unsigned long long and uint64_t must have the same size");
                    }();
                    obj = top.asUInt64();
                } else if constexpr (std::is_same_v<ValueT, __int128_t>
                                     or std::is_same_v<ValueT, __uint128_t>) {
                    obj = from_string<ValueT>(top.asString());
                } else if constexpr (std::is_same_v<ValueT, float>) {
                    obj = top.asFloat();
                } else if constexpr (std::is_same_v<ValueT, double>) {
                    obj = top.asDouble();
                } else if constexpr (std::is_same_v<ValueT, bool>) {
                    obj = top.asBool();
                } else if constexpr (std::is_same_v<ValueT, std::string>) {
                    obj = top.asString();
                } else {
                    []<bool flag = false>() {
                        static_assert(flag, "no known way to parse this datatype");
                    }();
                }
            } else if constexpr (fon::has_list_adapter_v<ValueT>) {
                auto adapter = fon::list_adapter<ValueT>{obj, top.size()};
                adapter.visit([&](size_t idx, auto& value) {
                    auto g = StackGuard{nodeStack, top[Json::ArrayIndex(idx)]};
                    visitor % value;
                });
            } else if constexpr (fon::has_map_adapter_v<ValueT>) {
                auto adapter = fon::map_adapter<ValueT>{obj, top.size()};
                auto members = top.getMemberNames();
                auto iter = begin(members);
                adapter.visit([&](auto& key, auto& value) {
                    // json keys are always strings, arithmetic keys must be parsed
                    auto keyNode = Json::Value{*iter};
                    if constexpr (std::is_arithmetic_v<std::remove_cvref_t<decltype(key)>>) {
                        auto builder = Json::CharReaderBuilder{};
                        builder["failIfExtra"] = true;
                        auto reader = std::unique_ptr<Json::CharReader>{builder.newCharReader()};
                        auto errs = std::string{};
                        if (!reader->parse(iter->data(), iter->data() + iter->size(), &keyNode, &errs)) {
                            throw json_error("invalid map key \"" + *iter + "\"", top);
                        }
                    }
                    auto g = StackGuard{nodeStack, keyNode};
                    visitor % key;
                    g.reset(top[*iter]);
                    visitor % value;
                    ++iter;
                });
            } else if constexpr (fon::has_struct_adapter_v<ValueT>) {
                auto adapter = fon::struct_adapter{obj};
                adapter.visit([&](auto& key, auto& value) {
                   auto g = StackGuard{nodeStack, top[to_json_key(key)]};
                    visitor % value;
                }, [&](auto& value) {
                    visitor % value;
                });
            } else if constexpr (std::is_pointer_v<ValueT>) {
                std::string key = top.as<std::string>();
                // obj might be a temporary (e.g. a map value) that gets copied
                // into its final place, store a unique placeholder and replace it
                // after the whole object has been deserialized
                auto placeholder = reinterpret_cast<ValueT>(fixPointers.size() + 1);
                obj = placeholder;
                fixPointers.push_back([&res, key, placeholder]() {
                    using UT = std::remove_pointer_t<ValueT>;
                    ValueT target{};
                    fon::filter<UT>([&]<typename Obj2>(auto& keys, Obj2 const& obj2) {
                        std::string key2;
                        for (auto const& k : keys) {
                            key2 += "/" + k;
                        }
                        if (key2 == key) {
                            target = &const_cast<Obj2&>(obj2);
                        }
                    }, res);
                    fon::filter<ValueT>([&](auto& /*keys*/, ValueT& ptr) {
                        if (ptr == placeholder) {
                            ptr = target;
                        }
                    }, res);
                });
                // must be done later
            } else {
                []<bool flag = false>() {
                    static_assert(fon::has_reflect_v<ValueT>, "fon: reflect or proxy missing (deserialization)");
                }();
            }
        } catch(json_error const&) {
            throw;
        } catch(...) {
            std::throw_with_nested(json_error("error reading json file ", top));
        }
    }, res);

    // add missing pointers
    for (auto& f : fixPointers) {
        f();
    }

    return res;
}

}

using detail::serialize;
using detail::deserialize;

}

// SPDX-FileCopyrightText: 2024 Simon Gene Gottlieb
// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once

#include "Visitor.h"
#include "proxy.h"
#include "traits.h"
#include "utils.h"

#include <algorithm>
#include <array>
#include <bit>
#include <cassert>
#include <cstdint>
#include <cstring>
#include <functional>
#include <limits>

/* Binary format:
 * - arithmetic values are stored with their native size in little-endian byte order
 * - sizes (strings, lists, maps, pointer keys) are stored as 64bit unsigned integers
 * - floating point values are expected to be IEEE 754
 * For buffers portable between platforms, use fixed width integer types (e.g. int32_t
 * instead of long) in serialized data.
 */
namespace fon::binary {

namespace details {

// key size written in place of a key for raw pointers that are nullptr
inline constexpr size_t nullPointerKeySize = std::numeric_limits<size_t>::max();

static_assert(std::endian::native == std::endian::little or std::endian::native == std::endian::big,
              "fon: mixed endian platforms are not supported");

// converts bytes from native to little-endian order and back
inline void fixByteOrder([[maybe_unused]] std::byte* data, [[maybe_unused]] size_t len) {
    if constexpr (std::endian::native == std::endian::big) {
        std::reverse(data, data + len);
    }
}

template <typename T>
auto serialize(T const& _input, std::vector<std::byte> buffer = {}) -> std::vector<std::byte> {
    fon::visit([&]<typename Visitor, typename ValueT>(Visitor& visitor, ValueT const& obj) {

        auto addValue = [&](auto const& value) {
            auto s = sizeof(value);
            buffer.resize(buffer.size() + s);
            std::memcpy(&buffer[buffer.size() - s], &value, s);
            fixByteOrder(&buffer[buffer.size() - s], s);
        };
        auto addSize = [&](size_t size) {
            addValue(size == nullPointerKeySize ? std::numeric_limits<uint64_t>::max()
                                                : static_cast<uint64_t>(size));
        };
        auto addContigous = [&](auto const& begin, size_t len) {
            buffer.resize(buffer.size() + len);
            std::memcpy(&buffer[buffer.size() - len], begin, len);
        };

        // Interpret all ints and floats
        if constexpr (std::is_arithmetic_v<ValueT>) {
            addValue(obj);
        } else if constexpr (std::is_same_v<std::string, ValueT>) {
            addSize(obj.size());
            addContigous(&obj[0], obj.size());
        } else if constexpr (std::is_same_v<ValueT, std::string_view>
                            or std::is_same_v<ValueT, char const*>) {
            auto s = std::string_view{obj};
            addSize(s.size());
            addContigous(&s[0], s.size());
        } else if constexpr (fon::has_list_adapter_v<ValueT>) {
            auto adapter = fon::list_adapter{obj};
            addSize(adapter.size());
            adapter.visit([&](size_t /*key*/, auto& value) {
                visitor % value;
            });
        } else if constexpr (fon::has_map_adapter_v<ValueT>) {
            auto adapter = fon::map_adapter{obj};
            addSize(adapter.size());
            adapter.visit([&](auto& key, auto& value) {
                visitor % key;
                visitor % value;
            });
        } else if constexpr (fon::has_struct_adapter_v<ValueT>) {
            auto adapter = fon::struct_adapter{obj};
            adapter.visit([&](auto& key, auto& value) {
                visitor % key;
                visitor % value;
            }, [&](auto& value) {
                visitor % value;
            });
        } else if constexpr (std::is_pointer_v<ValueT>) {
            if (obj == nullptr) {
                addSize(nullPointerKeySize);
                return;
            }
            using UT = std::remove_pointer_t<ValueT>;
            auto found = false;
            fon::filter<UT>([&](auto& keys, auto& obj2) {
                if (!found && &obj2 == obj) {
                    found = true;
                    std::string key;
                    for (auto const& k : keys) {
                        key += "/" + k;
                    }
                    addSize(key.size());
                    addContigous(&key[0], key.size());
                }
            }, _input);
            if (!found) {
                throw std::runtime_error("error serializing (pointer to object outside of serialized data)");
            }
        } else {
            []<bool flag = false>() {
                static_assert(fon::has_reflect_v<ValueT>, "fon: reflect or proxy missing (serialization)");
            }();
        }
    }, _input);

    return buffer;
}

template <typename T>
auto deserialize(std::vector<std::byte> buffer) -> T {

    size_t index{};

    // throws if fewer than len bytes are left, index <= buffer.size() always holds
    auto requireBytes = [&](size_t len) {
        if (len > buffer.size() - index) {
            throw std::runtime_error("error deserializing (corrupted)");
        }
    };

    auto readValue = [&](auto& obj) {
        requireBytes(sizeof(obj));
        auto bytes = std::array<std::byte, sizeof(obj)>{};
        std::memcpy(bytes.data(), &buffer[index], sizeof(obj));
        fixByteOrder(bytes.data(), bytes.size());
        std::memcpy(&obj, bytes.data(), sizeof(obj));
        index += sizeof(obj);
    };
    auto readSize = [&]() -> size_t {
        uint64_t size{};
        readValue(size);
        if (size == std::numeric_limits<uint64_t>::max()) {
            return nullPointerKeySize;
        }
        if constexpr (sizeof(size_t) < sizeof(uint64_t)) {
            if (size > std::numeric_limits<size_t>::max()) {
                throw std::runtime_error("error deserializing (size too large for this platform)");
            }
        }
        return static_cast<size_t>(size);
    };


    auto readContigous = [&](auto begin, size_t len) {
        requireBytes(len);

        std::memcpy(begin, &buffer[index], len);
        index += len;
    };
    auto cmpContigous = [&](auto begin, size_t len) {
        requireBytes(len);

        auto res = std::memcmp(begin, &buffer[index], len);
        index += len;
        return res;
    };


    auto res = getEmpty<T>();

    std::vector<std::function<void()>> fixPointers;
    fon::visit([&]<typename Visitor, typename ValueT>(Visitor& visitor, ValueT& obj) {
        if constexpr (std::is_arithmetic_v<ValueT>) {
            readValue(obj);
        } else if constexpr (std::is_same_v<std::string, ValueT>) {
            auto len = readSize();
            requireBytes(len);
            obj.resize(len);
            readContigous(&obj[0], len);
        } else if constexpr (fon::has_list_adapter_v<ValueT>) {
            auto size = readSize();
            requireBytes(size); // every element needs at least one byte
            auto adapter = fon::list_adapter<ValueT>{obj, size};
            adapter.visit([&](size_t /*idx*/, auto& value) {
                visitor % value;
            });
        } else if constexpr (fon::has_map_adapter_v<ValueT>) {
            auto size = readSize();
            requireBytes(size); // every element needs at least one byte
            auto adapter = fon::map_adapter<ValueT>{obj, size};
            adapter.visit([&](auto& key, auto& value) {
                visitor % key;
                visitor % value;
            });
        } else if constexpr (fon::has_struct_adapter_v<ValueT>) {
            auto adapter = fon::struct_adapter{obj};
            adapter.visit([&](auto& key, auto& value) {
                 //!TODO currently the order has to be the same
                auto expectedKey = serialize(key);

                auto diff = cmpContigous(&expectedKey[0], expectedKey.size());
                if (diff != 0) {
                    throw std::runtime_error("found unexpected key when deserializing");
                }
                visitor % value;
            }, [&](auto& value) {
                visitor % value;
            });
        } else if constexpr (std::is_pointer_v<ValueT>) {
            auto keySize = readSize();
            if (keySize == nullPointerKeySize) {
                obj = nullptr;
                return;
            }
            requireBytes(keySize);
            std::string key;
            key.resize(keySize);
            readContigous(&key[0], keySize);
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
    }, res);

    // add missing pointers
    for (auto& f : fixPointers) {
        f();
    }

    return res;
}

}

using details::serialize;
using details::deserialize;

}

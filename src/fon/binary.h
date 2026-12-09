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
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <limits>
#include <span>
#include <stdexcept>
#include <string>
#include <string_view>
#include <type_traits>
#include <utility>
#include <vector>

/* Binary format:
 * - arithmetic values are stored with their native size in little-endian byte order
 * - sizes (strings, lists, maps, pointer keys) are stored as 64bit unsigned integers
 * - floating point values are expected to be IEEE 754
 * For buffers portable between platforms, use fixed width integer types (e.g. int32_t
 * instead of long) in serialized data.
 */
namespace fon::binary {

// loading recurses per nested value; deeper (corrupted or malicious) input throws instead of
// overflowing the stack. A recursive type nests about 3 values per level (struct, container, list)
inline constexpr size_t maxNestingDepth = 1024;

// a different nesting limit for deserialize, e.g. fon::binary::deserialize<T>(buffer, fon::binary::depth_limit{4096});
// a higher limit needs a correspondingly larger stack
struct depth_limit {
    size_t value{maxNestingDepth};
};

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
    auto pointerPaths = fon::detail::PointerPaths<T>{_input};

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
            std::memcpy(buffer.data() + buffer.size() - len, begin, len); // len may be 0
        };

        // Interpret all ints and floats
        if constexpr (std::is_arithmetic_v<ValueT>) {
            static_assert(!std::is_same_v<ValueT, long double>, "fon: long double is not supported by the binary format (its size and format differ between platforms), use double");
            addValue(obj);
        } else if constexpr (std::is_same_v<std::string, ValueT>) {
            addSize(obj.size());
            addContigous(&obj[0], obj.size());
        } else if constexpr (std::is_same_v<ValueT, std::string_view>
                            or std::is_same_v<ValueT, char const*>) {
            auto s = std::string_view{obj};
            addSize(s.size());
            addContigous(s.data(), s.size());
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
            auto key = pointerPaths.find(obj);
            if (!key) {
                throw std::runtime_error("error serializing (pointer to object outside of serialized data)");
            }
            addSize(key->size());
            addContigous(key->data(), key->size());
        } else {
            []<bool flag = false>() {
                static_assert(fon::has_reflect_v<ValueT>, "fon: reflect or proxy missing (serialization)");
            }();
        }
    }, _input);

    return buffer;
}

// true if the elements of a container are stored as zero bytes (e.g. empty structs),
// then the number of elements can not be checked against the buffer size
template <typename C>
auto hasZeroSizeElements() -> bool {
    if constexpr (requires { typename C::key_type; typename C::mapped_type; }) {
        static bool const zero = serialize(getEmpty<typename C::key_type>()).empty()
                                 and serialize(getEmpty<typename C::mapped_type>()).empty();
        return zero;
    } else if constexpr (requires { typename C::value_type; }) {
        static bool const zero = serialize(getEmpty<typename C::value_type>()).empty();
        return zero;
    } else if constexpr (requires { typename C::element_type; }) { // std::unique_ptr
        static bool const zero = serialize(getEmpty<typename C::element_type>()).empty();
        return zero;
    } else {
        return false;
    }
}

// loads into res, returns true if a raw pointer was set to point into res itself
template <typename T>
auto load(std::span<std::byte const> buffer, T& res, depth_limit limit) -> bool {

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

        std::memcpy(begin, buffer.data() + index, len); // len may be 0
        index += len;
    };
    auto cmpContigous = [&](auto begin, size_t len) {
        requireBytes(len);

        auto res = std::memcmp(begin, buffer.data() + index, len);
        index += len;
        return res;
    };


    auto pointerFixups = fon::detail::PointerFixups<T>{res};
    // set by a container proxy (e.g. std::vector) for the fon::List/fon::Map it forwards to
    bool forwardedZeroSizeElements{false};
    size_t depth{0};
    fon::visit([&]<typename Visitor, typename ValueT>(Visitor& visitor, ValueT& obj) {
        if (depth >= limit.value) {
            throw std::runtime_error("error deserializing (nested deeper than " + std::to_string(limit.value) + " values, see fon::binary::depth_limit)");
        }
        struct DepthGuard {
            size_t& depth;
            explicit DepthGuard(size_t& d) : depth{++d} {}
            ~DepthGuard() { --depth; }
        } depthGuard{depth};
        bool const zeroSizeElements = std::exchange(forwardedZeroSizeElements, false);
        if constexpr (std::is_same_v<ValueT, bool>) {
            // copying any other byte into a bool would be undefined behavior
            static_assert(sizeof(bool) == 1, "fon: bool is expected to be one byte");
            uint8_t byte{};
            readValue(byte);
            if (byte > 1) {
                throw std::runtime_error("error deserializing (invalid bool)");
            }
            obj = (byte == 1);
        } else if constexpr (std::is_arithmetic_v<ValueT>) {
            static_assert(!std::is_same_v<ValueT, long double>, "fon: long double is not supported by the binary format (its size and format differ between platforms), use double");
            readValue(obj);
        } else if constexpr (std::is_same_v<std::string, ValueT>) {
            auto len = readSize();
            requireBytes(len);
            obj.resize(len);
            readContigous(&obj[0], len);
        } else if constexpr (fon::has_list_adapter_v<ValueT>) {
            auto size = readSize();
            if (!zeroSizeElements and !hasZeroSizeElements<ValueT>()) {
                requireBytes(size); // every element needs at least one byte
            }
            auto adapter = fon::list_adapter<ValueT>{obj, size};
            adapter.visit([&](size_t /*idx*/, auto& value) {
                visitor % value;
            });
        } else if constexpr (fon::has_map_adapter_v<ValueT>) {
            auto size = readSize();
            if (!zeroSizeElements and !hasZeroSizeElements<ValueT>()) {
                requireBytes(size); // every element needs at least one byte
            }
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
                using Forwarded = std::remove_cvref_t<decltype(value)>;
                if constexpr (fon::has_list_adapter_v<Forwarded> or fon::has_map_adapter_v<Forwarded>) {
                    forwardedZeroSizeElements = hasZeroSizeElements<ValueT>();
                }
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
            pointerFixups.add(obj, std::move(key));
        } else {
            []<bool flag = false>() {
                static_assert(fon::has_reflect_v<ValueT>, "fon: reflect or proxy missing (deserialization)");
            }();
        }
    }, res);

    if (index != buffer.size()) {
        throw std::runtime_error("error deserializing (" + std::to_string(buffer.size() - index) + " unexpected trailing bytes)");
    }

    // add missing pointers
    pointerFixups.resolve();

    return pointerFixups.targetsRoot;
}

// loads into an existing object, raw pointers may point to out and its members
// if it throws, out is partially loaded and its raw pointers may be invalid: assign it before use
template <typename T>
void deserialize(std::span<std::byte const> buffer, T& out, depth_limit limit = {}) {
    load(buffer, out, limit);
}

template <typename T>
auto deserialize(std::span<std::byte const> buffer, depth_limit limit = {}) -> T {
    auto res = getEmpty<T>();
    if (load(buffer, res, limit) and fon::detail::returned_in_registers_v<T>) {
        fon::detail::throw_pointer_into_root();
    }
    return res;
}

}

using details::serialize;
using details::deserialize;

}

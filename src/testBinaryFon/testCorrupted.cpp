// SPDX-FileCopyrightText: 2025 Simon Gene Gottlieb
// SPDX-License-Identifier: CC0-1.0
#include <catch2/catch_all.hpp>
#include <fon/binary.h>
#include <fon/std/all.h>

#include <random>

namespace {
struct Inner {
    std::string name;
    std::optional<double> value;

    static void reflect(auto& visitor, auto& self) {
        visitor["name"]  % self.name;
        visitor["value"] % self.value;
    }
};
struct Complex {
    int32_t id{};
    std::vector<Inner> inners;
    std::map<std::string, std::vector<int16_t>> table;
    std::variant<int32_t, std::string> var;
    std::array<uint8_t, 3> arr{};
    std::unique_ptr<Inner> uptr;
    int32_t* ptr{};

    static void reflect(auto& visitor, auto& self) {
        visitor["id"]     % self.id;
        visitor["inners"] % self.inners;
        visitor["table"]  % self.table;
        visitor["var"]    % self.var;
        visitor["arr"]    % self.arr;
        visitor["uptr"]   % self.uptr;
        visitor["ptr"]    % self.ptr;
    }
};

auto makeComplex() -> Complex {
    auto data = Complex{};
    data.id = 7;
    data.inners = {Inner{"a", 1.5}, Inner{"bc", std::nullopt}};
    data.table = {{"x", {1, 2, 3}}, {"y", {}}};
    data.var = std::string{"variant"};
    data.arr = {1, 2, 3};
    data.uptr = std::make_unique<Inner>(Inner{"u", 2.5});
    data.ptr = &data.id;
    return data;
}
}

TEST_CASE("test binary deserialization of truncated input", "[binary][corrupted][deserialize]") {
    auto buffer = fon::binary::serialize(makeComplex());
    REQUIRE_NOTHROW(fon::binary::deserialize<Complex>(buffer));

    for (size_t len{0}; len < buffer.size(); ++len) {
        INFO("prefix length: " << len);
        auto prefix = std::vector<std::byte>(buffer.begin(), buffer.begin() + len);
        CHECK_THROWS_AS(fon::binary::deserialize<Complex>(prefix), std::runtime_error);
    }
}

TEST_CASE("test binary deserialization of randomly corrupted input", "[binary][corrupted][deserialize]") {
    auto const buffer = fon::binary::serialize(makeComplex());
    auto rng = std::mt19937{42}; // fixed seed, reproducible
    auto pos = std::uniform_int_distribution<size_t>{0, buffer.size() - 1};
    auto byte = std::uniform_int_distribution<int>{0, 255};
    auto flips = std::uniform_int_distribution<int>{1, 4};

    size_t failures{0};
    for (int i{0}; i < 2000; ++i) {
        auto input = buffer;
        for (int j{0}, n{flips(rng)}; j < n; ++j) {
            input[pos(rng)] = std::byte(byte(rng));
        }
        // must either succeed or throw a runtime_error, never crash or allocate huge amounts
        try {
            (void)fon::binary::deserialize<Complex>(input);
        } catch (std::runtime_error const&) {
            ++failures;
        }
    }
    CHECK(failures > 0);
}

TEST_CASE("test binary deserialization with trailing bytes throws", "[binary][corrupted][deserialize]") {
    auto buffer = fon::binary::serialize(makeComplex());
    buffer.push_back(std::byte{0x42});
    CHECK_THROWS_AS(fon::binary::deserialize<Complex>(buffer), std::runtime_error);

    // a buffer of another type with a readable prefix does not load (only 4 of its bytes would be read)
    auto list = fon::binary::serialize(std::vector<int32_t>{1, 2, 3});
    CHECK_THROWS_AS(fon::binary::deserialize<int32_t>(list), std::runtime_error);
}

TEST_CASE("test binary deserialization of invalid bool values throws", "[binary][corrupted][bool][deserialize]") {
    auto buffer = fon::binary::serialize(true);
    REQUIRE(buffer == std::vector<std::byte>{std::byte{0x01}});
    CHECK(fon::binary::deserialize<bool>(std::vector<std::byte>{std::byte{0x00}}) == false);
    CHECK(fon::binary::deserialize<bool>(std::vector<std::byte>{std::byte{0x01}}) == true);
    CHECK_THROWS_AS(fon::binary::deserialize<bool>(std::vector<std::byte>{std::byte{0x02}}), std::runtime_error);
    CHECK_THROWS_AS(fon::binary::deserialize<bool>(std::vector<std::byte>{std::byte{0x42}}), std::runtime_error);

    auto bools = fon::binary::serialize(std::vector<bool>{true, false, true});
    bools.back() = std::byte{0xff};
    CHECK_THROWS_AS(fon::binary::deserialize<std::vector<bool>>(bools), std::runtime_error);
}

namespace {
struct DeepTree {
    std::vector<DeepTree> children;
};
// a buffer of a DeepTree nested depth levels deep
auto deepTreeBuffer(size_t depth) -> std::vector<std::byte> {
    auto level  = fon::binary::serialize(DeepTree{{DeepTree{}}});
    auto leaf   = fon::binary::serialize(DeepTree{});
    auto prefix = std::vector<std::byte>(level.begin(), level.end() - static_cast<std::ptrdiff_t>(leaf.size()));
    auto buffer = std::vector<std::byte>{};
    for (size_t i{0}; i < depth; ++i) {
        buffer.insert(buffer.end(), prefix.begin(), prefix.end());
    }
    buffer.insert(buffer.end(), leaf.begin(), leaf.end());
    return buffer;
}
}

TEST_CASE("test binary deserialization of deeply nested input throws", "[binary][corrupted][deserialize]") {
    CHECK_NOTHROW(fon::binary::deserialize<DeepTree>(deepTreeBuffer(100)));
    // would overflow the stack without a limit
    CHECK_THROWS_WITH(fon::binary::deserialize<DeepTree>(deepTreeBuffer(100'000)), Catch::Matchers::ContainsSubstring("nested deeper than"));
}

TEST_CASE("test binary deserialization with a different depth limit", "[binary][corrupted][deserialize]") {
    // 400 levels exceed the default limit
    CHECK_THROWS_WITH(fon::binary::deserialize<DeepTree>(deepTreeBuffer(400)), Catch::Matchers::ContainsSubstring("nested deeper than"));
    CHECK_NOTHROW(fon::binary::deserialize<DeepTree>(deepTreeBuffer(400), fon::binary::depth_limit{2048}));
    auto tree = DeepTree{};
    CHECK_NOTHROW(fon::binary::deserialize(deepTreeBuffer(400), tree, fon::binary::depth_limit{2048}));
    CHECK_THROWS_WITH(fon::binary::deserialize<DeepTree>(deepTreeBuffer(10), fon::binary::depth_limit{8}), Catch::Matchers::ContainsSubstring("nested deeper than 8 values"));
}

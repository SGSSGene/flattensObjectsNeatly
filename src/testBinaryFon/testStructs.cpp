// SPDX-FileCopyrightText: 2024 Simon Gene Gottlieb
// SPDX-License-Identifier: CC0-1.0
#include <catch2/catch_all.hpp>
#include <fon/binary.h>
#include <fon/std/all.h>

namespace {
struct A {
    std::vector<int32_t> xs;
};
}


TEST_CASE("test binary serialization of struct A using reflect", "[binary][struct][serialize][reflect]") {
    auto data = A{{10, 20, 30}};
    auto buffer = fon::binary::serialize(data);

    auto expected = std::vector<std::byte>{
        std::byte{0x02}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, // "xs".size()
        std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00},
        std::byte{'x'},  std::byte{'s'},
        std::byte{0x03}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, // xs.size()
        std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00},
        std::byte{0x0a}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, // xs[0]
        std::byte{0x14}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, // xs[1]
        std::byte{0x1e}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, // xs[2]
    };

    REQUIRE(buffer == expected);
}

TEST_CASE("test binary deserialization of struct A using reflect", "[binary][struct][deserialize][reflect]") {
    auto input = std::vector<std::byte>{
        std::byte{0x02}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, // "xs".size()
        std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00},
        std::byte{'x'},  std::byte{'s'},
        std::byte{0x03}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, // xs.size()
        std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00},
        std::byte{0x0a}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, // xs[0]
        std::byte{0x14}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, // xs[1]
        std::byte{0x1e}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, // xs[2]
    };

    auto data = fon::binary::deserialize<A>(input);

    REQUIRE(data.xs.size() == 3);
    REQUIRE(data.xs == (std::vector<int32_t>{10, 20, 30}));
}

namespace {
struct B {
    struct C {
        int32_t x;
    };
    std::map<std::string, C> infos;
};
}

TEST_CASE("test binary serialization of maps with structs using reflect", "[binary][struct][std][map][serialize][reflect]") {
    auto data = B{};
    data.infos["k1"].x = 10;
    data.infos["k2"].x = 20;

    auto buffer = fon::binary::serialize(data);

    auto expected = std::vector<std::byte>{
        std::byte{0x05}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, // "infos".size()
        std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00},
        std::byte{'i'},  std::byte{'n'},  std::byte{'f'},  std::byte{'o'},  // "infos"
        std::byte{'s'},
        std::byte{0x02}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, // B::infos.size()
        std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00},
        std::byte{0x02}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, // B::infos[0].key.size()
        std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00},
        std::byte{'k'},  std::byte{'1'},                                    // B::infos[0].key
        std::byte{0x01}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, // B::infos[0].value."x".size()
        std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00},
        std::byte{'x'},                                                     // B::infos[0].value."x"
        std::byte{0x0a}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, // B::infos[0].value.value
        std::byte{0x02}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, // B::infos[1].key.size()
        std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00},
        std::byte{'k'},  std::byte{'2'},                                    // B::infos[1].key
        std::byte{0x01}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, // B::infos[1].value."x".size()
        std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00},
        std::byte{'x'},                                                     // B::infos[1].value."x"
        std::byte{0x14}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, // B::infos[1].value.value
    };

    REQUIRE(buffer == expected);
}

TEST_CASE("test binary deserialization of maps with structs using reflect", "[binary][struct][std][map][deserialize][reflect]") {
    auto input = std::vector<std::byte>{
        std::byte{0x05}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, // "infos".size()
        std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00},
        std::byte{'i'},  std::byte{'n'},  std::byte{'f'},  std::byte{'o'},  // "infos"
        std::byte{'s'},
        std::byte{0x02}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, // B::infos.size()
        std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00},
        std::byte{0x02}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, // B::infos[0].key.size()
        std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00},
        std::byte{'k'},  std::byte{'1'},                                    // B::infos[0].key
        std::byte{0x01}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, // B::infos[0].value."x".size()
        std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00},
        std::byte{'x'},                                                     // B::infos[0].value."x"
        std::byte{0x0a}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, // B::infos[0].value.value
        std::byte{0x02}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, // B::infos[1].key.size()
        std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00},
        std::byte{'k'},  std::byte{'2'},                                    // B::infos[1].key
        std::byte{0x01}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, // B::infos[1].value."x".size()
        std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00},
        std::byte{'x'},                                                     // B::infos[1].value."x"
        std::byte{0x14}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, // B::infos[1].value.value
    };

    auto data = fon::binary::deserialize<B>(input);

    REQUIRE(data.infos.size() == 2);
    REQUIRE(data.infos.find("k1") != data.infos.end());
    REQUIRE(data.infos.find("k2") != data.infos.end());
    REQUIRE(data.infos.at("k1").x == 10);
    REQUIRE(data.infos.at("k2").x == 20);
}

namespace {
struct BothCtors {
    int32_t x{};
    bool viaCtorTag{false};

    BothCtors() = default;
    explicit BothCtors(fon::ctor) : viaCtorTag{true} {}

    static void reflect(auto& visitor, auto& self) {
        visitor["x"] % self.x;
    }
};
}

TEST_CASE("test binary deserialization prefers the fon::ctor constructor", "[binary][struct][ctor][deserialize]") {
    auto value = fon::binary::deserialize<BothCtors>(fon::binary::serialize(BothCtors{}));
    CHECK(value.viaCtorTag);

    auto opt = fon::binary::deserialize<std::optional<BothCtors>>(fon::binary::serialize(std::optional<BothCtors>{BothCtors{}}));
    REQUIRE(opt);
    CHECK(opt->viaCtorTag);

    auto uptr = fon::binary::deserialize<std::unique_ptr<BothCtors>>(fon::binary::serialize(std::make_unique<BothCtors>()));
    REQUIRE(uptr);
    CHECK(uptr->viaCtorTag);

    auto vec = fon::binary::deserialize<std::vector<BothCtors>>(fon::binary::serialize(std::vector<BothCtors>(2)));
    REQUIRE(vec.size() == 2);
    CHECK(vec[0].viaCtorTag);
}

TEST_CASE("test fon::visit accepts move-only callbacks", "[visit]") {
    auto result = int32_t{};
    auto data = int32_t{5};
    // the unique_ptr capture makes the callback move-only
    fon::visit([factor = std::make_unique<int32_t>(2), &result](auto& /*visitor*/, auto& value) {
        result += value * *factor;
    }, data);
    CHECK(result == 10);
}

namespace {
struct WithStringView {
    std::string_view view;
    char const* cstr{""};

    static void reflect(auto& visitor, auto& self) {
        visitor["view"] % self.view;
        visitor["cstr"] % self.cstr;
    }
};
}

TEST_CASE("test binary serialization of empty std::string_view and char const*", "[binary][struct][string_view][serialize]") {
    auto buffer = fon::binary::serialize(WithStringView{});

    auto expected = std::vector<std::byte>{
        std::byte{0x04}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, // "view".size()
        std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00},
        std::byte{'v'},  std::byte{'i'},  std::byte{'e'},  std::byte{'w'},
        std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, // view.size()
        std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00},
        std::byte{0x04}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, // "cstr".size()
        std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00},
        std::byte{'c'},  std::byte{'s'},  std::byte{'t'},  std::byte{'r'},
        std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, // cstr size
        std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00},
    };
    CHECK(buffer == expected);
}

TEST_CASE("test binary deserialization from a std::span", "[binary][struct][deserialize]") {
    auto buffer = fon::binary::serialize(std::vector<int32_t>{1, 2, 3});

    // e.g. a buffer embedded in a larger block of memory
    auto block = std::vector<std::byte>(4, std::byte{0xff});
    block.insert(block.end(), buffer.begin(), buffer.end());
    auto view = std::span<std::byte const>{block}.subspan(4);

    CHECK(fon::binary::deserialize<std::vector<int32_t>>(view) == std::vector<int32_t>{1, 2, 3});
}

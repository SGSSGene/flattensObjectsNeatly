// SPDX-FileCopyrightText: 2024 Simon Gene Gottlieb
// SPDX-License-Identifier: CC0-1.0
#include <catch2/catch_all.hpp>
#include <fon/yaml.h>
#include <fon/std/all.h>

namespace {
struct A {
    std::vector<int32_t> xs;

    constexpr static void reflect(auto& visitor, auto& self) {
        visitor["xs"] % self.xs;
    }
};

auto asString(YAML::Node node) -> std::string {
    YAML::Emitter emit;
    emit << node;
    return emit.c_str();
}
}

TEST_CASE("test yaml serialization of struct A", "[yaml][struct][serialize]") {
    auto data = A{{10, 20, 30}};
    auto node = fon::yaml::serialize(data);

    INFO(asString(node));

    REQUIRE(node.IsMap());
    REQUIRE(node["xs"].IsSequence());
    REQUIRE(node["xs"].size() == 3);
    REQUIRE(node["xs"][0].as<int32_t>() == 10);
    REQUIRE(node["xs"][1].as<int32_t>() == 20);
    REQUIRE(node["xs"][2].as<int32_t>() == 30);
}

TEST_CASE("test yaml deserialization of struct A", "[yaml][struct][deserialize]") {
    YAML::Node node;
    node["xs"][0] = 10;
    node["xs"][1] = 20;
    node["xs"][2] = 30;
    auto data = fon::yaml::deserialize<A>(node);
    REQUIRE(data.xs.size() == 3);
    REQUIRE(data.xs == (std::vector<int32_t>{10, 20, 30}));
}

namespace {
struct B {
    struct C {
        int32_t x;

        constexpr static void reflect(auto& visitor, auto& self) {
            visitor["x"] % self.x;
        }
    };
    std::map<std::string, C> infos;

    constexpr static void reflect(auto& visitor, auto& self) {
        visitor["infos"] % self.infos;
    }
};
}

TEST_CASE("test yaml serialization of maps with structs", "[yaml][struct][std][map][serialize]") {
    auto data = B{};
    data.infos["k1"].x = 10;
    data.infos["k2"].x = 20;

    auto node = fon::yaml::serialize(data);
    REQUIRE(node.IsMap());
    REQUIRE(node.size() == 1);
    REQUIRE(node["infos"].IsMap());
    REQUIRE(node["infos"].size() == 2);
    REQUIRE(node["infos"]["k1"]["x"].as<int>() == 10);
    REQUIRE(node["infos"]["k2"]["x"].as<int>() == 20);
}

TEST_CASE("test yaml deserialization of maps with structs", "[yaml][struct][std][map][deserialize]") {
    YAML::Node node;
    node["infos"]["k1"]["x"] = 10;
    node["infos"]["k2"]["x"] = 20;

    REQUIRE(node.IsMap());
    REQUIRE(node["infos"].IsMap());
    REQUIRE(node["infos"]["k1"].IsMap());
    REQUIRE(node["infos"]["k2"].IsMap());
    REQUIRE(node["infos"]["k1"]["x"].IsScalar());
    REQUIRE(node["infos"]["k2"]["x"].IsScalar());

    auto data = fon::yaml::deserialize<B>(node);

    REQUIRE(data.infos.size() == 2);
    REQUIRE(data.infos.find("k1") != data.infos.end());
    REQUIRE(data.infos.find("k2") != data.infos.end());
    REQUIRE(data.infos.at("k1").x == 10);
    REQUIRE(data.infos.at("k2").x == 20);
}

namespace {
struct D {
    std::vector<int32_t> xs;

    constexpr static void reflect(auto& visitor, auto& self) {
        visitor % self.xs;
    }
};
}

TEST_CASE("test yaml serialization of struct D (no name)", "[yaml][struct][serialize][direct]") {
    auto data = D{{10, 20, 30}};
    auto node = fon::yaml::serialize(data);
    REQUIRE(node.IsSequence());
    REQUIRE(node.size() == 3);
    REQUIRE(node[0].as<int32_t>() == 10);
    REQUIRE(node[1].as<int32_t>() == 20);
    REQUIRE(node[2].as<int32_t>() == 30);
}

TEST_CASE("test yaml deserialization of struct D (no name)", "[yaml][struct][deserialize][direct]") {
    YAML::Node node;
    node[0] = 10;
    node[1] = 20;
    node[2] = 30;
    auto data = fon::yaml::deserialize<D>(node);
    REQUIRE(data.xs == (std::vector<int32_t>{10, 20, 30}));
}

namespace {
struct ErrorPath {
    std::vector<int8_t> list;
    std::map<std::string, int32_t> map;

    static void reflect(auto& visitor, auto& self) {
        visitor["list"] % self.list;
        visitor["map"]  % self.map;
    }
};
}

TEST_CASE("test yaml deserialization errors report the path", "[yaml][error][deserialize]") {
    using Catch::Matchers::ContainsSubstring;
    auto node = YAML::Load("list: [1, 2, 300]\nmap: {}\n");
    CHECK_THROWS_WITH(fon::yaml::deserialize<ErrorPath>(node),
                      ContainsSubstring("\"/list/2\"") && ContainsSubstring("value out of range") && ContainsSubstring("line 0"));

    auto node2 = YAML::Load("list: []\nmap:\n  k: abc\n");
    CHECK_THROWS_WITH(fon::yaml::deserialize<ErrorPath>(node2), ContainsSubstring("\"/map/k\"") && ContainsSubstring("line 2"));
}

namespace {
struct StrictInner {
    int32_t a{};
    std::map<std::string, int32_t> m;
};
struct StrictOuter {
    int32_t x{};
    StrictInner inner;
    std::optional<int32_t> opt;
};
}

TEST_CASE("test yaml deserialization with strict keys", "[yaml][struct][strict][deserialize]") {
    auto data = StrictOuter{1, StrictInner{2, {{"k", 3}}}, std::nullopt};
    auto res = fon::yaml::deserialize<StrictOuter>(fon::yaml::serialize(data), fon::keys::strict);
    CHECK(res.inner.m == data.inner.m);

    auto missing = YAML::Load("{x: 1, inner: {m: {k: 3}}, opt: ~}");
    CHECK_NOTHROW(fon::yaml::deserialize<StrictOuter>(missing, fon::keys::lenient));
    CHECK_THROWS_WITH(fon::yaml::deserialize<StrictOuter>(missing, fon::keys::strict),
                      Catch::Matchers::ContainsSubstring("/inner") && Catch::Matchers::ContainsSubstring("missing key \"a\""));

    auto unknown = YAML::Load("{x: 1, inner: {a: 2, b: 5, m: {k: 3}}, opt: ~}");
    CHECK_NOTHROW(fon::yaml::deserialize<StrictOuter>(unknown, fon::keys::lenient));
    CHECK_THROWS_WITH(fon::yaml::deserialize<StrictOuter>(unknown, fon::keys::strict),
                      Catch::Matchers::ContainsSubstring("unknown key \"b\""));
    CHECK_THROWS(fon::yaml::deserialize<StrictOuter>(unknown)); // strict is the default
}

namespace {
struct NoKeys {};
}

TEST_CASE("test yaml deserialization of structs without keys", "[yaml][struct][strict][deserialize]") {
    CHECK_NOTHROW(fon::yaml::deserialize<NoKeys>(fon::yaml::serialize(NoKeys{})));
    CHECK_NOTHROW(fon::yaml::deserialize<std::tuple<>>(YAML::Load("~")));
    CHECK_NOTHROW(fon::yaml::deserialize<NoKeys>(YAML::Load("{}")));
    CHECK_THROWS_WITH(fon::yaml::deserialize<NoKeys>(YAML::Load("5")), Catch::Matchers::ContainsSubstring("expected a map"));
    CHECK_THROWS_WITH(fon::yaml::deserialize<std::tuple<>>(YAML::Load("abc")), Catch::Matchers::ContainsSubstring("expected a map"));
    CHECK_NOTHROW(fon::yaml::deserialize<NoKeys>(YAML::Load("5"), fon::keys::lenient));
}

namespace {
struct UnchangedInner {
    int32_t a{1};
};
struct UnchangedOuter {
    int32_t x{};
    UnchangedInner in;
    std::vector<int32_t> v;
};
}

TEST_CASE("test yaml deserialization leaves the input unchanged", "[yaml][struct][deserialize]") {
    for (auto text : {"{x: 1, in: ~, v: [1, 2]}", "{x: 1, v: ~}", "{x: 1, in: {a: 2, b: 3}, v: []}"}) {
        INFO(text);
        auto node = YAML::Load(text);
        auto before = YAML::Dump(node);
        try { (void)fon::yaml::deserialize<UnchangedOuter>(node); } catch (std::exception const&) {}
        CHECK(YAML::Dump(node) == before);
        (void)fon::yaml::deserialize<UnchangedOuter>(node, fon::keys::lenient);
        CHECK(YAML::Dump(node) == before);
    }

    // tuples saved as sequences
    auto node = YAML::Load("[1, abc]");
    auto before = YAML::Dump(node);
    auto res = fon::yaml::deserialize<std::tuple<int32_t, std::string>>(node);
    CHECK(res == std::tuple<int32_t, std::string>{1, "abc"});
    CHECK(YAML::Dump(node) == before);
}

namespace {
struct QuotedKeys {
    int32_t a{}, b{}, c{}, d{}, e{}, f{};

    static void reflect(auto& visitor, auto& self) {
        visitor["a: b"] % self.a;
        visitor["true"] % self.b;
        visitor[""]     % self.c;
        visitor["null"] % self.d;
        visitor["#x"]   % self.e;
        visitor["123"]  % self.f;
    }
};
auto operator==(QuotedKeys const& l, QuotedKeys const& r) -> bool {
    return std::tie(l.a, l.b, l.c, l.d, l.e, l.f) == std::tie(r.a, r.b, r.c, r.d, r.e, r.f);
}
}

TEST_CASE("test yaml roundtrip of struct keys that need quoting", "[yaml][struct][serialize][deserialize]") {
    auto data = QuotedKeys{1, 2, 3, 4, 5, 6};
    YAML::Emitter emit;
    emit << fon::yaml::serialize(data);
    INFO(emit.c_str());
    CHECK(fon::yaml::deserialize<QuotedKeys>(fon::yaml::serialize(data)) == data);
    CHECK(fon::yaml::deserialize<QuotedKeys>(YAML::Load(emit.c_str())) == data);
    CHECK(fon::yaml::deserialize<QuotedKeys>(YAML::Load(emit.c_str()), fon::keys::lenient) == data);
}

TEST_CASE("test yaml deserialization of structs with duplicate keys", "[yaml][struct][strict][deserialize]") {
    auto node = YAML::Load("{x: 1, inner: {a: 2, m: {}}, opt: ~, x: 3}");
    CHECK_THROWS_WITH(fon::yaml::deserialize<StrictOuter>(node), Catch::Matchers::ContainsSubstring("duplicate key \"x\""));
    CHECK(fon::yaml::deserialize<StrictOuter>(node, fon::keys::lenient).x == 1); // lenient: the first one
    CHECK(fon::yaml::deserialize<StrictOuter>(YAML::Load("{x: 1, inner: {a: 2, m: {}}, opt: ~}")).x == 1);
}

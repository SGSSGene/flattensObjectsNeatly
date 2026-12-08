// SPDX-FileCopyrightText: 2024 Simon Gene Gottlieb
// SPDX-License-Identifier: CC0-1.0
#include <catch2/catch_all.hpp>
#include <fon/json.h>
#include <fon/std/all.h>

namespace {
struct A {
    std::vector<int32_t> xs;
};

}

TEST_CASE("test json serialization of struct A using reflect", "[json][struct][serialize][reflect]") {
    auto data = A{{10, 20, 30}};
    auto node = fon::json::serialize(data);

    INFO(node.toStyledString());

    REQUIRE(node.isObject());
    REQUIRE(node["xs"].isArray());
    REQUIRE(node["xs"].size() == 3);
    REQUIRE(node["xs"][0].asInt() == 10);
    REQUIRE(node["xs"][1].asInt() == 20);
    REQUIRE(node["xs"][2].asInt() == 30);
}

TEST_CASE("test json deserialization of struct A using reflect", "[json][struct][deserialize]") {
    Json::Value node;
    node["xs"][0] = 10;
    node["xs"][1] = 20;
    node["xs"][2] = 30;
    auto data = fon::json::deserialize<A>(node);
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

TEST_CASE("test json serialization of maps with structs using reflect", "[json][struct][std][map][serialize][reflect]") {
    auto data = B{};
    data.infos["k1"].x = 10;
    data.infos["k2"].x = 20;

    auto node = fon::json::serialize(data);
    REQUIRE(node.isObject());
    REQUIRE(node.size() == 1);
    REQUIRE(node["infos"].isObject());
    REQUIRE(node["infos"].size() == 2);
    REQUIRE(node["infos"]["k1"]["x"].as<int>() == 10);
    REQUIRE(node["infos"]["k2"]["x"].as<int>() == 20);
}

TEST_CASE("test json deserialization of maps with structs using reflect", "[json][struct][std][map][deserialize][reflect]") {
    Json::Value node;
    node["infos"]["k1"]["x"] = 10;
    node["infos"]["k2"]["x"] = 20;

    REQUIRE(node.isObject());
    REQUIRE(node["infos"].isObject());
    REQUIRE(node["infos"]["k1"].isObject());
    REQUIRE(node["infos"]["k2"].isObject());
    REQUIRE(node["infos"]["k1"]["x"].isInt());
    REQUIRE(node["infos"]["k2"]["x"].isInt());

    auto data = fon::json::deserialize<B>(node);

    REQUIRE(data.infos.size() == 2);
    REQUIRE(data.infos.find("k1") != data.infos.end());
    REQUIRE(data.infos.find("k2") != data.infos.end());
    REQUIRE(data.infos.at("k1").x == 10);
    REQUIRE(data.infos.at("k2").x == 20);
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
auto parseJson(std::string const& text) -> Json::Value {
    auto node = Json::Value{};
    auto reader = std::unique_ptr<Json::CharReader>{Json::CharReaderBuilder{}.newCharReader()};
    std::string errs;
    REQUIRE(reader->parse(text.data(), text.data() + text.size(), &node, &errs));
    return node;
}
}

TEST_CASE("test json deserialization errors report the path", "[json][error][deserialize]") {
    using Catch::Matchers::ContainsSubstring;
    auto node = parseJson(R"({"list": [1, 2, 300], "map": {}})");
    CHECK_THROWS_WITH(fon::json::deserialize<ErrorPath>(node),
                      ContainsSubstring("\"/list/2\"") && ContainsSubstring("value out of range") && ContainsSubstring("offset 16"));

    auto node2 = parseJson(R"({"list": [], "map": {"k": "abc"}})");
    CHECK_THROWS_WITH(fon::json::deserialize<ErrorPath>(node2), ContainsSubstring("\"/map/k\""));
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

TEST_CASE("test json deserialization with strict keys", "[json][struct][strict][deserialize]") {
    auto data = StrictOuter{1, StrictInner{2, {{"k", 3}}}, std::nullopt};
    auto json = fon::json::serialize(data);

    SECTION("complete input loads") {
        auto res = fon::json::deserialize<StrictOuter>(json, fon::keys::strict);
        CHECK(res.inner.m == data.inner.m);
    }
    SECTION("missing key throws") {
        json["inner"].removeMember("a");
        CHECK_NOTHROW(fon::json::deserialize<StrictOuter>(json, fon::keys::lenient));
        CHECK_THROWS_WITH(fon::json::deserialize<StrictOuter>(json, fon::keys::strict),
                          Catch::Matchers::ContainsSubstring("/inner") && Catch::Matchers::ContainsSubstring("missing key \"a\""));
    }
    SECTION("unknown key throws") {
        json["inner"]["b"] = 5;
        CHECK_NOTHROW(fon::json::deserialize<StrictOuter>(json, fon::keys::lenient));
        CHECK_THROWS_WITH(fon::json::deserialize<StrictOuter>(json, fon::keys::strict),
                          Catch::Matchers::ContainsSubstring("unknown key \"b\""));
        CHECK_THROWS(fon::json::deserialize<StrictOuter>(json)); // strict is the default
    }
}

namespace {
struct NullInner {
    int32_t a{7};
};
struct NullOuter {
    NullInner inner;
    std::optional<int32_t> opt;
    Json::Value raw{"default"};
};
}

TEST_CASE("test json deserialization of null struct members", "[json][struct][strict][null][deserialize]") {
    auto json = Json::Value{Json::objectValue};
    json["inner"] = Json::Value{};
    json["opt"]   = Json::Value{};
    json["raw"]   = Json::Value{};

    // strict: a null struct is missing its keys
    CHECK_THROWS_WITH(fon::json::deserialize<NullOuter>(json),
                      Catch::Matchers::ContainsSubstring("/inner") && Catch::Matchers::ContainsSubstring("missing key \"a\""));

    // lenient: null keeps the default
    auto res = fon::json::deserialize<NullOuter>(json, fon::keys::lenient);
    CHECK(res.inner.a == 7);

    // null for an optional and a Json::Value is fine in strict mode
    json["inner"]["a"] = 1;
    res = fon::json::deserialize<NullOuter>(json);
    CHECK(res.inner.a == 1);
    CHECK(!res.opt);
    CHECK(res.raw.isNull()); // an explicit null is loaded, not the default
}

namespace {
struct NullScalars {
    int32_t x{5};
    std::string s{"d"};
    double d{1.5};
    bool b{true};
};
}

TEST_CASE("test json deserialization of null scalar members", "[json][struct][strict][null][deserialize]") {
    using Catch::Matchers::ContainsSubstring;
    auto json = fon::json::serialize(NullScalars{});
    for (auto const& [name, expected] : {std::pair{"x", "expected an integer"}, {"s", "expected a string"},
                                         {"d", "expected a number"}, {"b", "expected a boolean"}}) {
        INFO(name);
        auto withNull = json;
        withNull[name] = Json::Value{};
        // strict: null is rejected
        CHECK_THROWS_WITH(fon::json::deserialize<NullScalars>(withNull),
                          ContainsSubstring(std::string{"/"} + name) && ContainsSubstring(expected));
        // lenient: null keeps the default
        auto res = fon::json::deserialize<NullScalars>(withNull, fon::keys::lenient);
        CHECK(res.x == 5);
        CHECK(res.s == "d");
        CHECK(res.d == 1.5);
        CHECK(res.b);
    }
}

namespace {
struct NoKeys {};
}

TEST_CASE("test json deserialization of structs without keys", "[json][struct][strict][deserialize]") {
    CHECK_NOTHROW(fon::json::deserialize<NoKeys>(fon::json::serialize(NoKeys{})));
    CHECK_NOTHROW(fon::json::deserialize<std::tuple<>>(Json::Value{}));
    CHECK_THROWS_WITH(fon::json::deserialize<NoKeys>(Json::Value{5}), Catch::Matchers::ContainsSubstring("expected an object"));
    CHECK_THROWS_WITH(fon::json::deserialize<std::tuple<>>(Json::Value{"abc"}), Catch::Matchers::ContainsSubstring("expected an object"));
    CHECK_NOTHROW(fon::json::deserialize<NoKeys>(Json::Value{5}, fon::keys::lenient));
}

TEST_CASE("test json deserialization of a missing member of a const document", "[json][struct][strict][deserialize]") {
    // doc["missing"] of a const document returns jsoncpp's shared null singleton
    auto const doc = Json::Value{Json::objectValue};
    CHECK_THROWS_WITH(fon::json::deserialize<NullInner>(doc["missing"]), Catch::Matchers::ContainsSubstring("missing key \"a\""));
    CHECK(fon::json::deserialize<NullInner>(doc["missing"], fon::keys::lenient).a == 7);
    CHECK(!fon::json::deserialize<std::optional<int32_t>>(doc["missing"]));
}

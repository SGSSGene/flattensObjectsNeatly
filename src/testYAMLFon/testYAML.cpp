// SPDX-FileCopyrightText: 2024 Simon Gene Gottlieb
// SPDX-License-Identifier: CC0-1.0
#include <catch2/catch_all.hpp>

#include <fon/yaml.h>
#include <fon/std/all.h>

namespace {

struct B {
    YAML::Node node;

    constexpr static void reflect(auto& visitor, auto& self) {
        visitor["node"] % self.node;
    }
};

TEST_CASE("test yaml serialization of YAML::Node", "[yaml][serialize][yaml-cpp]") {
    auto data = B{};
    data.node["foo"] = "bar";

    auto node = fon::yaml::serialize(data);

    REQUIRE(node.IsMap());
    REQUIRE(node["node"].IsMap());
    CHECK(node["node"]["foo"].as<std::string>() == "bar");
}

TEST_CASE("test yaml deserialization of YAML::Node", "[yaml][deserialize][yaml-cpp]") {
    YAML::Node node;
    node["node"]["foo"] = "bar";

    auto data = fon::yaml::deserialize<B>(node);
    REQUIRE(data.node.IsMap());
    CHECK(data.node["foo"].as<std::string>() == "bar");
}

TEST_CASE("test yaml deserialization of YAML::Node inside tuples", "[yaml][deserialize][yaml-cpp][tuple]") {
    YAML::Node node;
    node.push_back("bar");
    node.push_back("blub");

    auto data = fon::yaml::deserialize<std::tuple<YAML::Node>>(node, fon::keys::lenient); // ignores the extra element
    REQUIRE(std::get<0>(data).IsScalar());
    CHECK(std::get<0>(data).as<std::string>() == "bar");
}


}

TEST_CASE("test yaml error locations", "[yaml][deserialize][error]") {
    // parsed nodes report their position
    CHECK_THROWS_WITH(fon::yaml::deserialize<int32_t>(YAML::Load("abc")),
                      Catch::Matchers::ContainsSubstring(" in line 0:0"));

    // nodes built in code have no position
    auto node = YAML::Node{};
    node = "abc";
    CHECK_THROWS_WITH(fon::yaml::deserialize<int32_t>(node),
                      !Catch::Matchers::ContainsSubstring(" in line"));
}

TEST_CASE("test yaml deserialization of null into std::string throws", "[yaml][string][null][deserialize]") {
    auto toText = [](auto const& v) {
        YAML::Emitter emit;
        emit << fon::yaml::serialize(v);
        return YAML::Load(emit.c_str());
    };
    CHECK_THROWS_WITH(fon::yaml::deserialize<std::string>(YAML::Load("~")), Catch::Matchers::ContainsSubstring("expected a string"));
    CHECK_THROWS_WITH(fon::yaml::deserialize<std::string>(YAML::Load("null")), Catch::Matchers::ContainsSubstring("expected a string"));
    CHECK_THROWS_AS(fon::yaml::deserialize<std::string>(YAML::Load("[a]")), std::runtime_error);

    // strings that look like null still round-trip through yaml text, they are quoted
    for (std::string s : {"null", "~", "Null", "NULL", "", " ", "12"}) {
        INFO(s);
        CHECK(fon::yaml::deserialize<std::string>(toText(s)) == s);
    }
}

TEST_CASE("test yaml roundtrip of long double through text", "[yaml][float][long double][serialize][deserialize]") {
    // binary and json reject long double at compile time, yaml stores it as text
    long double data = 0.1L;
    YAML::Emitter emit;
    emit << fon::yaml::serialize(data);
    CHECK(fon::yaml::deserialize<long double>(YAML::Load(emit.c_str())) == data);
}

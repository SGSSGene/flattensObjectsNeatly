// SPDX-FileCopyrightText: 2024 Simon Gene Gottlieb
// SPDX-License-Identifier: CC0-1.0
#include <catch2/catch_all.hpp>
#include <fon/json.h>
#include <fon/std/all.h>

TEST_CASE("test json serialization of float", "[json][float][serialize]") {
    SECTION("positive number") {
        float data {1.34}; // "random" number
        auto node = fon::json::serialize(data);
        REQUIRE(node.isDouble());
        REQUIRE(node.asFloat() == 1.34f);
    }

    SECTION("small number") {
        float data {-0.45}; // "random" number
        auto node = fon::json::serialize(data);
        REQUIRE(node.isDouble());
        REQUIRE(node.asFloat() == -0.45f);
    }
}

TEST_CASE("test json deserialization of float", "[json][float][deserialize]") {
    SECTION("positive number") {
        Json::Value node;
        node = 1.34; // "random" number
        auto data = fon::json::deserialize<float>(node);
        REQUIRE(data == 1.34f);
    }
    SECTION("small number") {
        Json::Value node;
        node = -0.45; // "random" number
        auto data = fon::json::deserialize<float>(node);
        REQUIRE(data == -0.45f);
    }
}
TEST_CASE("test json serialization of double", "[json][double][serialize]") {
    SECTION("positive number") {
        double data {1.34}; // "random" number
        auto node = fon::json::serialize(data);
        REQUIRE(node.isDouble());
        REQUIRE(node.asDouble() == 1.34);
    }

    SECTION("small number") {
        double data {-0.45}; // "random" number
        auto node = fon::json::serialize(data);
        REQUIRE(node.isDouble());
        REQUIRE(node.asDouble() == -0.45);
    }
}

TEST_CASE("test json deserialization of double", "[json][double][deserialize]") {
    SECTION("positive number") {
        Json::Value node;
        node = 1.34; // "random" number
        auto data = fon::json::deserialize<double>(node);
        REQUIRE(data == 1.34);
    }
    SECTION("small number") {
        Json::Value node;
        node = -0.45; // "random" number
        auto data = fon::json::deserialize<double>(node);
        REQUIRE(data == -0.45);
    }
}

TEST_CASE("test json roundtrip of non-finite floating point values through text", "[json][float][double][serialize][deserialize]") {
    // round trip through json text, using jsoncpp's default writer and reader
    auto throughText = []<typename T>(T v) {
        auto text = Json::writeString(Json::StreamWriterBuilder{}, fon::json::serialize(v));
        auto json = Json::Value{};
        auto errs = std::string{};
        auto reader = std::unique_ptr<Json::CharReader>{Json::CharReaderBuilder{}.newCharReader()};
        REQUIRE(reader->parse(text.data(), text.data() + text.size(), &json, &errs));
        return fon::json::deserialize<T>(json);
    };
    CHECK(std::isnan(throughText(std::numeric_limits<double>::quiet_NaN())));
    CHECK(std::isnan(throughText(std::numeric_limits<float>::quiet_NaN())));
    CHECK(throughText(std::numeric_limits<double>::infinity()) == std::numeric_limits<double>::infinity());
    CHECK(throughText(-std::numeric_limits<float>::infinity()) == -std::numeric_limits<float>::infinity());
    CHECK(throughText(1.5) == 1.5);

    CHECK(fon::json::serialize(std::numeric_limits<double>::quiet_NaN()) == Json::Value{"NaN"});
    CHECK(fon::json::serialize(-std::numeric_limits<double>::infinity()) == Json::Value{"-Infinity"});
    CHECK(fon::json::serialize(1.5).isDouble());
    CHECK_THROWS_AS(fon::json::deserialize<double>(Json::Value{"nan"}), std::runtime_error);
}

TEST_CASE("test json roundtrip of maps with non-finite floating point keys", "[json][float][double][std][map][serialize][deserialize]") {
    auto const inf = std::numeric_limits<double>::infinity();
    auto data = std::map<double, int32_t>{{-inf, 1}, {1.5, 2}, {inf, 3}};
    CHECK(fon::json::deserialize<std::map<double, int32_t>>(fon::json::serialize(data)) == data);

    auto withNaN = std::unordered_map<float, int32_t>{{std::numeric_limits<float>::quiet_NaN(), 4}};
    auto res = fon::json::deserialize<std::unordered_map<float, int32_t>>(fon::json::serialize(withNaN));
    REQUIRE(res.size() == 1);
    CHECK(std::isnan(res.begin()->first));
    CHECK(res.begin()->second == 4);

    // the strings are only accepted for floating point keys
    auto node = Json::Value{Json::objectValue};
    node["Infinity"] = 1;
    CHECK_THROWS_AS((fon::json::deserialize<std::map<int32_t, int32_t>>(node)), std::runtime_error);
}

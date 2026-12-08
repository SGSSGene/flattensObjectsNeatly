// SPDX-FileCopyrightText: 2024 Simon Gene Gottlieb
// SPDX-License-Identifier: CC0-1.0
#include <catch2/catch_all.hpp>
#include <fon/json.h>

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

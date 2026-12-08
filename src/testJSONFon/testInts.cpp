// SPDX-FileCopyrightText: 2024 Simon Gene Gottlieb
// SPDX-License-Identifier: CC0-1.0
#include <catch2/catch_all.hpp>
#include <fon/json.h>

TEST_CASE("test json serialization of int8_t", "[json][int8_t][serialize]") {
    SECTION("positive number") {
        int8_t data {7}; // "random" number
        auto node = fon::json::serialize(data);
        REQUIRE(node.isInt());
        REQUIRE(node.asInt() == 7);
    }

    SECTION("small number") {
        int8_t data {-7}; // "random" number
        auto node = fon::json::serialize(data);
        REQUIRE(node.isInt());
        REQUIRE(node.asInt() == -7);
    }

    SECTION("max number") {
        int8_t data {127};
        auto node = fon::json::serialize(data);
        REQUIRE(node.isInt());
        REQUIRE(node.asInt() == 127);
    }

    SECTION("min number") {
        int8_t data {-128};
        auto node = fon::json::serialize(data);
        REQUIRE(node.isInt());
        REQUIRE(node.asInt() == -128);
    }

}

TEST_CASE("test json deserialization of int8_t", "[json][int8_t][deserialize]") {
    SECTION("positive number") {
        Json::Value node;
        node = 7; // "random" number
        auto data = fon::json::deserialize<int8_t>(node);
        REQUIRE(data == 7);
    }
    SECTION("small number") {
        Json::Value node;
        node = -7; // "random" number
        auto data = fon::json::deserialize<int8_t>(node);
        REQUIRE(data == -7);
    }
    SECTION("max number") {
        Json::Value node;
        node = 127;
        auto data = fon::json::deserialize<int8_t>(node);
        REQUIRE(data == 127);
    }
    SECTION("min number") {
        Json::Value node;
        node = -128;
        auto data = fon::json::deserialize<int8_t>(node);
        REQUIRE(data == -128);
    }

    SECTION("number above range") {
        Json::Value node;
        node = 128;
        REQUIRE_THROWS(fon::json::deserialize<int8_t>(node));
    }
    SECTION("number below range") {
        Json::Value node;
        node = -129;
        REQUIRE_THROWS(fon::json::deserialize<int8_t>(node));
    }
}
TEST_CASE("test json serialization of uint8_t", "[json][uint8_t][serialize]") {
    SECTION("positive number") {
        uint8_t data {7}; // "random" number
        auto node = fon::json::serialize(data);
        REQUIRE(node.isUInt());
        REQUIRE(node.asUInt() == 7);
    }

    SECTION("max number") {
        uint8_t data {255};
        auto node = fon::json::serialize(data);
        REQUIRE(node.isUInt());
        REQUIRE(node.asUInt() == 255);
    }

    SECTION("min number") {
        uint8_t data {0};
        auto node = fon::json::serialize(data);
        REQUIRE(node.isUInt());
        REQUIRE(node.asUInt() == 0);
    }
}

TEST_CASE("test json deserialization of uint8_t", "[json][uint8_t][deserialize]") {
    SECTION("positive number") {
        Json::Value node;
        node = 7; // "random" number
        auto data = fon::json::deserialize<uint8_t>(node);
        REQUIRE(data == 7);
    }
    SECTION("max number") {
        Json::Value node;
        node = 255;
        auto data = fon::json::deserialize<uint8_t>(node);
        REQUIRE(data == 255);
    }
    SECTION("min number") {
        Json::Value node;
        node = 0;
        auto data = fon::json::deserialize<uint8_t>(node);
        REQUIRE(data == 0);
    }

    SECTION("number above range") {
        Json::Value node;
        node = 256;
        REQUIRE_THROWS(fon::json::deserialize<uint8_t>(node));
    }
    SECTION("number below range") {
        Json::Value node;
        node = -1;
        REQUIRE_THROWS(fon::json::deserialize<uint8_t>(node));
    }
}

TEST_CASE("test json serialization of int16_t", "[json][int16_t][serialize]") {
    SECTION("positive number") {
        int16_t data {7}; // "random" number
        auto node = fon::json::serialize(data);
        REQUIRE(node.isInt());
        REQUIRE(node.asInt() == 7);
    }

    SECTION("max number") {
        int16_t data {std::numeric_limits<int16_t>::max()};
        auto node = fon::json::serialize(data);
        REQUIRE(node.isInt());
        REQUIRE(node.asInt() == std::numeric_limits<int16_t>::max());
    }

    SECTION("min number") {
        int16_t data {std::numeric_limits<int16_t>::min()};
        auto node = fon::json::serialize(data);
        REQUIRE(node.isInt());
        REQUIRE(node.asInt() == std::numeric_limits<int16_t>::min());
    }
}

TEST_CASE("test json deserialization of int16_t", "[json][int16_t][deserialize]") {
    SECTION("positive number") {
        Json::Value node;
        node = 7; // "random" number
        auto data = fon::json::deserialize<int16_t>(node);
        REQUIRE(data == 7);
    }
    SECTION("max number") {
        Json::Value node;
        node = std::numeric_limits<int16_t>::max();
        auto data = fon::json::deserialize<int16_t>(node);
        REQUIRE(data == std::numeric_limits<int16_t>::max());
    }
    SECTION("min number") {
        Json::Value node;
        node = std::numeric_limits<int16_t>::min();
        auto data = fon::json::deserialize<int16_t>(node);
        REQUIRE(data == std::numeric_limits<int16_t>::min());
    }

    SECTION("number above range") {
        Json::Value node;
        node = std::numeric_limits<int16_t>::max() + 1;
        REQUIRE_THROWS(fon::json::deserialize<int16_t>(node));
    }
    SECTION("number below range") {
        Json::Value node;
        node = std::numeric_limits<int16_t>::min() - 1;
        REQUIRE_THROWS(fon::json::deserialize<int16_t>(node));
    }
}

TEST_CASE("test json serialization of uint16_t", "[json][uint16_t][serialize]") {
    SECTION("positive number") {
        uint16_t data {7}; // "random" number
        auto node = fon::json::serialize(data);
        REQUIRE(node.isUInt());
        REQUIRE(node.asUInt() == 7);
    }

    SECTION("max number") {
        uint16_t data {std::numeric_limits<uint16_t>::max()};
        auto node = fon::json::serialize(data);
        REQUIRE(node.isUInt());
        REQUIRE(node.asUInt() == std::numeric_limits<uint16_t>::max());
    }

    SECTION("min number") {
        uint16_t data {std::numeric_limits<uint16_t>::min()};
        auto node = fon::json::serialize(data);
        REQUIRE(node.isUInt());
        REQUIRE(node.asUInt() == std::numeric_limits<uint16_t>::min());
    }
}

TEST_CASE("test json deserialization of uint16_t", "[json][uint16_t][deserialize]") {
    SECTION("positive number") {
        Json::Value node;
        node = 7; // "random" number
        auto data = fon::json::deserialize<uint16_t>(node);
        REQUIRE(data == 7);
    }
    SECTION("max number") {
        Json::Value node;
        node = std::numeric_limits<uint16_t>::max();
        auto data = fon::json::deserialize<uint16_t>(node);
        REQUIRE(data == std::numeric_limits<uint16_t>::max());
    }
    SECTION("min number") {
        Json::Value node;
        node = std::numeric_limits<uint16_t>::min();
        auto data = fon::json::deserialize<uint16_t>(node);
        REQUIRE(data == std::numeric_limits<uint16_t>::min());
    }

    SECTION("number above range") {
        Json::Value node;
        node = std::numeric_limits<uint16_t>::max() + 1;
        REQUIRE_THROWS(fon::json::deserialize<uint16_t>(node));
    }
    SECTION("number below range") {
        Json::Value node;
        node = -1;
//        auto data = fon::json::deserialize<uint16_t>(node);
//        std::cout << data << "\n";
        REQUIRE_THROWS(fon::json::deserialize<uint16_t>(node));
    }
}
TEST_CASE("test json serialization of int32_t", "[json][int32_t][serialize]") {
    SECTION("positive number") {
        int32_t data {7}; // "random" number
        auto node = fon::json::serialize(data);
        REQUIRE(node.isInt());
        REQUIRE(node.asInt() == 7);
    }

    SECTION("max number") {
        int32_t data {std::numeric_limits<int32_t>::max()};
        auto node = fon::json::serialize(data);
        REQUIRE(node.isInt());
        REQUIRE(node.asInt() == std::numeric_limits<int32_t>::max());
    }

    SECTION("min number") {
        int32_t data {std::numeric_limits<int32_t>::min()};
        auto node = fon::json::serialize(data);
        REQUIRE(node.isInt());
        REQUIRE(node.asInt() == std::numeric_limits<int32_t>::min());
    }
}

TEST_CASE("test json deserialization of int32_t", "[json][int32_t][deserialize]") {
    SECTION("positive number") {
        Json::Value node;
        node = 7; // "random" number
        auto data = fon::json::deserialize<int32_t>(node);
        REQUIRE(data == 7);
    }
    SECTION("max number") {
        Json::Value node;
        node = std::numeric_limits<int32_t>::max();
        auto data = fon::json::deserialize<int32_t>(node);
        REQUIRE(data == std::numeric_limits<int32_t>::max());
    }
    SECTION("min number") {
        Json::Value node;
        node = std::numeric_limits<int32_t>::min();
        auto data = fon::json::deserialize<int32_t>(node);
        REQUIRE(data == std::numeric_limits<int32_t>::min());
    }

    SECTION("number above range") {
        Json::Value node;
        node = std::numeric_limits<int32_t>::max() + int64_t{1};
        REQUIRE_THROWS(fon::json::deserialize<int32_t>(node));
    }
    SECTION("number below range") {
        Json::Value node;
        node = std::numeric_limits<int32_t>::min() - int64_t{1};
        REQUIRE_THROWS(fon::json::deserialize<int32_t>(node));
    }
}

TEST_CASE("test json serialization of uint32_t", "[json][uint32_t][serialize]") {
    SECTION("positive number") {
        uint32_t data {7}; // "random" number
        auto node = fon::json::serialize(data);
        REQUIRE(node.isUInt());
        REQUIRE(node.asUInt() == 7);
    }

    SECTION("max number") {
        uint32_t data {std::numeric_limits<uint32_t>::max()};
        auto node = fon::json::serialize(data);
        REQUIRE(node.isUInt());
        REQUIRE(node.asUInt() == std::numeric_limits<uint32_t>::max());
    }

    SECTION("min number") {
        uint32_t data {std::numeric_limits<uint32_t>::min()};
        auto node = fon::json::serialize(data);
        REQUIRE(node.isUInt());
        REQUIRE(node.asUInt() == std::numeric_limits<uint32_t>::min());
    }
}

TEST_CASE("test json deserialization of uint32_t", "[json][uint32_t][deserialize]") {
    SECTION("positive number") {
        Json::Value node;
        node = 7; // "random" number
        auto data = fon::json::deserialize<uint32_t>(node);
        REQUIRE(data == 7);
    }
    SECTION("max number") {
        Json::Value node;
        node = std::numeric_limits<uint32_t>::max();
        auto data = fon::json::deserialize<uint32_t>(node);
        REQUIRE(data == std::numeric_limits<uint32_t>::max());
    }
    SECTION("min number") {
        Json::Value node;
        node = std::numeric_limits<uint32_t>::min();
        auto data = fon::json::deserialize<uint32_t>(node);
        REQUIRE(data == std::numeric_limits<uint32_t>::min());
    }

    SECTION("number above range") {
        Json::Value node;
        node = std::numeric_limits<uint32_t>::max() + uint64_t{1};
        REQUIRE_THROWS(fon::json::deserialize<uint32_t>(node));
    }
    SECTION("number below range") {
        Json::Value node;
        node = int64_t{std::numeric_limits<uint32_t>::min()} - int64_t{1};
        REQUIRE_THROWS(fon::json::deserialize<uint32_t>(node));
    }
}
TEST_CASE("test json serialization of int64_t", "[json][int64_t][serialize]") {
    SECTION("positive number") {
        int64_t data {7}; // "random" number
        auto node = fon::json::serialize(data);
        REQUIRE(node.isInt());
        REQUIRE(node.asInt() == 7);
    }

    SECTION("max number") {
        int64_t data {std::numeric_limits<int64_t>::max()};
        auto node = fon::json::serialize(data);
        REQUIRE(node.isInt64());
        REQUIRE(node.asInt64() == std::numeric_limits<int64_t>::max());
    }

    SECTION("min number") {
        int64_t data {std::numeric_limits<int64_t>::min()};
        auto node = fon::json::serialize(data);
        REQUIRE(node.isInt64());
        REQUIRE(node.asInt64() == std::numeric_limits<int64_t>::min());
    }
}

TEST_CASE("test json deserialization of int64_t", "[json][int64_t][deserialize]") {
    SECTION("positive number") {
        Json::Value node;
        node = 7; // "random" number
        auto data = fon::json::deserialize<int64_t>(node);
        REQUIRE(data == 7);
    }
    SECTION("max number") {
        Json::Value node;
        node = std::numeric_limits<int64_t>::max();
        auto data = fon::json::deserialize<int64_t>(node);
        REQUIRE(data == std::numeric_limits<int64_t>::max());
    }
    SECTION("min number") {
        Json::Value node;
        node = std::numeric_limits<int64_t>::min();
        auto data = fon::json::deserialize<int64_t>(node);
        REQUIRE(data == std::numeric_limits<int64_t>::min());
    }
}

TEST_CASE("test json serialization of uint64_t", "[json][uint64_t][serialize]") {
    SECTION("positive number") {
        uint64_t data {7}; // "random" number
        auto node = fon::json::serialize(data);
        REQUIRE(node.isUInt64());
        REQUIRE(node.asUInt64() == 7);
    }

    SECTION("max number") {
        uint64_t data {std::numeric_limits<uint64_t>::max()};
        auto node = fon::json::serialize(data);
        REQUIRE(node.isUInt64());
        REQUIRE(node.asUInt64() == std::numeric_limits<uint64_t>::max());
    }

    SECTION("min number") {
        uint64_t data {std::numeric_limits<uint64_t>::min()};
        auto node = fon::json::serialize(data);
        REQUIRE(node.isUInt64());
        REQUIRE(node.asUInt64() == std::numeric_limits<uint64_t>::min());
    }
}

TEST_CASE("test json deserialization of uint64_t", "[json][uint64_t][deserialize]") {
    SECTION("positive number") {
        Json::Value node;
        node = 7; // "random" number
        auto data = fon::json::deserialize<uint64_t>(node);
        REQUIRE(data == 7);
    }
    SECTION("max number") {
        Json::Value node;
        node = std::numeric_limits<uint64_t>::max();
        auto data = fon::json::deserialize<uint64_t>(node);
        REQUIRE(data == std::numeric_limits<uint64_t>::max());
    }
    SECTION("min number") {
        Json::Value node;
        node = std::numeric_limits<uint64_t>::min();
        auto data = fon::json::deserialize<uint64_t>(node);
        REQUIRE(data == std::numeric_limits<uint64_t>::min());
    }
}

#ifdef __SIZEOF_INT128__
TEST_CASE("test json roundtrip of 128bit integers", "[json][int128][serialize][deserialize]") {
    auto values = std::vector<__int128_t>{
        0, 1, -1,
        static_cast<__int128_t>(1) << 100,
        -(static_cast<__int128_t>(1) << 100),
        std::numeric_limits<__int128_t>::max(),
        std::numeric_limits<__int128_t>::min(),
    };
    for (auto v : values) {
        auto node = fon::json::serialize(v);
        REQUIRE(node.isString());
        CHECK(fon::json::deserialize<__int128_t>(node) == v);
    }

    auto uvalues = std::vector<__uint128_t>{
        0, 1,
        static_cast<__uint128_t>(1) << 127,
        std::numeric_limits<__uint128_t>::max(),
    };
    for (auto v : uvalues) {
        auto node = fon::json::serialize(v);
        REQUIRE(node.isString());
        CHECK(fon::json::deserialize<__uint128_t>(node) == v);
    }
    CHECK(fon::json::serialize(std::numeric_limits<__uint128_t>::max()).asString() == "340282366920938463463374607431768211455");
    CHECK(fon::json::serialize(std::numeric_limits<__int128_t>::min()).asString() == "-170141183460469231731687303715884105728");
}
#endif

#ifdef __SIZEOF_INT128__
TEST_CASE("test json deserialization of invalid 128bit integers", "[json][int128][deserialize]") {
    for (auto s : {"", "-", "abc", "12a", "+1", " 1", "1.5",
                   "170141183460469231731687303715884105728",    // max + 1
                   "-170141183460469231731687303715884105729"}) { // min - 1
        INFO("input: \"" << s << "\"");
        CHECK_THROWS(fon::json::deserialize<__int128_t>(Json::Value{s}));
    }
    for (auto s : {"", "-", "-1", "-0", "abc",
                   "340282366920938463463374607431768211456"}) { // max + 1
        INFO("input: \"" << s << "\"");
        CHECK_THROWS(fon::json::deserialize<__uint128_t>(Json::Value{s}));
    }
    CHECK(fon::json::deserialize<__int128_t>(Json::Value{"-0"}) == 0);
    CHECK(fon::json::deserialize<__int128_t>(Json::Value{"007"}) == 7);
}
#endif

TEST_CASE("test json roundtrip of char and platform dependent integer types", "[json][int][char][serialize][deserialize]") {
    auto roundtrip = [](auto v) {
        using T = decltype(v);
        return fon::json::deserialize<T>(fon::json::serialize(v));
    };
    auto checkLimits = [&](auto v) {
        using T = decltype(v);
        CHECK(roundtrip(v) == v);
        CHECK(roundtrip(std::numeric_limits<T>::min()) == std::numeric_limits<T>::min());
        CHECK(roundtrip(std::numeric_limits<T>::max()) == std::numeric_limits<T>::max());
    };
    checkLimits(char{'a'});
    checkLimits(static_cast<signed char>(-5));
    checkLimits(static_cast<unsigned char>(200));
    checkLimits(wchar_t{L'x'});
    checkLimits(char8_t{u8'a'});
    checkLimits(char16_t{u'ü'});
    checkLimits(char32_t{U'\U0001F600'});
    checkLimits(short{-300});
    checkLimits(long{-70000});
    checkLimits(70000UL);
    checkLimits(-1LL);
    checkLimits(1ULL);

    CHECK_THROWS(fon::json::deserialize<char>(Json::Value{1000}));
    CHECK_THROWS(fon::json::deserialize<char16_t>(Json::Value{-1}));
}

TEST_CASE("test json deserialization rejects mismatched scalar types", "[json][int][bool][float][string][deserialize]") {
    // lossy or type-changing conversions are rejected
    CHECK_THROWS_AS(fon::json::deserialize<int32_t>(Json::Value{2.7}), std::runtime_error);
    CHECK_THROWS_AS(fon::json::deserialize<int32_t>(Json::Value{"12"}), std::runtime_error);
    CHECK_THROWS_AS(fon::json::deserialize<int32_t>(Json::Value{true}), std::runtime_error);
    CHECK_THROWS_AS(fon::json::deserialize<int64_t>(Json::Value{1.5}), std::runtime_error);
    CHECK_THROWS_AS(fon::json::deserialize<uint64_t>(Json::Value{-1}), std::runtime_error);
    CHECK_THROWS_AS(fon::json::deserialize<bool>(Json::Value{5}), std::runtime_error);
    CHECK_THROWS_AS(fon::json::deserialize<bool>(Json::Value{"true"}), std::runtime_error);
    CHECK_THROWS_AS(fon::json::deserialize<std::string>(Json::Value{12}), std::runtime_error);
    CHECK_THROWS_AS(fon::json::deserialize<std::string>(Json::Value{false}), std::runtime_error);
    CHECK_THROWS_AS(fon::json::deserialize<double>(Json::Value{true}), std::runtime_error);
    CHECK_THROWS_AS(fon::json::deserialize<float>(Json::Value{1e300}), std::runtime_error);

    // lossless conversions still work
    CHECK(fon::json::deserialize<int32_t>(Json::Value{3.0}) == 3);
    CHECK(fon::json::deserialize<uint64_t>(Json::Value{Json::Int64{5}}) == 5);
    CHECK(fon::json::deserialize<double>(Json::Value{5}) == 5.0);
    CHECK(fon::json::deserialize<float>(Json::Value{0.5}) == 0.5f);
}

// SPDX-FileCopyrightText: 2024 Simon Gene Gottlieb
// SPDX-License-Identifier: CC0-1.0
#include <catch2/catch_all.hpp>
#include <fon/binary.h>
#include <fon/std/all.h>

TEST_CASE("test binary serialization of std::string", "[yaml][std][string][serialize]") {
    auto data = std::string{"hallo welt"};
    auto buffer = fon::binary::serialize(data);

    auto expected = std::vector<std::byte>{
        std::byte{0x0a}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, // string size
        std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00},
        std::byte{'h'},  std::byte{'a'},  std::byte{'l'},  std::byte{'l'}, // actual string
        std::byte{'o'},  std::byte{' '},  std::byte{'w'},  std::byte{'e'},
        std::byte{'l'},  std::byte{'t'},
    };

    REQUIRE(buffer.size() == expected.size());
    CHECK(buffer == expected);
}

TEST_CASE("test binary deserialization of std::string", "[yaml][std][string][deserialize]") {
    auto input = std::vector<std::byte>{
        std::byte{0x0a}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, // string size
        std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00},
        std::byte{'h'},  std::byte{'a'},  std::byte{'l'},  std::byte{'l'}, // actual string
        std::byte{'o'},  std::byte{' '},  std::byte{'w'},  std::byte{'e'},
        std::byte{'l'},  std::byte{'t'},
    };

    auto data = fon::binary::deserialize<std::string>(input);
    auto expected = std::string{"hallo welt"};
    REQUIRE(data == expected);
}

TEST_CASE("test binary serialization of std::vector", "[yaml][std][vector][serialize]") {
    auto data = std::vector<int32_t>{10, 20, 30};
    auto buffer = fon::binary::serialize(data);

    auto expected = std::vector<std::byte>{
        std::byte{0x03}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, // vector size
        std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00},
        std::byte{0x0a}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, // array[0]
        std::byte{0x14}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, // array[1]
        std::byte{0x1e}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, // array[2]
    };

    REQUIRE(buffer.size() == expected.size());
    CHECK(buffer == expected);
}

TEST_CASE("test binary deserialization of std::vector", "[yaml][std][vector][deserialize]") {
    auto input = std::vector<std::byte>{
        std::byte{0x03}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, // vector size
        std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00},
        std::byte{0x0a}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, // array[0]
        std::byte{0x14}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, // array[1]
        std::byte{0x1e}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, // array[2]
    };
    auto data = fon::binary::deserialize<std::vector<int32_t>>(input);
    auto expected = std::vector<int32_t>{10, 20, 30};
    REQUIRE(data == expected);
}

TEST_CASE("test binary serialization of std::vector with strings", "[yaml][std][vector][string][serialize]") {
    auto data = std::vector<std::string>{"hallo", "welt", "!"};
    auto buffer = fon::binary::serialize(data);

    auto expected = std::vector<std::byte>{
        std::byte{0x03}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, // vector size
        std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00},
        std::byte{0x05}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, // string[0].size()
        std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00},
        std::byte{'h'},  std::byte{'a'},  std::byte{'l'},  std::byte{'l'},  // string[0]
        std::byte{'o'},
        std::byte{0x04}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, // string[1].size()
        std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00},
        std::byte{'w'},  std::byte{'e'},  std::byte{'l'},  std::byte{'t'},  // string[1]
        std::byte{0x01}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, // string[2].size()
        std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00},
        std::byte{'!'},                                                     // string[2]
    };

    REQUIRE(buffer.size() == expected.size());
    CHECK(buffer == expected);
}

TEST_CASE("test binary deserialization of std::vector with strings", "[yaml][std][vector][deserialize]") {
    auto input = std::vector<std::byte>{
        std::byte{0x03}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, // vector size
        std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00},
        std::byte{0x05}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, // string[0].size()
        std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00},
        std::byte{'h'},  std::byte{'a'},  std::byte{'l'},  std::byte{'l'},  // string[0]
        std::byte{'o'},
        std::byte{0x04}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, // string[1].size()
        std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00},
        std::byte{'w'},  std::byte{'e'},  std::byte{'l'},  std::byte{'t'},  // string[1]
        std::byte{0x01}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, // string[2].size()
        std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00},
        std::byte{'!'},                                                     // string[2]
    };

    auto data = fon::binary::deserialize<std::vector<std::string>>(input);
    auto expected = std::vector<std::string>{"hallo", "welt", "!"};
    REQUIRE(data == expected);
}

TEST_CASE("test binary serialization of std::array", "[yaml][std][array][serialize]") {
    auto data = std::array<int32_t, 3>{10, 20, 30};
    auto buffer = fon::binary::serialize(data);

    auto expected = std::vector<std::byte>{
        std::byte{0x03}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, // vector size
        std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00},
        std::byte{0x0a}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, // array[0]
        std::byte{0x14}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, // array[1]
        std::byte{0x1e}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, // array[2]
    };

    REQUIRE(buffer.size() == expected.size());
    CHECK(buffer == expected);
}

TEST_CASE("test binary deserialization of std::array", "[yaml][std][array][deserialize]") {
    auto input = std::vector<std::byte>{
        std::byte{0x03}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, // vector size
        std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00},
        std::byte{0x0a}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, // array[0]
        std::byte{0x14}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, // array[1]
        std::byte{0x1e}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, // array[2]
    };
    auto data = fon::binary::deserialize<std::array<int32_t, 3>>(input);
    auto expected = std::array<int32_t, 3>{10, 20, 30};
    REQUIRE(data == expected);
}

TEST_CASE("test binary serialization of std::list", "[yaml][std][list][serialize]") {
    auto data = std::list<int32_t>{10, 20, 30};
    auto buffer = fon::binary::serialize(data);

    auto expected = std::vector<std::byte>{
        std::byte{0x03}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, // vector size
        std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00},
        std::byte{0x0a}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, // list[0]
        std::byte{0x14}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, // list[1]
        std::byte{0x1e}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, // list[2]
    };

    REQUIRE(buffer.size() == expected.size());
    CHECK(buffer == expected);
}

TEST_CASE("test binary deserialization of std::list", "[yaml][std][list][deserialize]") {
    auto input = std::vector<std::byte>{
        std::byte{0x03}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, // vector size
        std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00},
        std::byte{0x0a}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, // list[0]
        std::byte{0x14}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, // list[1]
        std::byte{0x1e}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, // list[2]
    };
    auto data = fon::binary::deserialize<std::list<int32_t>>(input);
    auto expected = std::list<int32_t>{10, 20, 30};
    REQUIRE(data == expected);
}

TEST_CASE("test binary serialization of std::forward_list", "[yaml][std][forward_list][serialize]") {
    auto data = std::forward_list<int32_t>{10, 20, 30};
    auto buffer = fon::binary::serialize(data);

    auto expected = std::vector<std::byte>{
        std::byte{0x03}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, // vector size
        std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00},
        std::byte{0x0a}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, // list[0]
        std::byte{0x14}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, // list[1]
        std::byte{0x1e}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, // list[2]
    };

    REQUIRE(buffer.size() == expected.size());
    CHECK(buffer == expected);
}

TEST_CASE("test binary deserialization of std::forward_list", "[yaml][std][forward_list][deserialize]") {
    auto input = std::vector<std::byte>{
        std::byte{0x03}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, // vector size
        std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00},
        std::byte{0x0a}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, // list[0]
        std::byte{0x14}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, // list[1]
        std::byte{0x1e}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, // list[2]
    };
    auto data = fon::binary::deserialize<std::forward_list<int32_t>>(input);
    auto expected = std::forward_list<int32_t>{10, 20, 30};
    REQUIRE(data == expected);
}

TEST_CASE("test binary serialization of std::deque", "[yaml][std][deque][serialize]") {
    auto data = std::deque<int32_t>{10, 20, 30};
    auto buffer = fon::binary::serialize(data);

    auto expected = std::vector<std::byte>{
        std::byte{0x03}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, // vector size
        std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00},
        std::byte{0x0a}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, // list[0]
        std::byte{0x14}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, // list[1]
        std::byte{0x1e}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, // list[2]
    };

    REQUIRE(buffer.size() == expected.size());
    CHECK(buffer == expected);
}

TEST_CASE("test binary deserialization of std::deque", "[yaml][std][deque][deserialize]") {
    auto input = std::vector<std::byte>{
        std::byte{0x03}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, // vector size
        std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00},
        std::byte{0x0a}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, // list[0]
        std::byte{0x14}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, // list[1]
        std::byte{0x1e}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, // list[2]
    };
    auto data = fon::binary::deserialize<std::deque<int32_t>>(input);
    auto expected = std::deque<int32_t>{10, 20, 30};
    REQUIRE(data == expected);
}

TEST_CASE("test binary serialization of std::set", "[yaml][std][set][serialize]") {
    auto data = std::set<int32_t>{10, 20, 30};
    auto buffer = fon::binary::serialize(data);

    auto expected = std::vector<std::byte>{
        std::byte{0x03}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, // vector size
        std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00},
        std::byte{0x0a}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, // list[0]
        std::byte{0x14}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, // list[1]
        std::byte{0x1e}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, // list[2]
    };

    REQUIRE(buffer.size() == expected.size());
    CHECK(buffer == expected);
}

TEST_CASE("test binary deserialization of std::set", "[yaml][std][set][deserialize]") {
    auto input = std::vector<std::byte>{
        std::byte{0x03}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, // vector size
        std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00},
        std::byte{0x0a}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, // list[0]
        std::byte{0x14}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, // list[1]
        std::byte{0x1e}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, // list[2]
    };
    auto data = fon::binary::deserialize<std::set<int32_t>>(input);
    auto expected = std::set<int32_t>{10, 20, 30};
    REQUIRE(data == expected);
}

TEST_CASE("test binary serialization of std::unordered_set", "[yaml][std][unordered_set][serialize]") {
    auto data = std::unordered_set<int32_t>{10, 20, 30};
    auto buffer = fon::binary::serialize(data);

    REQUIRE(buffer.size() == 20);
    CHECK(buffer[0] == std::byte{0x03});
    for (auto i : {1, 2, 3, 4, 5, 6, 7, 9, 10, 11, 13, 14, 15, 17, 18, 19}) {
        CHECK(buffer[i] == std::byte{0});
    }
    CHECK((std::set{buffer[8], buffer[12], buffer[16]}) == (std::set{std::byte{10}, std::byte{20}, std::byte{30}}));
}

TEST_CASE("test binary deserialization of std::unordered_set", "[yaml][std][unordered_set][deserialize]") {
    auto input = std::vector<std::byte>{
        std::byte{0x03}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, // vector size
        std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00},
        std::byte{0x0a}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, // list[0]
        std::byte{0x14}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, // list[1]
        std::byte{0x1e}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, // list[2]
    };
    auto data = fon::binary::deserialize<std::unordered_set<int32_t>>(input);
    auto expected = std::unordered_set<int32_t>{10, 20, 30};
    REQUIRE(data == expected);
}

TEST_CASE("test binary serialization of std::map", "[yaml][std][map][serialize]") {
    auto data = std::map<std::string, int32_t>{{"k1", 10}, {"k2", 20}, {"k3", 30}};
    auto buffer = fon::binary::serialize(data);

    auto expected = std::vector<std::byte>{
        std::byte{0x03}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, // map size
        std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00},
        std::byte{0x02}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, // map[0].key.size()
        std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00},
        std::byte{'k'},  std::byte{'1'},                                    // map[0].key
        std::byte{0x0a}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, // map[0].value
        std::byte{0x02}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, // map[1].key.size()
        std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00},
        std::byte{'k'},  std::byte{'2'},                                    // map[1].key
        std::byte{0x14}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, // map[1].value
        std::byte{0x02}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, // map[2].key.size()
        std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00},
        std::byte{'k'},  std::byte{'3'},                                    // map[2].key
        std::byte{0x1e}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, // map[2].value
    };
    REQUIRE(buffer.size() == expected.size());
    CHECK(buffer == expected);
}
TEST_CASE("test binary deserialization of std::map", "[yaml][std][map][deserialize]") {
    auto input = std::vector<std::byte>{
        std::byte{0x03}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, // map size
        std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00},
        std::byte{0x02}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, // map[0].key.size()
        std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00},
        std::byte{'k'},  std::byte{'1'},                                    // map[0].key
        std::byte{0x0a}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, // map[0].value
        std::byte{0x02}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, // map[1].key.size()
        std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00},
        std::byte{'k'},  std::byte{'2'},                                    // map[1].key
        std::byte{0x14}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, // map[1].value
        std::byte{0x02}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, // map[2].key.size()
        std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00},
        std::byte{'k'},  std::byte{'3'},                                    // map[2].key
        std::byte{0x1e}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, // map[2].value
    };
    auto data = fon::binary::deserialize<std::map<std::string, int32_t>>(input);
    REQUIRE(data == (std::map<std::string, int32_t>{{"k1", 10}, {"k2", 20}, {"k3", 30}}));
}

TEST_CASE("test binary serialization of std::unordered_map", "[yaml][std][unordered_map][serialize]") {
    auto data = std::unordered_map<std::string, int32_t>{{"k1", 10}, {"k2", 20}, {"k3", 30}};
    auto buffer = fon::binary::serialize(data);

    auto expectedHead = std::vector<std::byte>{
        std::byte{0x03}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, // map size
        std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00},
    };

    auto expectedEntryK1 = std::vector<std::byte>{
        std::byte{0x02}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, // map[0].key.size()
        std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00},
        std::byte{'k'},  std::byte{'1'},                                    // map[0].key
        std::byte{0x0a}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, // map[0].value
    };

    auto expectedEntryK2 = std::vector<std::byte>{
        std::byte{0x02}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, // map[1].key.size()
        std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00},
        std::byte{'k'},  std::byte{'2'},                                    // map[1].key
        std::byte{0x14}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, // map[1].value
    };

    auto expectedEntryK3 = std::vector<std::byte>{
        std::byte{0x02}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, // map[2].key.size()
        std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00},
        std::byte{'k'},  std::byte{'3'},                                    // map[2].key
        std::byte{0x1e}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, // map[2].value
    };

    REQUIRE(buffer.size() == expectedHead.size() + expectedEntryK1.size()
                           + expectedEntryK2.size() + expectedEntryK3.size());
    auto cut = [&](size_t idx, size_t len) {
        return std::vector<std::byte>{
            begin(buffer) + idx,
            begin(buffer) + idx + len
        };
    };

    CHECK(cut(0, 8) == expectedHead);
    CHECK((std::set{cut(8, 14), cut(22, 14), cut(36, 14)})
          == (std::set{expectedEntryK1, expectedEntryK2, expectedEntryK3}));
}

TEST_CASE("test binary deserialization of std::unordered_map", "[yaml][std][unordered_map][deserialize]") {
    auto input = std::vector<std::byte>{
        std::byte{0x03}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, // map size
        std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00},
        std::byte{0x02}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, // map[0].key.size()
        std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00},
        std::byte{'k'},  std::byte{'1'},                                    // map[0].key
        std::byte{0x0a}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, // map[0].value
        std::byte{0x02}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, // map[1].key.size()
        std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00},
        std::byte{'k'},  std::byte{'2'},                                    // map[1].key
        std::byte{0x14}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, // map[1].value
        std::byte{0x02}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, // map[2].key.size()
        std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00},
        std::byte{'k'},  std::byte{'3'},                                    // map[2].key
        std::byte{0x1e}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, // map[2].value
    };

    auto data = fon::binary::deserialize<std::unordered_map<std::string, int32_t>>(input);
    REQUIRE(data == (std::unordered_map<std::string, int32_t>{{"k1", 10}, {"k2", 20}, {"k3", 30}}));
}

TEST_CASE("test binary serialization of std::pair", "[yaml][std][pair][serialize]") {
    auto data = std::pair<std::string, int32_t>{"hallo welt", 42};
    auto buffer = fon::binary::serialize(data);

    auto expected = std::vector<std::byte>{
        std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, // map[0].key
        std::byte{0x0a}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, // map[0].value.size()
        std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00},
        std::byte{'h'},  std::byte{'a'},  std::byte{'l'},  std::byte{'l'},  // map[0].value
        std::byte{'o'},  std::byte{' '},  std::byte{'w'},  std::byte{'e'},
        std::byte{'l'},  std::byte{'t'},
        std::byte{0x01}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, // map[1].key
        std::byte{0x2a}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, // map[1].value
    };
    REQUIRE(buffer.size() == expected.size());
    CHECK(buffer == expected);
}

TEST_CASE("test binary deserialization of std::pair", "[yaml][std][pair][deserialize]") {
    auto input = std::vector<std::byte>{
        std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, // map[0].key
        std::byte{0x0a}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, // map[0].value.size()
        std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00},
        std::byte{'h'},  std::byte{'a'},  std::byte{'l'},  std::byte{'l'},  // map[0].value
        std::byte{'o'},  std::byte{' '},  std::byte{'w'},  std::byte{'e'},
        std::byte{'l'},  std::byte{'t'},
        std::byte{0x01}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, // map[1].key
        std::byte{0x2a}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, // map[1].value
    };

    auto data = fon::binary::deserialize<std::pair<std::string, int32_t>>(input);
    REQUIRE(data.first == "hallo welt");
    REQUIRE(data.second == 42);
}

TEST_CASE("test binary serialization of std::tuple<>", "[yaml][std][tuple][serialize]") {
    auto data = std::tuple<>{};
    auto buffer = fon::binary::serialize(data);

    auto expected = std::vector<std::byte>{};
    REQUIRE(expected == buffer);
}

TEST_CASE("test binary deserialization of std::tuple<>", "[yaml][std][tuple][deserialize]") {
    auto input = std::vector<std::byte>{};
    auto data = fon::binary::deserialize<std::tuple<>>(input);

    REQUIRE(data == std::tuple<>{});
}

TEST_CASE("test binary serialization of std::tuple<X>", "[yaml][std][tuple][serialize]") {
    auto data = std::tuple<std::string> {"hallo welt"};
    auto buffer = fon::binary::serialize(data);

    auto expected = std::vector<std::byte>{
        std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, // tuple[0].key
        std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00},
        std::byte{0x0a}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, // tuple[0].value.size()
        std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00},
        std::byte{'h'},  std::byte{'a'},  std::byte{'l'},  std::byte{'l'},  // tuple[0].value
        std::byte{'o'},  std::byte{' '},  std::byte{'w'},  std::byte{'e'},
        std::byte{'l'},  std::byte{'t'},
    };

    REQUIRE(buffer == expected);
}

TEST_CASE("test binary deserialization of std::tuple<X>", "[yaml][std][tuple][deserialize]") {
    auto input = std::vector<std::byte>{
        std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, // tuple[0].key
        std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00},
        std::byte{0x0a}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, // tuple[0].value.size()
        std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00},
        std::byte{'h'},  std::byte{'a'},  std::byte{'l'},  std::byte{'l'},  // tuple[0].value
        std::byte{'o'},  std::byte{' '},  std::byte{'w'},  std::byte{'e'},
        std::byte{'l'},  std::byte{'t'},
    };

    auto data = fon::binary::deserialize<std::tuple<std::string>>(input);
    REQUIRE(std::get<0>(data) == "hallo welt");
}

TEST_CASE("test binary serialization of std::tuple<X, Y>", "[yaml][std][tuple][serialize]") {
    auto data = std::tuple<std::string, int32_t>{"hallo welt", 42};
    auto buffer = fon::binary::serialize(data);

    auto expected = std::vector<std::byte>{
        std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, // tuple[0].key
        std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00},
        std::byte{0x0a}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, // tuple[0].value.size()
        std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00},
        std::byte{'h'},  std::byte{'a'},  std::byte{'l'},  std::byte{'l'},  // tuple[0].value
        std::byte{'o'},  std::byte{' '},  std::byte{'w'},  std::byte{'e'},
        std::byte{'l'},  std::byte{'t'},
        std::byte{0x01}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, // tuple[1].key
        std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00},
        std::byte{0x2a}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, // tuple[1].value
    };

    REQUIRE(buffer == expected);
}

TEST_CASE("test binary deserialization of std::tuple<X, Y>", "[yaml][std][tuple][deserialize]") {
   auto input = std::vector<std::byte>{
        std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, // tuple[0].key
        std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00},
        std::byte{0x0a}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, // tuple[0].value.size()
        std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00},
        std::byte{'h'},  std::byte{'a'},  std::byte{'l'},  std::byte{'l'},  // tuple[0].value
        std::byte{'o'},  std::byte{' '},  std::byte{'w'},  std::byte{'e'},
        std::byte{'l'},  std::byte{'t'},
        std::byte{0x01}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, // tuple[1].key
        std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00},
        std::byte{0x2a}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, // tuple[1].value
    };

    auto data = fon::binary::deserialize<std::tuple<std::string, int32_t>>(input);
    REQUIRE(std::get<0>(data) == "hallo welt");
    REQUIRE(std::get<1>(data) == 42);
}

TEST_CASE("test binary serialization of std::optional", "[yaml][std][optional][serialize]") {
    auto data = std::optional<std::string>{"hallo welt"};
    auto buffer = fon::binary::serialize(data);

    auto expected = std::vector<std::byte>{
        std::byte{0x01}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, // list.size()
        std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00},
        std::byte{0x0a}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, // list[0].size()
        std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00},
        std::byte{'h'},  std::byte{'a'},  std::byte{'l'},  std::byte{'l'},  // list[0]
        std::byte{'o'},  std::byte{' '},  std::byte{'w'},  std::byte{'e'},
        std::byte{'l'},  std::byte{'t'},
    };

    REQUIRE(buffer == expected);
}

TEST_CASE("test binary deserialization of std::optional", "[yaml][std][optional][deserialize]") {
    auto input = std::vector<std::byte>{
        std::byte{0x01}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, // list.size()
        std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00},
        std::byte{0x0a}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, // list[0].size()
        std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00},
        std::byte{'h'},  std::byte{'a'},  std::byte{'l'},  std::byte{'l'},  // list[0]
        std::byte{'o'},  std::byte{' '},  std::byte{'w'},  std::byte{'e'},
        std::byte{'l'},  std::byte{'t'},
    };

    auto data = fon::binary::deserialize<std::optional<std::string>>(input);
    REQUIRE(data.has_value());
    auto expected = std::string{"hallo welt"};
    CHECK(data.value() == expected);
}

TEST_CASE("test binary serialization of empty std::optional", "[yaml][std][optional][serialize]") {
    auto data = std::optional<std::string>{};
    auto buffer = fon::binary::serialize(data);

    auto expected = std::vector<std::byte>{
        std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, // list.size()
        std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00},
    };

    REQUIRE(buffer == expected);
}
TEST_CASE("test binary deserialization of empty std::optional", "[yaml][std][optional][deserialize]") {
    auto input = std::vector<std::byte>{
        std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, // list.size()
        std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00},
    };

    auto data = fon::binary::deserialize<std::optional<std::string>>(input);
    REQUIRE(not data.has_value());
}

TEST_CASE("test binary serialization of std::variant (index 0)", "[yaml][std][variant][serialize]") {
    auto data = std::variant<std::string, int32_t, bool>{std::string{"hallo welt"}};
    auto buffer = fon::binary::serialize(data);

    auto expected = std::vector<std::byte>{
        std::byte{0x00},                                                    // map[0].key
        std::byte{0x00},                                                    // map[1].value
        std::byte{0x01},                                                    // map[1].key
        std::byte{0x0a}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, // map[1].value.size()
        std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00},
        std::byte{'h'},  std::byte{'a'},  std::byte{'l'},  std::byte{'l'},  // map[1].value
        std::byte{'o'},  std::byte{' '},  std::byte{'w'},  std::byte{'e'},
        std::byte{'l'},  std::byte{'t'},
    };
    REQUIRE(buffer.size() == expected.size());
    CHECK(buffer == expected);
}

TEST_CASE("test binary deserialization of std::variant (index 0)", "[yaml][std][variant][deserialize]") {
    auto input = std::vector<std::byte>{
        std::byte{0x00},                                                    // map[0].key
        std::byte{0x00},                                                    // map[1].value
        std::byte{0x01},                                                    // map[1].key
        std::byte{0x0a}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, // map[1].value.size()
        std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00},
        std::byte{'h'},  std::byte{'a'},  std::byte{'l'},  std::byte{'l'},  // map[1].value
        std::byte{'o'},  std::byte{' '},  std::byte{'w'},  std::byte{'e'},
        std::byte{'l'},  std::byte{'t'},
    };
    auto data = fon::binary::deserialize<std::variant<std::string, int32_t, bool>>(input);

    REQUIRE(data.index() == 0);
    REQUIRE(std::get<0>(data) == "hallo welt");
}

TEST_CASE("test binary serialization of std::variant (index 1)", "[yaml][std][variant][serialize]") {
    auto data = std::variant<std::string, int32_t, bool>{int32_t{42}};
    auto buffer = fon::binary::serialize(data);

    auto expected = std::vector<std::byte>{
        std::byte{0x00},                                                    // map[0].key
        std::byte{0x01},                                                    // map[1].value
        std::byte{0x01},                                                    // map[1].key
        std::byte{0x2a}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, // map[1].value
    };
    REQUIRE(buffer.size() == expected.size());
    CHECK(buffer == expected);
}

TEST_CASE("test binary deserialization of std::variant (index 1)", "[yaml][std][variant][deserialize]") {
    auto input = std::vector<std::byte>{
        std::byte{0x00},                                                    // map[0].key
        std::byte{0x01},                                                    // map[1].value
        std::byte{0x01},                                                    // map[1].key
        std::byte{0x2a}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, // map[1].value
    };

    auto data = fon::binary::deserialize<std::variant<std::string, int32_t, bool>>(input);
    REQUIRE(data.index() == 1);
    REQUIRE(std::get<1>(data) == 42);
}

TEST_CASE("test binary serialization of std::variant (index 2)", "[yaml][std][variant][serialize]") {
    auto data = std::variant<std::string, int32_t, bool>{true};
    auto buffer = fon::binary::serialize(data);

    auto expected = std::vector<std::byte>{
        std::byte{0x00},                                                    // map[0].key
        std::byte{0x02},                                                    // map[1].value
        std::byte{0x1},                                                     // map[1].key
        std::byte{0x01},                                                    // map[1].value
    };
    REQUIRE(buffer.size() == expected.size());
    CHECK(buffer == expected);
}

TEST_CASE("test binary deserialization of std::variant (index 2)", "[yaml][std][variant][deserialize]") {
    auto input = std::vector<std::byte>{
        std::byte{0x00},                                                    // map[0].key
        std::byte{0x02},                                                    // map[1].value
        std::byte{0x01},                                                    // map[1].key
        std::byte{0x01},                                                    // map[1].value
    };

    auto data = fon::binary::deserialize<std::variant<std::string, int32_t, bool>>(input);
    REQUIRE(data.index() == 2);
    REQUIRE(std::get<2>(data) == true);
}

TEST_CASE("test binary serialization of std::filesystem::path", "[yaml][std][filesystem][path][serialize]") {
    auto data = std::filesystem::path{"./myfile.txt"};
    auto buffer = fon::binary::serialize(data);

    auto expected = std::vector<std::byte>{
        std::byte{0x0c}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, // string size
        std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00},
        std::byte{'.'},  std::byte{'/'},  std::byte{'m'},  std::byte{'y'},  // actual string
        std::byte{'f'},  std::byte{'i'},  std::byte{'l'},  std::byte{'e'},
        std::byte{'.'},  std::byte{'t'},  std::byte{'x'},  std::byte{'t'},
    };

    REQUIRE(buffer.size() == expected.size());
    CHECK(buffer == expected);
}

TEST_CASE("test binary deserialization of std::filesystem::path", "[yaml][std][filesystem][path][deserialize]") {
    auto input = std::vector<std::byte>{
        std::byte{0x0b}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, // string size
        std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00},
        std::byte{'.'},  std::byte{'/'},  std::byte{'s'},  std::byte{'o'},  // actual string
        std::byte{'m'},  std::byte{'e'},  std::byte{'_'},  std::byte{'f'},
        std::byte{'i'},  std::byte{'l'},  std::byte{'e'},
    };

    auto data = fon::binary::deserialize<std::filesystem::path>(input);
    auto expected = std::filesystem::path{"./some_file"};
    REQUIRE(data == expected);
}

TEST_CASE("test binary serialization of std::set<std::filesystem::path>", "[yaml][std][filesystem][set][path][serialize]") {
    auto data = std::set<std::filesystem::path>{{"./myfile.txt"}};

    auto buffer = fon::binary::serialize(data);

    auto expected = std::vector<std::byte>{
        std::byte{0x01}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, // list.size()
        std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00},
        std::byte{0x0c}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, // list[0].size()
        std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00},
        std::byte{'.'},  std::byte{'/'},  std::byte{'m'},  std::byte{'y'},  // list[0]
        std::byte{'f'},  std::byte{'i'},  std::byte{'l'},  std::byte{'e'},
        std::byte{'.'},  std::byte{'t'},  std::byte{'x'},  std::byte{'t'},
    };

    REQUIRE(buffer.size() == expected.size());
    CHECK(buffer == expected);
}

TEST_CASE("test binary deserialization of std::set<std::filesystem::path>", "[yaml][std][filesystem][set][path][deserialize]") {
    auto input = std::vector<std::byte>{
        std::byte{0x01}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, // list.size()
        std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00},
        std::byte{0x0c}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, // list[0].size()
        std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00},
        std::byte{'.'},  std::byte{'/'},  std::byte{'m'},  std::byte{'y'},  // list[0]
        std::byte{'f'},  std::byte{'i'},  std::byte{'l'},  std::byte{'e'},
        std::byte{'.'},  std::byte{'t'},  std::byte{'x'},  std::byte{'t'},
    };

    auto data = fon::binary::deserialize<std::set<std::filesystem::path>>(input);

    auto expected = std::set<std::filesystem::path>{{"./myfile.txt"}};
    REQUIRE(data == expected);
}

TEST_CASE("test binary serialization of std::chrono::time_point<ms>", "[yaml][std][chrono][time_point][serialize]") {
    auto data = std::chrono::time_point<std::chrono::milliseconds>(std::chrono::milliseconds{42});
    auto buffer = fon::binary::serialize(data);

    auto expected = std::vector<std::byte>{
        std::byte{0x2a}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00},
        std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00},
    };

    REQUIRE(buffer.size() == expected.size());
    CHECK(buffer == expected);
}

TEST_CASE("test binary deserialization of std::chrono::time_point<ms>", "[yaml][std][chrono][time_point][deserialize]") {
    auto input = std::vector<std::byte>{
        std::byte{0x2a}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00},
        std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00},
    };
    auto data = fon::binary::deserialize<std::chrono::time_point<std::chrono::milliseconds>>(input);

    auto expected = std::chrono::time_point<std::chrono::milliseconds>(std::chrono::milliseconds{42});

    REQUIRE(data == expected);
}

TEST_CASE("test binary serialization of std::chrono::time_point<ns>", "[yaml][std][chrono][time_point][serialize]") {
    auto data = std::chrono::time_point<std::chrono::nanoseconds>(std::chrono::nanoseconds{42});
    auto buffer = fon::binary::serialize(data);
    auto expected = std::vector<std::byte>{
        std::byte{0x2a}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00},
        std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00},
    };

    REQUIRE(buffer.size() == expected.size());
    CHECK(buffer == expected);
}

TEST_CASE("test binary deserialization of std::chrono::time_point<ns>", "[yaml][std][chrono][time_point][deserialize]") {
    auto input = std::vector<std::byte>{
        std::byte{0x2a}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00},
        std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00},
    };
    auto data = fon::binary::deserialize<std::chrono::time_point<std::chrono::nanoseconds>>(input);
    auto expected = std::chrono::time_point<std::chrono::nanoseconds>(std::chrono::nanoseconds{42});

    REQUIRE(data == expected);
}

TEST_CASE("test binary serialization of std::filesystem::file_time_type", "[yaml][std][chrono][time_point][serialize]") {
    auto data = std::filesystem::file_time_type(std::chrono::nanoseconds{42});
    auto buffer = fon::binary::serialize(data);
    auto expected = std::vector<std::byte>{
        std::byte{0x2a}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00},
        std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00},
    };

    REQUIRE(buffer.size() == expected.size());
    CHECK(buffer == expected);
}

TEST_CASE("test binary deserialization of std::filesystem::file_time_type", "[yaml][std][chrono][time_point][deserialize]") {
    auto input = std::vector<std::byte>{
        std::byte{0x2a}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00},
        std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00},
    };
    auto data = fon::binary::deserialize<std::filesystem::file_time_type>(input);
    auto expected = std::filesystem::file_time_type(std::chrono::nanoseconds{42});

    REQUIRE(data == expected);
}

TEST_CASE("test binary serialization of std::chrono::duration", "[yaml][std][chrono][duration][serialize]") {
    using namespace std::chrono_literals;
    auto data = 42ms - 20ms;
    auto buffer = fon::binary::serialize(data);
    auto expected = std::vector<std::byte>{
        std::byte{0x16}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00},
        std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00},
    };

    REQUIRE(buffer.size() == expected.size());
    CHECK(buffer == expected);
}

TEST_CASE("test binary deserialization of std::chrono::duration", "[yaml][std][chrono][duration][deserialize]") {
    using namespace std::chrono_literals;

    auto input = std::vector<std::byte>{
        std::byte{0x16}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00},
        std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00},
    };

    using duration = decltype(42ms - 20ms);
    auto data = fon::binary::deserialize<duration>(input);
    auto expected = 42ms - 20ms;
    REQUIRE(data == expected);
}

TEST_CASE("test binary deserialization of std::variant with invalid index", "[binary][std][variant][deserialize]") {
    auto input = std::vector<std::byte>{
        std::byte{0x00},                                                    // map[0].key
        std::byte{0x03},                                                    // map[0].value (invalid index)
        std::byte{0x01},                                                    // map[1].key
        std::byte{0x01},                                                    // map[1].value
    };
    CHECK_THROWS_AS((fon::binary::deserialize<std::variant<std::string, int32_t, bool>>(input)), std::runtime_error);
}

TEST_CASE("test binary deserialization of std::array with wrong length", "[binary][std][array][deserialize]") {
    auto longer  = fon::binary::serialize(std::vector<int32_t>{1, 2, 3, 4});
    auto shorter = fon::binary::serialize(std::vector<int32_t>{1, 2});
    CHECK_THROWS_AS((fon::binary::deserialize<std::array<int32_t, 3>>(longer)), std::runtime_error);
    CHECK_THROWS_AS((fon::binary::deserialize<std::array<int32_t, 3>>(shorter)), std::runtime_error);
}

TEST_CASE("test binary roundtrip of std::vector<bool>", "[binary][std][vector][bool][serialize][deserialize]") {
    auto data = std::vector<bool>{true, false, false, true, true};
    auto res = fon::binary::deserialize<std::vector<bool>>(fon::binary::serialize(data));
    CHECK(res == data);

    auto empty = std::vector<bool>{};
    CHECK(fon::binary::deserialize<std::vector<bool>>(fon::binary::serialize(empty)).empty());
}

TEST_CASE("test binary roundtrip of containers with move-only elements", "[binary][std][unique_ptr][serialize][deserialize]") {
    using UPtr = std::unique_ptr<int32_t>;
    auto values = [](auto const& c) {
        auto res = std::vector<int32_t>{};
        for (auto const& e : c) {
            res.push_back(e ? *e : -1);
        }
        return res;
    };

    auto vec = std::vector<UPtr>{};
    vec.emplace_back(std::make_unique<int32_t>(1));
    vec.emplace_back(nullptr);
    vec.emplace_back(std::make_unique<int32_t>(3));
    CHECK(values(fon::binary::deserialize<std::vector<UPtr>>(fon::binary::serialize(vec))) == std::vector<int32_t>{1, -1, 3});

    auto deq = std::deque<UPtr>{};
    deq.emplace_back(std::make_unique<int32_t>(4));
    CHECK(values(fon::binary::deserialize<std::deque<UPtr>>(fon::binary::serialize(deq))) == std::vector<int32_t>{4});

    auto lst = std::list<UPtr>{};
    lst.emplace_back(std::make_unique<int32_t>(5));
    CHECK(values(fon::binary::deserialize<std::list<UPtr>>(fon::binary::serialize(lst))) == std::vector<int32_t>{5});

    auto map = std::map<int32_t, UPtr>{};
    map.emplace(7, std::make_unique<int32_t>(8));
    auto map2 = fon::binary::deserialize<std::map<int32_t, UPtr>>(fon::binary::serialize(map));
    REQUIRE(map2.size() == 1);
    REQUIRE(map2.at(7));
    CHECK(*map2.at(7) == 8);

    auto var = std::variant<int32_t, UPtr>{std::make_unique<int32_t>(9)};
    auto var2 = fon::binary::deserialize<std::variant<int32_t, UPtr>>(fon::binary::serialize(var));
    REQUIRE(var2.index() == 1);
    REQUIRE(std::get<1>(var2));
    CHECK(*std::get<1>(var2) == 9);

    auto set = std::set<UPtr>{};
    set.emplace(std::make_unique<int32_t>(10));
    auto set2 = fon::binary::deserialize<std::set<UPtr>>(fon::binary::serialize(set));
    CHECK(values(set2) == std::vector<int32_t>{10});
}

namespace {
struct MapCtorOnlybinary {
    int32_t x;
    explicit MapCtorOnlybinary(fon::ctor) : x{-1} {}

    static void reflect(auto& visitor, auto& self) {
        visitor["x"] % self.x;
    }
};
}

TEST_CASE("test binary roundtrip of std::map with ctor-only values", "[binary][std][map][serialize][deserialize]") {
    auto data = std::map<int32_t, MapCtorOnlybinary>{};
    data.emplace(1, MapCtorOnlybinary{fon::ctor{}}).first->second.x = 10;
    auto res = fon::binary::deserialize<std::map<int32_t, MapCtorOnlybinary>>(fon::binary::serialize(data));
    REQUIRE(res.size() == 1);
    CHECK(res.at(1).x == 10);

    auto udata = std::unordered_map<int32_t, MapCtorOnlybinary>{};
    udata.emplace(2, MapCtorOnlybinary{fon::ctor{}}).first->second.x = 20;
    auto ures = fon::binary::deserialize<std::unordered_map<int32_t, MapCtorOnlybinary>>(fon::binary::serialize(udata));
    REQUIRE(ures.size() == 1);
    CHECK(ures.at(2).x == 20);
}

TEST_CASE("test binary deserialization of std::map with duplicate keys", "[binary][std][map][deserialize]") {
    auto input = fon::binary::serialize(std::map<int32_t, int32_t>{{1, 10}, {2, 20}});
    REQUIRE(input.size() == sizeof(uint64_t) + 4 * sizeof(int32_t));
    input[sizeof(uint64_t) + 2 * sizeof(int32_t)] = std::byte{0x01}; // second key 2 -> 1
    CHECK_THROWS_AS((fon::binary::deserialize<std::map<int32_t, int32_t>>(input)), std::runtime_error);
    CHECK_THROWS_AS((fon::binary::deserialize<std::unordered_map<int32_t, int32_t>>(input)), std::runtime_error);
}

TEST_CASE("test binary roundtrip of non-ascii std::filesystem::path", "[binary][std][filesystem][path][serialize][deserialize]") {
    auto data = std::filesystem::path{u8"dir/über/日本.txt"};
    auto res = fon::binary::deserialize<std::filesystem::path>(fon::binary::serialize(data));
    CHECK(res == data);
    CHECK(res.u8string() == u8"dir/über/日本.txt");
}

TEST_CASE("test binary deserialization of corrupted lengths", "[binary][corrupted][deserialize]") {
    // sizes are stored as 64bit little-endian integers
    auto withSize = [](uint64_t size, std::vector<std::byte> tail = {}) {
        auto buffer = std::vector<std::byte>(sizeof(size));
        for (size_t i{0}; i < sizeof(size); ++i) {
            buffer[i] = static_cast<std::byte>(size >> (8 * i));
        }
        buffer.insert(buffer.end(), tail.begin(), tail.end());
        return buffer;
    };
    auto const huge = std::numeric_limits<uint64_t>::max() - 3; // index + len wraps around
    auto const tail = std::vector<std::byte>(16, std::byte{0x01});

    for (auto size : {huge, uint64_t{1} << 40, uint64_t{17}}) {
        INFO("size: " << size);
        auto input = withSize(size, tail);
        CHECK_THROWS_AS(fon::binary::deserialize<std::string>(input), std::runtime_error);
        CHECK_THROWS_AS(fon::binary::deserialize<std::vector<int32_t>>(input), std::runtime_error);
        CHECK_THROWS_AS(fon::binary::deserialize<std::vector<std::string>>(input), std::runtime_error);
        CHECK_THROWS_AS((fon::binary::deserialize<std::map<int32_t, int32_t>>(input)), std::runtime_error);
    }
    CHECK_THROWS_AS(fon::binary::deserialize<std::string>(std::vector<std::byte>(3)), std::runtime_error);
}

namespace {
struct NullPtrFmt {
    int32_t* ptr{};
    static void reflect(auto& visitor, auto& self) {
        visitor["ptr"] % self.ptr;
    }
};
}

TEST_CASE("test binary format is fixed little-endian with 64bit sizes", "[binary][std][tuple][serialize][deserialize]") {
    auto data = std::tuple<uint16_t, std::string>{0x0102, "a"};
    auto buffer = fon::binary::serialize(data);
    auto expected = std::vector<std::byte>{
        std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, // key 0 (64bit)
        std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00},
        std::byte{0x02}, std::byte{0x01},                                   // 0x0102 (little-endian)
        std::byte{0x01}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, // key 1 (64bit)
        std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00},
        std::byte{0x01}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, // string size (64bit)
        std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00},
        std::byte{'a'},
    };
    CHECK(buffer == expected);
    CHECK(fon::binary::deserialize<std::tuple<uint16_t, std::string>>(expected) == data);

    // nullptr is stored as 64bit size with all bits set
    auto nullBuffer = fon::binary::serialize(NullPtrFmt{});
    auto keyLen = sizeof(uint64_t) + 3; // key "ptr"
    CHECK(std::all_of(nullBuffer.begin() + keyLen, nullBuffer.begin() + keyLen + 8, [](std::byte b) { return b == std::byte{0xff}; }));
}

namespace {
struct EmptyElement {
    auto operator<=>(EmptyElement const&) const = default;
};
}

TEST_CASE("test binary roundtrip of containers with zero-size elements", "[binary][std][vector][map][serialize][deserialize]") {
    auto vec = std::vector<EmptyElement>(5);
    CHECK(fon::binary::serialize(vec).size() == sizeof(uint64_t)); // only the size is stored
    CHECK(fon::binary::deserialize<decltype(vec)>(fon::binary::serialize(vec)).size() == 5);

    auto tuples = std::vector<std::tuple<>>(3);
    CHECK(fon::binary::deserialize<decltype(tuples)>(fon::binary::serialize(tuples)).size() == 3);

    auto map = std::map<EmptyElement, EmptyElement>{{EmptyElement{}, EmptyElement{}}};
    CHECK(fon::binary::deserialize<decltype(map)>(fon::binary::serialize(map)).size() == 1);

    auto ptr = std::make_unique<EmptyElement>();
    CHECK(fon::binary::deserialize<decltype(ptr)>(fon::binary::serialize(ptr)) != nullptr);

    auto opt = std::optional<EmptyElement>{EmptyElement{}};
    CHECK(fon::binary::deserialize<decltype(opt)>(fon::binary::serialize(opt)).has_value());

    // elements that need bytes are still checked against the buffer size
    auto ints = fon::binary::serialize(std::vector<int32_t>{1, 2});
    ints[0] = std::byte{0xff}; // claims 255 elements
    CHECK_THROWS_AS(fon::binary::deserialize<std::vector<int32_t>>(ints), std::runtime_error);
}

TEST_CASE("test binary deserialization of std::optional and std::unique_ptr with several elements throws", "[binary][std][optional][unique_ptr][corrupted][deserialize]") {
    auto input = fon::binary::serialize(std::vector<int32_t>{1, 2});
    CHECK_THROWS_WITH(fon::binary::deserialize<std::optional<int32_t>>(input), Catch::Matchers::ContainsSubstring("expects 0 or 1 elements"));
    CHECK_THROWS_WITH(fon::binary::deserialize<std::unique_ptr<int32_t>>(input), Catch::Matchers::ContainsSubstring("expects 0 or 1 elements"));
}

TEST_CASE("test binary deserialization of sets with duplicate elements throws", "[binary][std][set][unordered_set][deserialize]") {
    auto input = fon::binary::serialize(std::vector<int32_t>{1, 2, 1});
    CHECK_THROWS_WITH(fon::binary::deserialize<std::set<int32_t>>(input), Catch::Matchers::ContainsSubstring("duplicate element in set"));
    CHECK_THROWS_WITH(fon::binary::deserialize<std::unordered_set<int32_t>>(input), Catch::Matchers::ContainsSubstring("duplicate element in set"));
    CHECK(fon::binary::deserialize<std::set<int32_t>>(fon::binary::serialize(std::vector<int32_t>{2, 1})) == std::set<int32_t>{1, 2});
}

namespace {
// a clock with the resolution of libc++'s std::chrono::system_clock
struct MicrosecondClock {
    using duration   = std::chrono::microseconds;
    using rep        = duration::rep;
    using period     = duration::period;
    using time_point = std::chrono::time_point<MicrosecondClock>;
    static auto now() -> time_point { return {}; }
};
}

TEST_CASE("test binary roundtrip of clock time points in nanoseconds", "[binary][std][chrono][time_point][serialize][deserialize]") {
    // time points in their clock's own (platform dependent) unit are stored as nanoseconds
    auto data = MicrosecondClock::time_point{std::chrono::microseconds{-1'500'003}};
    CHECK(fon::binary::serialize(data) == fon::binary::serialize(int64_t{-1'500'003'000}));
    CHECK(fon::binary::deserialize<MicrosecondClock::time_point>(fon::binary::serialize(data)) == data);

    // finer values from other platforms are rounded down
    CHECK(fon::binary::deserialize<MicrosecondClock::time_point>(fon::binary::serialize(int64_t{1'999}))
          == MicrosecondClock::time_point{std::chrono::microseconds{1}});

    // nanoseconds reach about 292 years around the epoch
    auto far = MicrosecondClock::time_point{std::chrono::hours{24 * 365 * 300}};
    CHECK_THROWS_AS(fon::binary::serialize(far), std::runtime_error);

    // explicit units are kept, e.g. seconds
    auto secs = std::chrono::sys_seconds{std::chrono::seconds{7}};
    CHECK(fon::binary::serialize(secs) == fon::binary::serialize(secs.time_since_epoch().count()));

    auto now = std::chrono::system_clock::now();
    CHECK(fon::binary::deserialize<std::chrono::system_clock::time_point>(fon::binary::serialize(now)) == now);
}

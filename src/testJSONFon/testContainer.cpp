// SPDX-FileCopyrightText: 2024 Simon Gene Gottlieb
// SPDX-License-Identifier: CC0-1.0
#include <catch2/catch_all.hpp>
#include <fon/json.h>
#include <fon/std/all.h>


TEST_CASE("test json serialization of std::string", "[json][std][string][serialize]") {
    auto data = std::string{"hallo welt"};
    auto node = fon::json::serialize(data);
    REQUIRE(node.isString());
    REQUIRE(node.asString() == "hallo welt");
}
TEST_CASE("test json deserialization of std::string", "[json][std][string][deserialize]") {
    Json::Value node;
    node = "hallo welt";
    auto data = fon::json::deserialize<std::string>(node);
    REQUIRE(data == "hallo welt");
}

TEST_CASE("test json serialization of std::vector", "[json][std][vector][serialize]") {
    auto data = std::vector<int32_t>{10, 20, 30};
    auto node = fon::json::serialize(data);
    REQUIRE(node.isArray());
    REQUIRE(node.size() == 3);
    REQUIRE(node[0].asInt() == 10);
    REQUIRE(node[1].asInt() == 20);
    REQUIRE(node[2].asInt() == 30);
}

TEST_CASE("test json deserialization of std::vector", "[json][std][vector][deserialize]") {
    Json::Value node;
    node[0] = 10;
    node[1] = 20;
    node[2] = 30;
    auto data = fon::json::deserialize<std::vector<int32_t>>(node);
    REQUIRE(data == (std::vector<int32_t>{10, 20, 30}));
}
TEST_CASE("test json serialization of std::vector with strings", "[json][std][vector][string][serialize]") {
    auto data = std::vector<std::string>{"hallo", "welt", "!"};
    auto node = fon::json::serialize(data);
    REQUIRE(node.isArray());
    REQUIRE(node.size() == 3);
    REQUIRE(node[0].asString() == "hallo");
    REQUIRE(node[1].asString() == "welt");
    REQUIRE(node[2].asString() == "!");
}

TEST_CASE("test json deserialization of std::vector with strings", "[json][std][vector][deserialize]") {
    Json::Value node;
    node[0] = "hallo";
    node[1] = "welt";
    node[2] = "!";
    auto data = fon::json::deserialize<std::vector<std::string>>(node);
    REQUIRE(data == (std::vector<std::string>{"hallo", "welt", "!"}));
}

TEST_CASE("test json serialization of std::array", "[json][std][array][serialize]") {
    auto data = std::array<int32_t, 3>{10, 20, 30};
    auto node = fon::json::serialize(data);
    REQUIRE(node.isArray());
    REQUIRE(node.size() == 3);
    REQUIRE(node[0].asInt() == 10);
    REQUIRE(node[1].asInt() == 20);
    REQUIRE(node[2].asInt() == 30);
}

TEST_CASE("test json deserialization of std::array", "[json][std][array][deserialize]") {
    Json::Value node;
    node[0] = 10;
    node[1] = 20;
    node[2] = 30;
    auto data = fon::json::deserialize<std::array<int32_t, 3>>(node);
    REQUIRE(data == (std::array<int32_t, 3>{10, 20, 30}));
}

TEST_CASE("test json serialization of std::list", "[json][std][list][serialize]") {
    auto data = std::list<int32_t>{10, 20, 30};
    auto node = fon::json::serialize(data);
    REQUIRE(node.isArray());
    REQUIRE(node.size() == 3);
    REQUIRE(node[0].asInt() == 10);
    REQUIRE(node[1].asInt() == 20);
    REQUIRE(node[2].asInt() == 30);
}
TEST_CASE("test json deserialization of std::list", "[json][std][list][deserialize]") {
    Json::Value node;
    node[0] = 10;
    node[1] = 20;
    node[2] = 30;
    auto data = fon::json::deserialize<std::list<int32_t>>(node);
    REQUIRE(data == (std::list<int32_t>{10, 20, 30}));
}
TEST_CASE("test json serialization of std::forward_list", "[json][std][forward_list][serialize]") {
    auto data = std::forward_list<int32_t>{10, 20, 30};
    auto node = fon::json::serialize(data);
    REQUIRE(node.isArray());
    REQUIRE(node.size() == 3);
    REQUIRE(node[0].asInt() == 10);
    REQUIRE(node[1].asInt() == 20);
    REQUIRE(node[2].asInt() == 30);
}
TEST_CASE("test json deserialization of std::forward_list", "[json][std][forward_list][deserialize]") {
    Json::Value node;
    node[0] = 10;
    node[1] = 20;
    node[2] = 30;
    auto data = fon::json::deserialize<std::forward_list<int32_t>>(node);
    REQUIRE(data == (std::forward_list<int32_t>{10, 20, 30}));
}
TEST_CASE("test json serialization of std::deque", "[json][std][deque][serialize]") {
    auto data = std::deque<int32_t>{10, 20, 30};
    auto node = fon::json::serialize(data);
    REQUIRE(node.isArray());
    REQUIRE(node.size() == 3);
    REQUIRE(node[0].asInt() == 10);
    REQUIRE(node[1].asInt() == 20);
    REQUIRE(node[2].asInt() == 30);
}
TEST_CASE("test json deserialization of std::deque", "[json][std][deque][deserialize]") {
    Json::Value node;
    node[0] = 10;
    node[1] = 20;
    node[2] = 30;
    auto data = fon::json::deserialize<std::deque<int32_t>>(node);
    REQUIRE(data == (std::deque<int32_t>{10, 20, 30}));
}

TEST_CASE("test json serialization of std::set", "[json][std][set][serialize]") {
    auto data = std::set<int32_t>{10, 20, 30};
    auto node = fon::json::serialize(data);
    REQUIRE(node.isArray());
    REQUIRE(node.size() == 3);
    REQUIRE(node[0].asInt() == 10);
    REQUIRE(node[1].asInt() == 20);
    REQUIRE(node[2].asInt() == 30);
}
TEST_CASE("test json deserialization of std::set", "[json][std][set][deserialize]") {
    Json::Value node;
    node[0] = 10;
    node[1] = 20;
    node[2] = 30;
    auto data = fon::json::deserialize<std::set<int32_t>>(node);
    REQUIRE(data == (std::set<int32_t>{10, 20, 30}));
}
TEST_CASE("test json serialization of std::unordered_set", "[json][std][unordered_set][serialize]") {
    auto data = std::unordered_set<int32_t>{10, 20, 30};
    auto node = fon::json::serialize(data);
    REQUIRE(node.isArray());
    REQUIRE(node.size() == 3);
    REQUIRE((std::set<int32_t>{node[0].asInt(), node[1].asInt(), node[2].asInt()}) == (std::set<int32_t>{10, 20, 30}));
}
TEST_CASE("test json deserialization of std::unordered_set", "[json][std][unordered_set][deserialize]") {
    Json::Value node;
    node[0] = 10;
    node[1] = 20;
    node[2] = 30;
    auto data = fon::json::deserialize<std::unordered_set<int32_t>>(node);
    REQUIRE(data.size() == 3);
    REQUIRE(data.count(10) == 1);
    REQUIRE(data.count(20) == 1);
    REQUIRE(data.count(30) == 1);
}

TEST_CASE("test json serialization of std::map", "[json][std][map][serialize]") {
    auto data = std::map<std::string, int32_t>{{"k1", 10}, {"k2", 20}, {"k3", 30}};
    auto node = fon::json::serialize(data);
    REQUIRE(node.isObject());
    REQUIRE(node.size() == 3);
    REQUIRE(node["k1"].asInt() == 10);
    REQUIRE(node["k2"].asInt() == 20);
    REQUIRE(node["k3"].asInt() == 30);
}
TEST_CASE("test json deserialization of std::map", "[json][std][map][deserialize]") {
    Json::Value node;
    node["k1"] = 10;
    node["k2"] = 20;
    node["k3"] = 30;
    auto data = fon::json::deserialize<std::map<std::string, int32_t>>(node);
    REQUIRE(data == (std::map<std::string, int32_t>{{"k1", 10}, {"k2", 20}, {"k3", 30}}));
}

TEST_CASE("test json serialization of std::unordered_map", "[json][std][unordered_map][serialize]") {
    auto data = std::unordered_map<std::string, int32_t>{{"k1", 10}, {"k2", 20}, {"k3", 30}};
    auto node = fon::json::serialize(data);
    REQUIRE(node.isObject());
    REQUIRE(node.size() == 3);
    REQUIRE(node["k1"].asInt() == 10);
    REQUIRE(node["k2"].asInt() == 20);
    REQUIRE(node["k3"].asInt() == 30);
}
TEST_CASE("test json deserialization of std::unordered_map", "[json][std][unordered_map][deserialize]") {
    Json::Value node;
    node["k1"] = 10;
    node["k2"] = 20;
    node["k3"] = 30;
    auto data = fon::json::deserialize<std::unordered_map<std::string, int32_t>>(node);
    REQUIRE(data == (std::unordered_map<std::string, int32_t>{{"k1", 10}, {"k2", 20}, {"k3", 30}}));
}
TEST_CASE("test json serialization of std::pair", "[json][std][pair][serialize]") {
    auto data = std::pair<std::string, int32_t>{"hallo welt", 42};
    auto node = fon::json::serialize(data);
    REQUIRE(node.isObject());
    REQUIRE(node.size() == 2);
    REQUIRE(node["0"].asString() == "hallo welt");
    REQUIRE(node["1"].asInt() == 42);
}
TEST_CASE("test json deserialization of std::pair", "[json][std][pair][deserialize]") {
    Json::Value node;
    node["0"] = "hallo welt";
    node["1"] = 42;
    auto data = fon::json::deserialize<std::pair<std::string, int32_t>>(node);
    REQUIRE(data.first == "hallo welt");
    REQUIRE(data.second == 42);
}
TEST_CASE("test json serialization of std::tuple<>", "[json][std][tuple][serialize]") {
    auto data = std::tuple<>{};
    auto node = fon::json::serialize(data);
    REQUIRE(node.size() == 0);
}
TEST_CASE("test json deserialization of std::tuple<>", "[json][std][tuple][deserialize]") {
    Json::Value node;
    auto data = fon::json::deserialize<std::tuple<>>(node);
    REQUIRE(data == std::tuple<>{});
}

TEST_CASE("test json serialization of std::tuple<X>", "[json][std][tuple][serialize]") {
    auto data = std::tuple<std::string> {"hallo welt"};
    auto node = fon::json::serialize(data);
    REQUIRE(node.isObject());
    REQUIRE(node.size() == 1);
    REQUIRE(node["0"].asString() == "hallo welt");
}
TEST_CASE("test json deserialization of std::tuple<X>", "[json][std][tuple][deserialize]") {
    Json::Value node;
    node["0"] = "hallo welt";
    auto data = fon::json::deserialize<std::tuple<std::string>>(node);
    REQUIRE(std::get<0>(data) == "hallo welt");
}


TEST_CASE("test json serialization of std::tuple<X, Y>", "[json][std][tuple][serialize]") {
    auto data = std::tuple<std::string, int32_t>{"hallo welt", 42};
    auto node = fon::json::serialize(data);
    REQUIRE(node.isObject());
    REQUIRE(node.size() == 2);
    REQUIRE(node["0"].asString() == "hallo welt");
    REQUIRE(node["1"].asInt() == 42);
}
TEST_CASE("test json deserialization of std::tuple<X, Y>", "[json][std][tuple][deserialize]") {
    Json::Value node;
    node["0"] = "hallo welt";
    node["1"] = 42;
    auto data = fon::json::deserialize<std::tuple<std::string, int32_t>>(node);
    REQUIRE(std::get<0>(data) == "hallo welt");
    REQUIRE(std::get<1>(data) == 42);
}
TEST_CASE("test json serialization of std::optional", "[json][std][optional][serialize]") {
    auto data = std::optional<std::string>{"hallo welt"};
    auto node = fon::json::serialize(data);
    REQUIRE(node.isArray());
    REQUIRE(node.size() == 1);
    REQUIRE(node[0].isString());
    REQUIRE(node[0].asString() == "hallo welt");
}

TEST_CASE("test json deserialization of std::optional", "[json][std][optional][deserialize]") {
    Json::Value node;
    node[0] = "hallo welt";
    auto data = fon::json::deserialize<std::optional<std::string>>(node);
    REQUIRE(data.has_value());
    REQUIRE(data.value() == "hallo welt");
}

TEST_CASE("test json serialization of empty std::optional", "[json][std][optional][serialize]") {
    auto data = std::optional<std::string>{};
    auto node = fon::json::serialize(data);
    REQUIRE(node.size() == 0);
}
TEST_CASE("test json deserialization of empty std::optional", "[json][std][optional][deserialize]") {
    Json::Value node;
    auto data = fon::json::deserialize<std::optional<std::string>>(node);
    REQUIRE(not data.has_value());
}

TEST_CASE("test json serialization of std::variant (index 0)", "[json][std][variant][serialize]") {
    auto data = std::variant<std::string, int32_t, bool>{std::string{"hallo welt"}};
    auto node = fon::json::serialize(data);

    REQUIRE(node.isObject());
    REQUIRE(node.size() == 2);

    REQUIRE(node["0"].isUInt());
    REQUIRE(node["0"].asUInt() == 0);
    REQUIRE(node["1"].asString() == "hallo welt");
}
TEST_CASE("test json deserialization of std::variant (index 0)", "[json][std][variant][deserialize]") {
    Json::Value node {Json::objectValue};
    node["0"] = 0;
    node["1"] = "hallo welt";
    auto data = fon::json::deserialize<std::variant<std::string, int32_t, bool>>(node);
    REQUIRE(data.index() == 0);
    REQUIRE(std::get<0>(data) == "hallo welt");
}

TEST_CASE("test json serialization of std::variant (index 1)", "[json][std][variant][serialize]") {
    auto data = std::variant<std::string, int32_t, bool>{int32_t{42}};
    auto node = fon::json::serialize(data);

    REQUIRE(node.isObject());
    REQUIRE(node.size() == 2);

    REQUIRE(node["0"].asUInt() == 1);
    REQUIRE(node["1"].asInt() == 42);
}
TEST_CASE("test json deserialization of std::variant (index 1)", "[json][std][variant][deserialize]") {
    Json::Value node {Json::objectValue};
    node["0"] = 1;
    node["1"] = 42;
    auto data = fon::json::deserialize<std::variant<std::string, int32_t, bool>>(node);
    REQUIRE(data.index() == 1);
    REQUIRE(std::get<1>(data) == 42);
}

TEST_CASE("test json serialization of std::variant (index 2)", "[json][std][variant][serialize]") {
    auto data = std::variant<std::string, int32_t, bool>{true};
    auto node = fon::json::serialize(data);

    REQUIRE(node.isObject());
    REQUIRE(node.size() == 2);

    REQUIRE(node["0"].asUInt() == 2);
    REQUIRE(node["1"].asBool() == true);
}
TEST_CASE("test json deserialization of std::variant (index 2)", "[json][std][variant][deserialize]") {
    Json::Value node {Json::objectValue};
    node["0"] = 2;
    node["1"] = true;
    auto data = fon::json::deserialize<std::variant<std::string, int32_t, bool>>(node);
    REQUIRE(data.index() == 2);
    REQUIRE(std::get<2>(data) == true);
}

TEST_CASE("test json serialization of std::filesystem::path", "[json][std][filesystem][path][serialize]") {
    auto data = std::filesystem::path{"./myfile.txt"};
    auto node = fon::json::serialize(data);

    REQUIRE(node.isString());
    REQUIRE(node.asString() == "./myfile.txt");
}

TEST_CASE("test json deserialization of std::filesystem::path", "[json][std][filesystem][path][deserialize]") {
    Json::Value node;
    node = "./some_file";
    auto data = fon::json::deserialize<std::filesystem::path>(node);

    REQUIRE(data == "./some_file");
}

TEST_CASE("test json serialization of std::set<std::filesystem::path>", "[json][std][filesystem][set][path][serialize]") {
    auto data = std::set<std::filesystem::path>{{"./myfile.txt"}};

    auto node = fon::json::serialize(data);

    REQUIRE(node.isArray());
    REQUIRE(node[0].isString());
    REQUIRE(node[0].asString() == "./myfile.txt");
}

TEST_CASE("test json deserialization of std::set<std::filesystem::path>", "[json][std][filesystem][set][path][deserialize]") {
    Json::Value node;
    node[0] = "./some_file";
    auto data = fon::json::deserialize<std::set<std::filesystem::path>>(node);

    REQUIRE(data.size() == 1);
    REQUIRE(*data.begin() == "./some_file");
}

TEST_CASE("test json serialization of std::chrono::time_point<ms>", "[json][std][chrono][time_point][serialize]") {
    auto data = std::chrono::time_point<std::chrono::milliseconds>(std::chrono::milliseconds{42});
    auto node = fon::json::serialize(data);

    REQUIRE(node.isInt());
    REQUIRE(node.asInt() == 42);
}

TEST_CASE("test json deserialization of std::chrono::time_point<ms>", "[json][std][chrono][time_point][deserialize]") {
    Json::Value node;
    node = 42;
    auto data = fon::json::deserialize<std::chrono::time_point<std::chrono::milliseconds>>(node);
    REQUIRE(data == std::chrono::time_point<std::chrono::milliseconds>(std::chrono::milliseconds{42}));
}

TEST_CASE("test json serialization of std::chrono::time_point<ns>", "[json][std][chrono][time_point][serialize]") {
    auto data = std::chrono::time_point<std::chrono::nanoseconds>(std::chrono::nanoseconds{42});
    auto node = fon::json::serialize(data);

    REQUIRE(node.isInt());
    REQUIRE(node.asInt() == 42);
}

TEST_CASE("test json deserialization of std::chrono::time_point<ns>", "[json][std][chrono][time_point][deserialize]") {
    Json::Value node;
    node = 42;
    auto data = fon::json::deserialize<std::chrono::time_point<std::chrono::nanoseconds>>(node);
    REQUIRE(data == std::chrono::time_point<std::chrono::nanoseconds>(std::chrono::nanoseconds{42}));
}

TEST_CASE("test json serialization of std::filesystem::file_time_type", "[json][std][chrono][time_point][serialize]") {
    auto data = std::filesystem::file_time_type(std::chrono::nanoseconds{42});
    auto node = fon::json::serialize(data);

    REQUIRE(node.isInt());
    REQUIRE(node.asInt() == 42);
}

TEST_CASE("test json deserialization of std::filesystem::file_time_type", "[json][std][chrono][time_point][deserialize]") {
    Json::Value node;
    node = 42;
    auto data = fon::json::deserialize<std::filesystem::file_time_type>(node);
    REQUIRE(data == std::filesystem::file_time_type(std::chrono::nanoseconds{42}));
}

TEST_CASE("test json serialization of std::chrono::duration", "[json][std][chrono][duration][serialize]") {
    using namespace std::chrono_literals;
    auto data = 42ms - 20ms;
    auto node = fon::json::serialize(data);

    REQUIRE(node.isInt());
    REQUIRE(node.asInt() == 22);
}

TEST_CASE("test json deserialization of std::chrono::duration", "[json][std][chrono][duration][deserialize]") {
    using namespace std::chrono_literals;

    Json::Value node;
    node = 22;
    using duration = decltype(42ms - 20ms);
    auto data = fon::json::deserialize<duration>(node);
    REQUIRE(data == (42ms - 20ms));
}

TEST_CASE("test json roundtrip of std::map with integer keys", "[json][std][map][serialize][deserialize]") {
    auto data = std::map<int32_t, int32_t>{{-1, 10}, {2, 20}, {300, 30}};
    auto node = fon::json::serialize(data);
    REQUIRE(node.isObject());
    CHECK(node["-1"].asInt() == 10);

    auto res = fon::json::deserialize<std::map<int32_t, int32_t>>(node);
    CHECK(res == data);
}

TEST_CASE("test json deserialization of std::map with invalid integer keys", "[json][std][map][deserialize]") {
    auto node = Json::Value{Json::objectValue};
    node["1x"] = 10;
    CHECK_THROWS(fon::json::deserialize<std::map<int32_t, int32_t>>(node));

    auto node2 = Json::Value{Json::objectValue};
    node2["300"] = 10;
    CHECK_THROWS(fon::json::deserialize<std::map<int8_t, int32_t>>(node2));
}

TEST_CASE("test json deserialization of std::variant with invalid index", "[json][std][variant][deserialize]") {
    auto node = Json::Value{Json::objectValue};
    node["0"] = 3;
    node["1"] = true;
    CHECK_THROWS((fon::json::deserialize<std::variant<std::string, int32_t, bool>>(node)));
}

TEST_CASE("test json deserialization of std::array with wrong length", "[json][std][array][deserialize]") {
    auto longer  = fon::json::serialize(std::vector<int32_t>{1, 2, 3, 4});
    auto shorter = fon::json::serialize(std::vector<int32_t>{1, 2});
    CHECK_THROWS((fon::json::deserialize<std::array<int32_t, 3>>(longer)));
    CHECK_THROWS((fon::json::deserialize<std::array<int32_t, 3>>(shorter)));
}

TEST_CASE("test json roundtrip of std::vector<bool>", "[json][std][vector][bool][serialize][deserialize]") {
    auto data = std::vector<bool>{true, false, false, true, true};
    auto res = fon::json::deserialize<std::vector<bool>>(fon::json::serialize(data));
    CHECK(res == data);

    auto empty = std::vector<bool>{};
    CHECK(fon::json::deserialize<std::vector<bool>>(fon::json::serialize(empty)).empty());
}

TEST_CASE("test json roundtrip of containers with move-only elements", "[json][std][unique_ptr][serialize][deserialize]") {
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
    CHECK(values(fon::json::deserialize<std::vector<UPtr>>(fon::json::serialize(vec))) == std::vector<int32_t>{1, -1, 3});

    auto deq = std::deque<UPtr>{};
    deq.emplace_back(std::make_unique<int32_t>(4));
    CHECK(values(fon::json::deserialize<std::deque<UPtr>>(fon::json::serialize(deq))) == std::vector<int32_t>{4});

    auto lst = std::list<UPtr>{};
    lst.emplace_back(std::make_unique<int32_t>(5));
    CHECK(values(fon::json::deserialize<std::list<UPtr>>(fon::json::serialize(lst))) == std::vector<int32_t>{5});

    auto map = std::map<int32_t, UPtr>{};
    map.emplace(7, std::make_unique<int32_t>(8));
    auto map2 = fon::json::deserialize<std::map<int32_t, UPtr>>(fon::json::serialize(map));
    REQUIRE(map2.size() == 1);
    REQUIRE(map2.at(7));
    CHECK(*map2.at(7) == 8);

    auto var = std::variant<int32_t, UPtr>{std::make_unique<int32_t>(9)};
    auto var2 = fon::json::deserialize<std::variant<int32_t, UPtr>>(fon::json::serialize(var));
    REQUIRE(var2.index() == 1);
    REQUIRE(std::get<1>(var2));
    CHECK(*std::get<1>(var2) == 9);

    auto set = std::set<UPtr>{};
    set.emplace(std::make_unique<int32_t>(10));
    auto set2 = fon::json::deserialize<std::set<UPtr>>(fon::json::serialize(set));
    CHECK(values(set2) == std::vector<int32_t>{10});
}

namespace {
struct MapCtorOnlyjson {
    int32_t x;
    explicit MapCtorOnlyjson(fon::ctor) : x{-1} {}

    static void reflect(auto& visitor, auto& self) {
        visitor["x"] % self.x;
    }
};
}

TEST_CASE("test json roundtrip of std::map with ctor-only values", "[json][std][map][serialize][deserialize]") {
    auto data = std::map<int32_t, MapCtorOnlyjson>{};
    data.emplace(1, MapCtorOnlyjson{fon::ctor{}}).first->second.x = 10;
    auto res = fon::json::deserialize<std::map<int32_t, MapCtorOnlyjson>>(fon::json::serialize(data));
    REQUIRE(res.size() == 1);
    CHECK(res.at(1).x == 10);

    auto udata = std::unordered_map<int32_t, MapCtorOnlyjson>{};
    udata.emplace(2, MapCtorOnlyjson{fon::ctor{}}).first->second.x = 20;
    auto ures = fon::json::deserialize<std::unordered_map<int32_t, MapCtorOnlyjson>>(fon::json::serialize(udata));
    REQUIRE(ures.size() == 1);
    CHECK(ures.at(2).x == 20);
}

TEST_CASE("test json deserialization of std::map with duplicate keys", "[json][std][map][deserialize]") {
    auto node = Json::Value{Json::objectValue};
    node["1"]   = 10;
    node["1.0"] = 20;
    CHECK_THROWS((fon::json::deserialize<std::map<int32_t, int32_t>>(node)));
    CHECK_THROWS((fon::json::deserialize<std::unordered_map<int32_t, int32_t>>(node)));
}

TEST_CASE("test json deserialization of std::map with null values", "[json][std][map][deserialize]") {
    auto node = Json::Value{Json::objectValue};
    node["1"] = Json::Value{};
    // lenient: null skips the value, which stays value-initialized
    auto res = fon::json::deserialize<std::map<int32_t, int32_t>>(node, fon::keys::lenient);
    REQUIRE(res.size() == 1);
    CHECK(res.at(1) == 0);
    // strict: null is not an integer
    CHECK_THROWS_WITH((fon::json::deserialize<std::map<int32_t, int32_t>>(node)), Catch::Matchers::ContainsSubstring("expected an integer"));
}

TEST_CASE("test json roundtrip of non-ascii std::filesystem::path", "[json][std][filesystem][path][serialize][deserialize]") {
    auto data = std::filesystem::path{u8"dir/über/日本.txt"};
    auto res = fon::json::deserialize<std::filesystem::path>(fon::json::serialize(data));
    CHECK(res == data);
    CHECK(res.u8string() == u8"dir/über/日本.txt");
}

TEST_CASE("test json serialization of std::filesystem::path as utf8", "[json][std][filesystem][path][serialize]") {
    auto node = fon::json::serialize(std::filesystem::path{u8"über"});
    CHECK(node.asString() == "\xc3\xbc" "ber");
}

namespace {
struct ContainerTypes {
    std::vector<int32_t> list;
    std::map<std::string, int32_t> map;
    std::optional<int32_t> opt;

    static void reflect(auto& visitor, auto& self) {
        visitor["list"] % self.list;
        visitor["map"]  % self.map;
        visitor["opt"]  % self.opt;
    }
};
}

TEST_CASE("test json deserialization of scalars into containers throws", "[json][std][vector][map][deserialize]") {
    for (auto const& [key, value] : std::vector<std::pair<std::string, Json::Value>>{
            {"list", Json::Value{"abc"}}, {"list", Json::Value{5}}, {"list", Json::Value{Json::objectValue}},
            {"map",  Json::Value{"abc"}}, {"map",  Json::Value{5}}, {"map",  Json::Value{Json::arrayValue}},
            {"opt",  Json::Value{5}}}) {
        INFO(key << ": " << value.toStyledString());
        auto json = Json::Value{Json::objectValue};
        json[key] = value;
        CHECK_THROWS_AS(fon::json::deserialize<ContainerTypes>(json), std::runtime_error);
    }
    // empty containers are fine
    auto res = fon::json::deserialize<ContainerTypes>(fon::json::serialize(ContainerTypes{}));
    CHECK(res.list.empty());
    CHECK(res.map.empty());
    CHECK(!res.opt);
}

namespace {
enum class KeyColor : uint8_t { red = 1, green = 2 };
struct KeyPoint {
    int32_t x{};
    int32_t y{};
    auto operator<=>(KeyPoint const&) const = default;
};
}

TEST_CASE("test json roundtrip of maps with non-string keys", "[json][std][map][serialize][deserialize]") {
    SECTION("struct keys are stored as json text") {
        auto data = std::map<KeyPoint, int32_t>{{{1, 2}, 3}, {{-1, 0}, 4}};
        auto json = fon::json::serialize(data);
        CHECK(json[R"({"x":1,"y":2})"].asInt() == 3);
        CHECK(fon::json::deserialize<decltype(data)>(json) == data);
    }
    SECTION("pair keys") {
        auto data = std::map<std::pair<int32_t, std::string>, int32_t>{{{1, "a"}, 3}};
        CHECK(fon::json::deserialize<decltype(data)>(fon::json::serialize(data)) == data);
    }
    SECTION("enum keys") {
        auto data = std::map<KeyColor, int32_t>{{KeyColor::red, 1}, {KeyColor::green, 2}};
        auto json = fon::json::serialize(data);
        CHECK(json["2"].asInt() == 2);
        CHECK(fon::json::deserialize<decltype(data)>(json) == data);
    }
    SECTION("duration keys") {
        auto data = std::map<std::chrono::seconds, int32_t>{{std::chrono::seconds{5}, 1}};
        CHECK(fon::json::deserialize<decltype(data)>(fon::json::serialize(data)) == data);
    }
#ifdef __SIZEOF_INT128__
    SECTION("128bit keys are stored as decimal strings") {
        auto data = std::map<__int128_t, int32_t>{{static_cast<__int128_t>(1) << 100, 1}};
        auto json = fon::json::serialize(data);
        CHECK(json.isMember("1267650600228229401496703205376"));
        CHECK(fon::json::deserialize<decltype(data)>(json) == data);
    }
#endif
    SECTION("string keys that look like json stay strings") {
        auto data = std::map<std::string, int32_t>{{"1.50", 1}, {"true", 2}, {"{}", 3}, {"", 4}};
        CHECK(fon::json::deserialize<decltype(data)>(fon::json::serialize(data)) == data);
    }
}

TEST_CASE("test json deserialization of std::optional and std::unique_ptr with several elements throws", "[json][std][optional][unique_ptr][deserialize]") {
    auto input = fon::json::serialize(std::vector<int32_t>{1, 2});
    CHECK_THROWS_WITH(fon::json::deserialize<std::optional<int32_t>>(input), Catch::Matchers::ContainsSubstring("expects 0 or 1 elements"));
    CHECK_THROWS_WITH(fon::json::deserialize<std::unique_ptr<int32_t>>(input), Catch::Matchers::ContainsSubstring("expects 0 or 1 elements"));
    CHECK(*fon::json::deserialize<std::optional<int32_t>>(fon::json::serialize(std::vector<int32_t>{3})) == 3);
}

TEST_CASE("test json deserialization of sets with duplicate elements throws", "[json][std][set][unordered_set][deserialize]") {
    auto input = fon::json::serialize(std::vector<int32_t>{1, 2, 1});
    CHECK_THROWS_WITH(fon::json::deserialize<std::set<int32_t>>(input), Catch::Matchers::ContainsSubstring("duplicate element in set"));
    CHECK_THROWS_WITH(fon::json::deserialize<std::unordered_set<int32_t>>(input), Catch::Matchers::ContainsSubstring("duplicate element in set"));
    CHECK(fon::json::deserialize<std::set<int32_t>>(fon::json::serialize(std::vector<int32_t>{2, 1})) == std::set<int32_t>{1, 2});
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

TEST_CASE("test json roundtrip of clock time points in nanoseconds", "[json][std][chrono][time_point][serialize][deserialize]") {
    // time points in their clock's own (platform dependent) unit are stored as nanoseconds
    auto data = MicrosecondClock::time_point{std::chrono::microseconds{-1'500'003}};
    CHECK(fon::json::serialize(data) == fon::json::serialize(int64_t{-1'500'003'000}));
    CHECK(fon::json::deserialize<MicrosecondClock::time_point>(fon::json::serialize(data)) == data);

    // finer values from other platforms are rounded down
    CHECK(fon::json::deserialize<MicrosecondClock::time_point>(fon::json::serialize(int64_t{1'999}))
          == MicrosecondClock::time_point{std::chrono::microseconds{1}});

    // nanoseconds reach about 292 years around the epoch
    auto far = MicrosecondClock::time_point{std::chrono::hours{24 * 365 * 300}};
    CHECK_THROWS_AS(fon::json::serialize(far), std::runtime_error);

    // explicit units are kept, e.g. seconds
    auto secs = std::chrono::sys_seconds{std::chrono::seconds{7}};
    CHECK(fon::json::serialize(secs) == fon::json::serialize(secs.time_since_epoch().count()));

    auto now = std::chrono::system_clock::now();
    CHECK(fon::json::deserialize<std::chrono::system_clock::time_point>(fon::json::serialize(now)) == now);
}

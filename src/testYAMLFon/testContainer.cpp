// SPDX-FileCopyrightText: 2024 Simon Gene Gottlieb
// SPDX-License-Identifier: CC0-1.0
#include <catch2/catch_all.hpp>
#include <fon/yaml.h>
#include <fon/std/all.h>


TEST_CASE("test yaml serialization of std::string", "[yaml][std][string][serialize]") {
    auto data = std::string{"hallo welt"};
    auto node = fon::yaml::serialize(data);
    REQUIRE(node.IsScalar());
    REQUIRE(node.as<std::string>() == "hallo welt");
}
TEST_CASE("test yaml deserialization of std::string", "[yaml][std][string][deserialize]") {
    YAML::Node node;
    node = "hallo welt";
    auto data = fon::yaml::deserialize<std::string>(node);
    REQUIRE(data == "hallo welt");
}

TEST_CASE("test yaml serialization of std::vector", "[yaml][std][vector][serialize]") {
    auto data = std::vector<int32_t>{10, 20, 30};
    auto node = fon::yaml::serialize(data);
    REQUIRE(node.IsSequence());
    REQUIRE(node.size() == 3);
    REQUIRE(node[0].as<int32_t>() == 10);
    REQUIRE(node[1].as<int32_t>() == 20);
    REQUIRE(node[2].as<int32_t>() == 30);
}

TEST_CASE("test yaml deserialization of std::vector", "[yaml][std][vector][deserialize]") {
    YAML::Node node;
    node[0] = 10;
    node[1] = 20;
    node[2] = 30;
    auto data = fon::yaml::deserialize<std::vector<int32_t>>(node);
    REQUIRE(data == (std::vector<int32_t>{10, 20, 30}));
}
TEST_CASE("test yaml serialization of std::vector with strings", "[yaml][std][vector][string][serialize]") {
    auto data = std::vector<std::string>{"hallo", "welt", "!"};
    auto node = fon::yaml::serialize(data);
    REQUIRE(node.IsSequence());
    REQUIRE(node.size() == 3);
    REQUIRE(node[0].as<std::string>() == "hallo");
    REQUIRE(node[1].as<std::string>() == "welt");
    REQUIRE(node[2].as<std::string>() == "!");
}

TEST_CASE("test yaml deserialization of std::vector with strings", "[yaml][std][vector][deserialize]") {
    YAML::Node node;
    node[0] = "hallo";
    node[1] = "welt";
    node[2] = "!";
    auto data = fon::yaml::deserialize<std::vector<std::string>>(node);
    REQUIRE(data == (std::vector<std::string>{"hallo", "welt", "!"}));
}


TEST_CASE("test yaml serialization of std::array", "[yaml][std][array][serialize]") {
    auto data = std::array<int32_t, 3>{10, 20, 30};
    auto node = fon::yaml::serialize(data);
    REQUIRE(node.IsSequence());
    REQUIRE(node.size() == 3);
    REQUIRE(node[0].as<int32_t>() == 10);
    REQUIRE(node[1].as<int32_t>() == 20);
    REQUIRE(node[2].as<int32_t>() == 30);
}

TEST_CASE("test yaml deserialization of std::array", "[yaml][std][array][deserialize]") {
    YAML::Node node;
    node[0] = 10;
    node[1] = 20;
    node[2] = 30;
    auto data = fon::yaml::deserialize<std::array<int32_t, 3>>(node);
    REQUIRE(data == (std::array<int32_t, 3>{10, 20, 30}));
}

TEST_CASE("test yaml serialization of std::list", "[yaml][std][list][serialize]") {
    auto data = std::list<int32_t>{10, 20, 30};
    auto node = fon::yaml::serialize(data);
    REQUIRE(node.IsSequence());
    REQUIRE(node.size() == 3);
    REQUIRE(node[0].as<int32_t>() == 10);
    REQUIRE(node[1].as<int32_t>() == 20);
    REQUIRE(node[2].as<int32_t>() == 30);
}
TEST_CASE("test yaml deserialization of std::list", "[yaml][std][list][deserialize]") {
    YAML::Node node;
    node[0] = 10;
    node[1] = 20;
    node[2] = 30;
    auto data = fon::yaml::deserialize<std::list<int32_t>>(node);
    REQUIRE(data == (std::list<int32_t>{10, 20, 30}));
}
TEST_CASE("test yaml serialization of std::forward_list", "[yaml][std][forward_list][serialize]") {
    auto data = std::forward_list<int32_t>{10, 20, 30};
    auto node = fon::yaml::serialize(data);
    REQUIRE(node.IsSequence());
    REQUIRE(node.size() == 3);
    REQUIRE(node[0].as<int32_t>() == 10);
    REQUIRE(node[1].as<int32_t>() == 20);
    REQUIRE(node[2].as<int32_t>() == 30);
}
TEST_CASE("test yaml deserialization of std::forward_list", "[yaml][std][forward_list][deserialize]") {
    YAML::Node node;
    node[0] = 10;
    node[1] = 20;
    node[2] = 30;
    auto data = fon::yaml::deserialize<std::forward_list<int32_t>>(node);
    REQUIRE(data == (std::forward_list<int32_t>{10, 20, 30}));
}
TEST_CASE("test yaml serialization of std::deque", "[yaml][std][deque][serialize]") {
    auto data = std::deque<int32_t>{10, 20, 30};
    auto node = fon::yaml::serialize(data);
    REQUIRE(node.IsSequence());
    REQUIRE(node.size() == 3);
    REQUIRE(node[0].as<int32_t>() == 10);
    REQUIRE(node[1].as<int32_t>() == 20);
    REQUIRE(node[2].as<int32_t>() == 30);
}
TEST_CASE("test yaml deserialization of std::deque", "[yaml][std][deque][deserialize]") {
    YAML::Node node;
    node[0] = 10;
    node[1] = 20;
    node[2] = 30;
    auto data = fon::yaml::deserialize<std::deque<int32_t>>(node);
    REQUIRE(data == (std::deque<int32_t>{10, 20, 30}));
}

TEST_CASE("test yaml serialization of std::set", "[yaml][std][set][serialize]") {
    auto data = std::set<int32_t>{10, 20, 30};
    auto node = fon::yaml::serialize(data);
    REQUIRE(node.IsSequence());
    REQUIRE(node.size() == 3);
    REQUIRE(node[0].as<int32_t>() == 10);
    REQUIRE(node[1].as<int32_t>() == 20);
    REQUIRE(node[2].as<int32_t>() == 30);
}
TEST_CASE("test yaml deserialization of std::set", "[yaml][std][set][deserialize]") {
    YAML::Node node;
    node[0] = 10;
    node[1] = 20;
    node[2] = 30;
    auto data = fon::yaml::deserialize<std::set<int32_t>>(node);
    REQUIRE(data == (std::set<int32_t>{10, 20, 30}));
}
TEST_CASE("test yaml serialization of std::unordered_set", "[yaml][std][unordered_set][serialize]") {
    auto data = std::unordered_set<int32_t>{10, 20, 30};
    auto node = fon::yaml::serialize(data);
    REQUIRE(node.IsSequence());
    REQUIRE(node.size() == 3);
    REQUIRE((std::set<int32_t>{node[0].as<int32_t>(), node[1].as<int32_t>(), node[2].as<int32_t>()}) == (std::set<int32_t>{10, 20, 30}));
}
TEST_CASE("test yaml deserialization of std::unordered_set", "[yaml][std][unordered_set][deserialize]") {
    YAML::Node node;
    node[0] = 10;
    node[1] = 20;
    node[2] = 30;
    auto data = fon::yaml::deserialize<std::unordered_set<int32_t>>(node);
    REQUIRE(data.size() == 3);
    REQUIRE(data.count(10) == 1);
    REQUIRE(data.count(20) == 1);
    REQUIRE(data.count(30) == 1);
}

TEST_CASE("test yaml serialization of std::map", "[yaml][std][map][serialize]") {
    auto data = std::map<std::string, int32_t>{{"k1", 10}, {"k2", 20}, {"k3", 30}};
    auto node = fon::yaml::serialize(data);
    REQUIRE(node.IsMap());
    REQUIRE(node.size() == 3);
    REQUIRE(node["k1"].as<int32_t>() == 10);
    REQUIRE(node["k2"].as<int32_t>() == 20);
    REQUIRE(node["k3"].as<int32_t>() == 30);
}
TEST_CASE("test yaml deserialization of std::map", "[yaml][std][map][deserialize]") {
    YAML::Node node;
    node["k1"] = 10;
    node["k2"] = 20;
    node["k3"] = 30;
    auto data = fon::yaml::deserialize<std::map<std::string, int32_t>>(node);
    REQUIRE(data == (std::map<std::string, int32_t>{{"k1", 10}, {"k2", 20}, {"k3", 30}}));
}

TEST_CASE("test yaml serialization of std::unordered_map", "[yaml][std][unordered_map][serialize]") {
    auto data = std::unordered_map<std::string, int32_t>{{"k1", 10}, {"k2", 20}, {"k3", 30}};
    auto node = fon::yaml::serialize(data);
    REQUIRE(node.IsMap());
    REQUIRE(node.size() == 3);
    REQUIRE(node["k1"].as<int32_t>() == 10);
    REQUIRE(node["k2"].as<int32_t>() == 20);
    REQUIRE(node["k3"].as<int32_t>() == 30);
}
TEST_CASE("test yaml deserialization of std::unordered_map", "[yaml][std][unordered_map][deserialize]") {
    YAML::Node node;
    node["k1"] = 10;
    node["k2"] = 20;
    node["k3"] = 30;
    auto data = fon::yaml::deserialize<std::unordered_map<std::string, int32_t>>(node);
    REQUIRE(data == (std::unordered_map<std::string, int32_t>{{"k1", 10}, {"k2", 20}, {"k3", 30}}));
}
TEST_CASE("test yaml serialization of std::pair", "[yaml][std][pair][serialize]") {
    auto data = std::pair<std::string, int32_t>{"hallo welt", 42};
    auto node = fon::yaml::serialize(data);
    REQUIRE(node.IsMap());
    REQUIRE(node.size() == 2);
    REQUIRE(node[0].as<std::string>() == "hallo welt");
    REQUIRE(node[1].as<int32_t>() == 42);
}
TEST_CASE("test yaml deserialization of std::pair", "[yaml][std][pair][deserialize]") {
    YAML::Node node;
    node[0] = "hallo welt";
    node[1] = 42;
    auto data = fon::yaml::deserialize<std::pair<std::string, int32_t>>(node);
    REQUIRE(data.first == "hallo welt");
    REQUIRE(data.second == 42);
}
TEST_CASE("test yaml serialization of std::tuple<>", "[yaml][std][tuple][serialize]") {
    auto data = std::tuple<>{};
    auto node = fon::yaml::serialize(data);
    REQUIRE(node.size() == 0);
}
TEST_CASE("test yaml deserialization of std::tuple<>", "[yaml][std][tuple][deserialize]") {
    YAML::Node node;
    auto data = fon::yaml::deserialize<std::tuple<>>(node);
    REQUIRE(data == std::tuple<>{});
}

TEST_CASE("test yaml serialization of std::tuple<X>", "[yaml][std][tuple][serialize]") {
    auto data = std::tuple<std::string> {"hallo welt"};
    auto node = fon::yaml::serialize(data);
    REQUIRE(node.IsMap());
    REQUIRE(node.size() == 1);
    REQUIRE(node[0].as<std::string>() == "hallo welt");
}
TEST_CASE("test yaml deserialization of std::tuple<X>", "[yaml][std][tuple][deserialize]") {
    YAML::Node node;
    node[0] = "hallo welt";
    auto data = fon::yaml::deserialize<std::tuple<std::string>>(node);
    REQUIRE(std::get<0>(data) == "hallo welt");
}


TEST_CASE("test yaml serialization of std::tuple<X, Y>", "[yaml][std][tuple][serialize]") {
    auto data = std::tuple<std::string, int32_t>{"hallo welt", 42};
    auto node = fon::yaml::serialize(data);
    REQUIRE(node.IsMap());
    REQUIRE(node.size() == 2);
    REQUIRE(node[0].as<std::string>() == "hallo welt");
    REQUIRE(node[1].as<int32_t>() == 42);
}
TEST_CASE("test yaml deserialization of std::tuple<X, Y>", "[yaml][std][tuple][deserialize]") {
    YAML::Node node;
    node[0] = "hallo welt";
    node[1] = 42;
    auto data = fon::yaml::deserialize<std::tuple<std::string, int32_t>>(node);
    REQUIRE(std::get<0>(data) == "hallo welt");
    REQUIRE(std::get<1>(data) == 42);
}
TEST_CASE("test yaml serialization of std::optional", "[yaml][std][optional][serialize]") {
    auto data = std::optional<std::string>{"hallo welt"};
    auto node = fon::yaml::serialize(data);
    REQUIRE(node.IsSequence());
    REQUIRE(node.size() == 1);
    REQUIRE(node[0].IsScalar());
    REQUIRE(node[0].as<std::string>() == "hallo welt");
}

TEST_CASE("test yaml deserialization of std::optional", "[yaml][std][optional][deserialize]") {
    YAML::Node node;
    node[0] = "hallo welt";
    auto data = fon::yaml::deserialize<std::optional<std::string>>(node);
    REQUIRE(data.has_value());
    REQUIRE(data.value() == "hallo welt");
}

TEST_CASE("test yaml serialization of empty std::optional", "[yaml][std][optional][serialize]") {
    auto data = std::optional<std::string>{};
    auto node = fon::yaml::serialize(data);
    REQUIRE(node.size() == 0);
}
TEST_CASE("test yaml deserialization of empty std::optional", "[yaml][std][optional][deserialize]") {
    YAML::Node node;
    auto data = fon::yaml::deserialize<std::optional<std::string>>(node);
    REQUIRE(not data.has_value());
}

TEST_CASE("test yaml serialization of std::variant (index 0)", "[yaml][std][variant][serialize]") {
    auto data = std::variant<std::string, int32_t, bool>{std::string{"hallo welt"}};
    auto node = fon::yaml::serialize(data);

    REQUIRE(node.IsMap());
    REQUIRE(node.size() == 2);

    REQUIRE(node[0].IsScalar());
    REQUIRE(node[0].as<size_t>() == 0);
    REQUIRE(node[1].as<std::string>() == "hallo welt");
}
TEST_CASE("test yaml deserialization of std::variant (index 0)", "[yaml][std][variant][deserialize]") {
    YAML::Node node {YAML::NodeType::Map};
    node[0] = 0;
    node[1] = "hallo welt";
    auto data = fon::yaml::deserialize<std::variant<std::string, int32_t, bool>>(node);
    REQUIRE(data.index() == 0);
    REQUIRE(std::get<0>(data) == "hallo welt");
}

TEST_CASE("test yaml serialization of std::variant (index 1)", "[yaml][std][variant][serialize]") {
    auto data = std::variant<std::string, int32_t, bool>{int32_t{42}};
    auto node = fon::yaml::serialize(data);

    REQUIRE(node.IsMap());
    REQUIRE(node.size() == 2);

    REQUIRE(node[0].as<size_t>() == 1);
    REQUIRE(node[1].as<int32_t>() == 42);
}
TEST_CASE("test yaml deserialization of std::variant (index 1)", "[yaml][std][variant][deserialize]") {
    YAML::Node node {YAML::NodeType::Map};
    node[0] = 1;
    node[1] = 42;
    auto data = fon::yaml::deserialize<std::variant<std::string, int32_t, bool>>(node);
    REQUIRE(data.index() == 1);
    REQUIRE(std::get<1>(data) == 42);
}

TEST_CASE("test yaml serialization of std::variant (index 2)", "[yaml][std][variant][serialize]") {
    auto data = std::variant<std::string, int32_t, bool>{true};
    auto node = fon::yaml::serialize(data);

    REQUIRE(node.IsMap());
    REQUIRE(node.size() == 2);

    REQUIRE(node[0].as<size_t>() == 2);
    REQUIRE(node[1].as<bool>() == true);
}
TEST_CASE("test yaml deserialization of std::variant (index 2)", "[yaml][std][variant][deserialize]") {
    YAML::Node node {YAML::NodeType::Map};
    node[0] = 2;
    node[1] = true;
    auto data = fon::yaml::deserialize<std::variant<std::string, int32_t, bool>>(node);
    REQUIRE(data.index() == 2);
    REQUIRE(std::get<2>(data) == true);
}

TEST_CASE("test yaml serialization of std::filesystem::path", "[yaml][std][filesystem][path][serialize]") {
    auto data = std::filesystem::path{"./myfile.txt"};
    auto node = fon::yaml::serialize(data);

    REQUIRE(node.IsScalar());
    REQUIRE(node.as<std::string>() == "./myfile.txt");
}

TEST_CASE("test yaml deserialization of std::filesystem::path", "[yaml][std][filesystem][path][deserialize]") {
    YAML::Node node;
    node = "./some_file";
    auto data = fon::yaml::deserialize<std::filesystem::path>(node);

    REQUIRE(data == "./some_file");
}

TEST_CASE("test yaml serialization of std::set<std::filesystem::path>", "[yaml][std][filesystem][set][path][serialize]") {
    auto data = std::set<std::filesystem::path>{{"./myfile.txt"}};

    auto node = fon::yaml::serialize(data);

    REQUIRE(node.IsSequence());
    REQUIRE(node[0].IsScalar());
    REQUIRE(node[0].as<std::string>() == "./myfile.txt");
}

TEST_CASE("test yaml deserialization of std::set<std::filesystem::path>", "[yaml][std][filesystem][set][path][deserialize]") {
    YAML::Node node;
    node[0] = "./some_file";
    auto data = fon::yaml::deserialize<std::set<std::filesystem::path>>(node);

    REQUIRE(data.size() == 1);
    REQUIRE(*data.begin() == "./some_file");
}

TEST_CASE("test yaml serialization of std::chrono::time_point<ms>", "[yaml][std][chrono][time_point][serialize]") {
    auto data = std::chrono::time_point<std::chrono::milliseconds>(std::chrono::milliseconds{42});
    auto node = fon::yaml::serialize(data);

    REQUIRE(node.IsScalar());
    REQUIRE(node.as<int>() == 42);
}

TEST_CASE("test yaml deserialization of std::chrono::time_point<ms>", "[yaml][std][chrono][time_point][deserialize]") {
    YAML::Node node;
    node = 42;
    auto data = fon::yaml::deserialize<std::chrono::time_point<std::chrono::milliseconds>>(node);
    REQUIRE(data == std::chrono::time_point<std::chrono::milliseconds>(std::chrono::milliseconds{42}));
}

TEST_CASE("test yaml serialization of std::chrono::time_point<ns>", "[yaml][std][chrono][time_point][serialize]") {
    auto data = std::chrono::time_point<std::chrono::nanoseconds>(std::chrono::nanoseconds{42});
    auto node = fon::yaml::serialize(data);

    REQUIRE(node.IsScalar());
    REQUIRE(node.as<int>() == 42);
}

TEST_CASE("test yaml deserialization of std::chrono::time_point<ns>", "[yaml][std][chrono][time_point][deserialize]") {
    YAML::Node node;
    node = 42;
    auto data = fon::yaml::deserialize<std::chrono::time_point<std::chrono::nanoseconds>>(node);
    REQUIRE(data == std::chrono::time_point<std::chrono::nanoseconds>(std::chrono::nanoseconds{42}));
}

TEST_CASE("test yaml serialization of std::filesystem::file_time_type", "[yaml][std][chrono][time_point][serialize]") {
    auto data = std::filesystem::file_time_type(std::chrono::nanoseconds{42});
    auto node = fon::yaml::serialize(data);

    REQUIRE(node.IsScalar());
    REQUIRE(node.as<int>() == 42);
}

TEST_CASE("test yaml deserialization of std::filesystem::file_time_type", "[yaml][std][chrono][time_point][deserialize]") {
    YAML::Node node;
    node = 42;
    auto data = fon::yaml::deserialize<std::filesystem::file_time_type>(node);
    REQUIRE(data == std::filesystem::file_time_type(std::chrono::nanoseconds{42}));
}

TEST_CASE("test yaml serialization of std::chrono::duration", "[yaml][std][chrono][duration][serialize]") {
    using namespace std::chrono_literals;
    auto data = 42ms - 20ms;
    auto node = fon::yaml::serialize(data);

    REQUIRE(node.IsScalar());
    REQUIRE(node.as<int>() == 22);
}

TEST_CASE("test yaml deserialization of std::chrono::duration", "[yaml][std][chrono][duration][deserialize]") {
    using namespace std::chrono_literals;

    YAML::Node node;
    node = 22;
    using duration = decltype(42ms - 20ms);
    auto data = fon::yaml::deserialize<duration>(node);
    REQUIRE(data == (42ms - 20ms));
}

TEST_CASE("test yaml deserialization of std::variant with invalid index", "[yaml][std][variant][deserialize]") {
    auto node = YAML::Load("{0: 3, 1: true}");
    CHECK_THROWS((fon::yaml::deserialize<std::variant<std::string, int32_t, bool>>(node)));
}

TEST_CASE("test yaml deserialization of std::array with wrong length", "[yaml][std][array][deserialize]") {
    CHECK_THROWS((fon::yaml::deserialize<std::array<int32_t, 3>>(YAML::Load("[1, 2, 3, 4]"))));
    CHECK_THROWS((fon::yaml::deserialize<std::array<int32_t, 3>>(YAML::Load("[1, 2]"))));
}

TEST_CASE("test yaml roundtrip of std::vector<bool>", "[yaml][std][vector][bool][serialize][deserialize]") {
    auto data = std::vector<bool>{true, false, false, true, true};
    auto res = fon::yaml::deserialize<std::vector<bool>>(fon::yaml::serialize(data));
    CHECK(res == data);

    auto empty = std::vector<bool>{};
    CHECK(fon::yaml::deserialize<std::vector<bool>>(fon::yaml::serialize(empty)).empty());
}

TEST_CASE("test yaml roundtrip of containers with move-only elements", "[yaml][std][unique_ptr][serialize][deserialize]") {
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
    CHECK(values(fon::yaml::deserialize<std::vector<UPtr>>(fon::yaml::serialize(vec))) == std::vector<int32_t>{1, -1, 3});

    auto deq = std::deque<UPtr>{};
    deq.emplace_back(std::make_unique<int32_t>(4));
    CHECK(values(fon::yaml::deserialize<std::deque<UPtr>>(fon::yaml::serialize(deq))) == std::vector<int32_t>{4});

    auto lst = std::list<UPtr>{};
    lst.emplace_back(std::make_unique<int32_t>(5));
    CHECK(values(fon::yaml::deserialize<std::list<UPtr>>(fon::yaml::serialize(lst))) == std::vector<int32_t>{5});

    auto map = std::map<int32_t, UPtr>{};
    map.emplace(7, std::make_unique<int32_t>(8));
    auto map2 = fon::yaml::deserialize<std::map<int32_t, UPtr>>(fon::yaml::serialize(map));
    REQUIRE(map2.size() == 1);
    REQUIRE(map2.at(7));
    CHECK(*map2.at(7) == 8);

    auto var = std::variant<int32_t, UPtr>{std::make_unique<int32_t>(9)};
    auto var2 = fon::yaml::deserialize<std::variant<int32_t, UPtr>>(fon::yaml::serialize(var));
    REQUIRE(var2.index() == 1);
    REQUIRE(std::get<1>(var2));
    CHECK(*std::get<1>(var2) == 9);

    auto set = std::set<UPtr>{};
    set.emplace(std::make_unique<int32_t>(10));
    auto set2 = fon::yaml::deserialize<std::set<UPtr>>(fon::yaml::serialize(set));
    CHECK(values(set2) == std::vector<int32_t>{10});
}

namespace {
struct MapCtorOnlyyaml {
    int32_t x;
    explicit MapCtorOnlyyaml(fon::ctor) : x{-1} {}

    static void reflect(auto& visitor, auto& self) {
        visitor["x"] % self.x;
    }
};
}

TEST_CASE("test yaml roundtrip of std::map with ctor-only values", "[yaml][std][map][serialize][deserialize]") {
    auto data = std::map<int32_t, MapCtorOnlyyaml>{};
    data.emplace(1, MapCtorOnlyyaml{fon::ctor{}}).first->second.x = 10;
    auto res = fon::yaml::deserialize<std::map<int32_t, MapCtorOnlyyaml>>(fon::yaml::serialize(data));
    REQUIRE(res.size() == 1);
    CHECK(res.at(1).x == 10);

    auto udata = std::unordered_map<int32_t, MapCtorOnlyyaml>{};
    udata.emplace(2, MapCtorOnlyyaml{fon::ctor{}}).first->second.x = 20;
    auto ures = fon::yaml::deserialize<std::unordered_map<int32_t, MapCtorOnlyyaml>>(fon::yaml::serialize(udata));
    REQUIRE(ures.size() == 1);
    CHECK(ures.at(2).x == 20);
}

TEST_CASE("test yaml deserialization of std::map with duplicate keys", "[yaml][std][map][deserialize]") {
    auto node = YAML::Load("{1: 10, 01: 20}");
    CHECK_THROWS((fon::yaml::deserialize<std::map<int32_t, int32_t>>(node)));
    CHECK_THROWS((fon::yaml::deserialize<std::unordered_map<int32_t, int32_t>>(node)));
}

TEST_CASE("test yaml roundtrip of non-ascii std::filesystem::path", "[yaml][std][filesystem][path][serialize][deserialize]") {
    auto data = std::filesystem::path{u8"dir/über/日本.txt"};
    auto res = fon::yaml::deserialize<std::filesystem::path>(fon::yaml::serialize(data));
    CHECK(res == data);
    CHECK(res.u8string() == u8"dir/über/日本.txt");
}

TEST_CASE("test yaml deserialization of std::unique_ptr<YAML::Node>", "[yaml][std][unique_ptr][deserialize]") {
    static_assert(not fon::use_ctor_tag_v<YAML::Node>);
    auto data = std::make_unique<YAML::Node>(YAML::Load("{a: 1}"));
    auto res = fon::yaml::deserialize<std::unique_ptr<YAML::Node>>(fon::yaml::serialize(data));
    REQUIRE(res);
    CHECK((*res)["a"].as<int>() == 1);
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

TEST_CASE("test yaml deserialization of scalars into containers throws", "[yaml][std][vector][map][deserialize]") {
    for (auto const* input : {"{list: abc}", "{list: 5}", "{list: {a: 1}}",
                              "{map: abc}", "{map: 5}", "{map: [1, 2]}",
                              "{opt: 5}"}) {
        INFO(input);
        CHECK_THROWS_AS(fon::yaml::deserialize<ContainerTypes>(YAML::Load(input)), std::runtime_error);
    }
    // empty containers (saved as null) are fine
    auto res = fon::yaml::deserialize<ContainerTypes>(fon::yaml::serialize(ContainerTypes{}));
    CHECK(res.list.empty());
    CHECK(res.map.empty());
    CHECK(!res.opt);
}

TEST_CASE("test yaml deserialization of std::optional and std::unique_ptr with several elements throws", "[yaml][std][optional][unique_ptr][deserialize]") {
    auto input = fon::yaml::serialize(std::vector<int32_t>{1, 2});
    CHECK_THROWS_WITH(fon::yaml::deserialize<std::optional<int32_t>>(input), Catch::Matchers::ContainsSubstring("expects 0 or 1 elements"));
    CHECK_THROWS_WITH(fon::yaml::deserialize<std::unique_ptr<int32_t>>(input), Catch::Matchers::ContainsSubstring("expects 0 or 1 elements"));
    CHECK(*fon::yaml::deserialize<std::optional<int32_t>>(fon::yaml::serialize(std::vector<int32_t>{3})) == 3);
}

TEST_CASE("test yaml deserialization of sets with duplicate elements throws", "[yaml][std][set][unordered_set][deserialize]") {
    auto input = fon::yaml::serialize(std::vector<int32_t>{1, 2, 1});
    CHECK_THROWS_WITH(fon::yaml::deserialize<std::set<int32_t>>(input), Catch::Matchers::ContainsSubstring("duplicate element in set"));
    CHECK_THROWS_WITH(fon::yaml::deserialize<std::unordered_set<int32_t>>(input), Catch::Matchers::ContainsSubstring("duplicate element in set"));
    CHECK(fon::yaml::deserialize<std::set<int32_t>>(fon::yaml::serialize(std::vector<int32_t>{2, 1})) == std::set<int32_t>{1, 2});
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

TEST_CASE("test yaml roundtrip of clock time points in nanoseconds", "[yaml][std][chrono][time_point][serialize][deserialize]") {
    // time points in their clock's own (platform dependent) unit are stored as nanoseconds
    auto data = MicrosecondClock::time_point{std::chrono::microseconds{-1'500'003}};
    CHECK(fon::yaml::serialize(data).Scalar() == "-1500003000"); // YAML::Node::operator== compares identity
    CHECK(fon::yaml::deserialize<MicrosecondClock::time_point>(fon::yaml::serialize(data)) == data);

    // finer values from other platforms are rounded down
    CHECK(fon::yaml::deserialize<MicrosecondClock::time_point>(fon::yaml::serialize(int64_t{1'999}))
          == MicrosecondClock::time_point{std::chrono::microseconds{1}});

    // nanoseconds reach about 292 years around the epoch
    auto far = MicrosecondClock::time_point{std::chrono::hours{24 * 365 * 300}};
    CHECK_THROWS_AS(fon::yaml::serialize(far), std::runtime_error);

    // explicit units are kept, e.g. seconds
    auto secs = std::chrono::sys_seconds{std::chrono::seconds{7}};
    CHECK(fon::yaml::serialize(secs).Scalar() == "7");

    auto now = std::chrono::system_clock::now();
    CHECK(fon::yaml::deserialize<std::chrono::system_clock::time_point>(fon::yaml::serialize(now)) == now);
}

// SPDX-FileCopyrightText: 2024 Simon Gene Gottlieb
// SPDX-License-Identifier: CC0-1.0
#include <catch2/catch_all.hpp>
#include <fon/yaml.h>
#include <fon/std/all.h>

#include <unordered_set>

namespace {


struct A {
    std::vector<int32_t> xs;
    int32_t* ptr{nullptr};

    constexpr static void reflect(auto& visitor, auto& self) {
        visitor["xs"]  % self.xs;
        visitor["ptr"] % self.ptr;
    }
};

TEST_CASE("test yaml serialization of raw pointers", "[yaml][raw][pointer][serialize]") {
    auto data = A{{10, 20, 30}};
    data.ptr = &data.xs[1];

    auto node = fon::yaml::serialize(data);

    REQUIRE(node.IsMap());
    REQUIRE(node["ptr"].as<std::string>() == "/xs/1");
}

TEST_CASE("test yaml deserialization of raw pointers", "[yaml][raw][pointer][deserialize]") {
    YAML::Node node;
    node["xs"][0] = 10;
    node["xs"][1] = 20;
    node["xs"][2] = 30;
    node["ptr"] = "/xs/1";

    auto data = fon::yaml::deserialize<A>(node);

    REQUIRE(data.xs == (std::vector<int32_t>{10, 20, 30}));
    REQUIRE(data.ptr == &data.xs[1]);
}

TEST_CASE("test yaml serialization of unique_ptr pointers", "[yaml][std][unique_ptr][pointer][serialize]") {
    auto data = std::make_unique<int32_t>(42);
    auto node = fon::yaml::serialize(data);
    REQUIRE(node.IsSequence());
    CHECK(node[0].as<int32_t>() == 42);
}

TEST_CASE("test yaml deserialization of unique_ptr pointers", "[yaml][std][unique_ptr][pointer][deserialize]") {
    YAML::Node node;
    node[0] = 42;

    auto data = fon::yaml::deserialize<std::unique_ptr<int32_t>>(node);
    REQUIRE(data);
    CHECK(*data == 42);
}

struct B {
    std::unique_ptr<int32_t> uptr;
    int* ptr{nullptr};

    static void reflect(auto& visitor,auto& self) {
        visitor["uptr"] % self.uptr;
        visitor["ptr"]  % self.ptr;
    }
};

TEST_CASE("test yaml serialization of unique_ptr pointers and raw pointers", "[yaml][std][unique_ptr][raw][pointer][serialize][struct]") {
    auto data = B{};
    data.uptr = std::make_unique<int32_t>(42);
    data.ptr = data.uptr.get();

    auto node = fon::yaml::serialize(data);

    REQUIRE(node.IsMap());
    REQUIRE(node["uptr"].IsSequence());
    CHECK(node["uptr"][0].as<int32_t>() == 42);
    CHECK(node["ptr"].as<std::string>() == "/uptr/0");
}

TEST_CASE("test yaml deserialization of unique_ptr pointers and raw pointers", "[yaml][std][unique_ptr][raw][pointer][deserialize][struct]") {
    YAML::Node node;
    node["uptr"][0] = 43;
    node["ptr"] = "/uptr/0";

    auto data = fon::yaml::deserialize<B>(node);
    REQUIRE(data.uptr);
    REQUIRE(*data.uptr == 43);
    REQUIRE(data.ptr == data.uptr.get());
}

struct Base {
    int32_t x;

    static void reflect(auto& visitor, auto& self) {
        visitor["x"] % self.x;
    }
};
struct Derived : Base {
    int32_t y;
    Base* self;

    static void reflect(auto& visitor, auto& self) {
        Base::reflect(visitor, self);
        visitor["y"]    % self.y;
        visitor["self"] % self.self;
    }
};

TEST_CASE("test yaml serialization of base pointers", "[yaml][raw][base][pointer][serialize][struct]") {
    auto data = std::make_unique<Derived>();
    data->x = 5;
    data->y = 6;
    data->self = data.get();

    auto node = fon::yaml::serialize(data);
    REQUIRE(node.IsSequence());
    REQUIRE(node[0].IsMap());
    CHECK(node[0]["x"].as<int32_t>() == 5);
    CHECK(node[0]["y"].as<int32_t>() == 6);
    CHECK(node[0]["self"].as<std::string>() == "/0");
}

TEST_CASE("test yaml deserialization of base pointers", "[yaml][raw][base][pointer][deserialize][struct]") {
    YAML::Node node;
    node[0]["x"] = 7;
    node[0]["y"] = 8;
    node[0]["self"] = "/0";

    auto data = fon::yaml::deserialize<std::unique_ptr<Derived>>(node);
    REQUIRE(data != nullptr);
    CHECK(data->x == 7);
    CHECK(data->y == 8);
    CHECK(data->self == data.get());
}

}

namespace {
struct PtrItem {
    int32_t* ptr{};

    static void reflect(auto& visitor, auto& self) {
        visitor["ptr"] % self.ptr;
    }
};
struct PtrInMap {
    int32_t x{};
    std::map<int32_t, PtrItem> items;

    static void reflect(auto& visitor, auto& self) {
        visitor["x"]     % self.x;
        visitor["items"] % self.items;
    }
};
}

TEST_CASE("test yaml deserialization of raw pointers inside map values", "[yaml][std][map][raw][pointer][deserialize]") {
    auto data = PtrInMap{};
    data.x = 42;
    data.items[1].ptr = &data.x;

    auto input = fon::yaml::serialize(data);
    auto res = fon::yaml::deserialize<PtrInMap>(input);
    REQUIRE(res.items.size() == 1);
    REQUIRE(res.items.at(1).ptr == &res.x);
}

namespace {
struct PtrIntoKeyed {
    std::map<std::string, int32_t> m;
    std::pair<int32_t, int32_t> p{};
    int32_t* ptrM{};
    int32_t* ptrP{};

    static void reflect(auto& visitor, auto& self) {
        visitor["m"]    % self.m;
        visitor["p"]    % self.p;
        visitor["ptrM"] % self.ptrM;
        visitor["ptrP"] % self.ptrP;
    }
};
}

TEST_CASE("test yaml roundtrip of raw pointers into string keyed maps and pairs", "[yaml][std][map][pair][raw][pointer][serialize][deserialize]") {
    auto data = PtrIntoKeyed{};
    data.m = {{"a", 1}, {"b", 2}};
    data.p = {3, 4};
    data.ptrM = &data.m["b"];
    data.ptrP = &data.p.second;

    auto input = fon::yaml::serialize(data);
    auto res = fon::yaml::deserialize<PtrIntoKeyed>(input);
    REQUIRE(res.m.size() == 2);
    CHECK(res.ptrM == &res.m.at("b"));
    CHECK(res.ptrP == &res.p.second);
}

namespace {
struct ManyPtrs {
    std::vector<int32_t> values;
    std::vector<int32_t*> ptrs;
    std::vector<int32_t const*> constPtrs;

    static void reflect(auto& visitor, auto& self) {
        visitor["values"]    % self.values;
        visitor["ptrs"]      % self.ptrs;
        visitor["constPtrs"] % self.constPtrs;
    }
};
}

TEST_CASE("test yaml roundtrip of many raw pointers", "[yaml][raw][pointer][serialize][deserialize]") {
    auto data = ManyPtrs{};
    size_t const n = 5000;
    data.values.resize(n);
    for (size_t i{0}; i < n; ++i) {
        data.ptrs.push_back(i % 7 == 0 ? nullptr : &data.values[n - 1 - i]);
        data.constPtrs.push_back(&data.values[(i * 13) % n]);
    }
    auto res = fon::yaml::deserialize<ManyPtrs>(fon::yaml::serialize(data));
    REQUIRE(res.ptrs.size() == n);
    REQUIRE(res.constPtrs.size() == n);
    for (size_t i{0}; i < n; ++i) {
        CHECK(res.ptrs[i] == (i % 7 == 0 ? nullptr : &res.values[n - 1 - i]));
        CHECK(res.constPtrs[i] == &res.values[(i * 13) % n]);
    }
}

namespace {
struct VariantPtrItem {
    int32_t* ptr{};

    static void reflect(auto& visitor, auto& self) {
        visitor["ptr"] % self.ptr;
    }
};
struct PtrInVariant {
    int32_t x{};
    std::variant<int32_t, VariantPtrItem> var;

    static void reflect(auto& visitor, auto& self) {
        visitor["x"]   % self.x;
        visitor["var"] % self.var;
    }
};
}

TEST_CASE("test yaml roundtrip of raw pointers inside std::variant", "[yaml][std][variant][raw][pointer][serialize][deserialize]") {
    auto data = PtrInVariant{};
    data.x = 42;
    data.var = VariantPtrItem{&data.x};

    auto res = fon::yaml::deserialize<PtrInVariant>(fon::yaml::serialize(data));
    REQUIRE(res.var.index() == 1);
    CHECK(std::get<1>(res.var).ptr == &res.x);
}

namespace {
struct PtrIntoUnorderedSet {
    std::unordered_set<int32_t> values;
    std::unordered_set<std::string> names;
    int32_t const* value{};
    std::string const* name{};

    static void reflect(auto& visitor, auto& self) {
        visitor["values"] % self.values;
        visitor["names"]  % self.names;
        visitor["value"]  % self.value;
        visitor["name"]   % self.name;
    }
};
}

TEST_CASE("test yaml roundtrip of raw pointers into std::unordered_set", "[yaml][std][unordered_set][raw][pointer][serialize][deserialize]") {
    auto data = PtrIntoUnorderedSet{};
    for (int32_t i{0}; i < 100; ++i) {
        data.values.insert(i * 7919);
        data.names.insert("name" + std::to_string(i * 31));
    }
    for (size_t i{0}; i < 100; i += 9) {
        data.value = &*std::next(data.values.begin(), i);
        data.name  = &*std::next(data.names.begin(), i);

        auto res = fon::yaml::deserialize<PtrIntoUnorderedSet>(fon::yaml::serialize(data));
        REQUIRE(res.value != nullptr);
        REQUIRE(res.name != nullptr);
        CHECK(*res.value == *data.value);
        CHECK(*res.name == *data.name);
        CHECK(res.values.contains(*res.value));
        CHECK(&*res.values.find(*res.value) == res.value);
        CHECK(&*res.names.find(*res.name) == res.name);
    }
}

namespace {
struct TreeNode {
    int32_t value{};
    std::vector<TreeNode> children;

    static void reflect(auto& visitor, auto& self) {
        visitor["value"]    % self.value;
        visitor["children"] % self.children;
    }
};
struct Tree {
    TreeNode root;
    std::vector<TreeNode const*> selected;

    static void reflect(auto& visitor, auto& self) {
        visitor["root"]     % self.root;
        visitor["selected"] % self.selected;
    }
};
}

TEST_CASE("test yaml roundtrip of raw pointers into recursive types", "[yaml][struct][raw][pointer][serialize][deserialize]") {
    auto data = Tree{};
    data.root = TreeNode{1, {TreeNode{2, {}}, TreeNode{3, {TreeNode{4, {}}}}}};
    data.selected = {&data.root, &data.root.children[1], &data.root.children[1].children[0], &data.root.children[0]};

    auto res = fon::yaml::deserialize<Tree>(fon::yaml::serialize(data));
    REQUIRE(res.selected.size() == 4);
    CHECK(res.selected[0] == &res.root);
    CHECK(res.selected[1] == &res.root.children[1]);
    CHECK(res.selected[2] == &res.root.children[1].children[0]);
    CHECK(res.selected[3] == &res.root.children[0]);
}

namespace {
int32_t externalValue{};
struct PtrErrors {
    int32_t x{};
    int32_t* ptr{};

    static void reflect(auto& visitor, auto& self) {
        visitor["x"]   % self.x;
        visitor["ptr"] % self.ptr;
    }
};
}

TEST_CASE("test yaml serialization of pointers to outside objects throws", "[yaml][raw][pointer][serialize]") {
    auto data = PtrErrors{1, &externalValue};
    CHECK_THROWS_AS(fon::yaml::serialize(data), std::runtime_error);
}

TEST_CASE("test yaml deserialization of unknown pointer paths throws", "[yaml][raw][pointer][deserialize]") {
    CHECK_THROWS_AS(fon::yaml::deserialize<PtrErrors>(YAML::Load("{x: 1, ptr: /does/not/exist}")), std::runtime_error);
}

namespace {
int32_t defaultTarget{};
struct PtrWithDefault {
    int32_t* ptr{&defaultTarget}; // non-null default

    static void reflect(auto& visitor, auto& self) {
        visitor["ptr"] % self.ptr;
    }
};
}

TEST_CASE("test yaml deserialization of null pointers with non-null default", "[yaml][raw][pointer][deserialize]") {
    auto node = fon::yaml::serialize(PtrWithDefault{nullptr});
    CHECK(fon::yaml::deserialize<PtrWithDefault>(node).ptr == nullptr);
    CHECK(fon::yaml::deserialize<PtrWithDefault>(YAML::Load("{}"), fon::keys::lenient).ptr == &defaultTarget);
}

namespace {
struct PtrWithYamlNode {
    YAML::Node raw;
    int32_t x{};
    int32_t* ptr{};

    static void reflect(auto& visitor, auto& self) {
        visitor["raw"] % self.raw;
        visitor["x"]   % self.x;
        visitor["ptr"] % self.ptr;
    }
};
}

TEST_CASE("test yaml roundtrip of raw pointers next to YAML::Node members", "[yaml][raw][pointer][serialize][deserialize]") {
    auto data = PtrWithYamlNode{};
    data.raw["a"] = 1;
    data.x = 4;
    data.ptr = &data.x;

    auto res = fon::yaml::deserialize<PtrWithYamlNode>(fon::yaml::serialize(data));
    CHECK(res.raw["a"].as<int32_t>() == 1);
    CHECK(res.ptr == &res.x);
}

namespace {
struct SmallSelfPtr {
    int32_t a{};
    int32_t* p{};

    static void reflect(auto& visitor, auto& self) {
        visitor["a"] % self.a;
        visitor["p"] % self.p;
    }
};
}

TEST_CASE("test yaml deserialization of raw pointers into the root object", "[yaml][raw][pointer][serialize][deserialize]") {
    auto data = SmallSelfPtr{5, nullptr};
    data.p = &data.a;
    auto input = fon::yaml::serialize(data);

    // returned in registers, the pointer would dangle
    CHECK_THROWS_WITH(fon::yaml::deserialize<SmallSelfPtr>(input), Catch::Matchers::ContainsSubstring("deserialize(input, out)"));

    // loading in place keeps the pointer valid
    auto res = SmallSelfPtr{};
    fon::yaml::deserialize(input, res);
    CHECK(res.a == 5);
    CHECK(res.p == &res.a);

    // pointers to other memory are fine
    data.p = nullptr;
    CHECK(fon::yaml::deserialize<SmallSelfPtr>(fon::yaml::serialize(data)).p == nullptr);
}

namespace {
struct PtrIntoAmbiguousKeys {
    std::map<std::string, std::map<std::string, int32_t>> m;
    std::map<double, int32_t> d;
    int32_t* p1{};
    int32_t* p2{};
    int32_t* p3{};

    static void reflect(auto& visitor, auto& self) {
        visitor["m"]  % self.m;
        visitor["d"]  % self.d;
        visitor["p1"] % self.p1;
        visitor["p2"] % self.p2;
        visitor["p3"] % self.p3;
    }
};
}

TEST_CASE("test yaml roundtrip of raw pointers into maps with keys that look like paths", "[yaml][std][map][raw][pointer][serialize][deserialize]") {
    // "a/b" + "c" and "a" + "b/c" must have different paths, as must 0.1 and 0.1000001
    auto data = PtrIntoAmbiguousKeys{};
    data.m["a/b"]["c"] = 1;
    data.m["a"]["b/c"] = 2;
    data.m["~1"]["x"] = 3;
    data.m["/"]["x"] = 6; // collides with "~1" if only '/' were escaped
    data.d[0.1] = 4;
    data.d[0.1000001] = 5;
    data.p1 = &data.m["a/b"]["c"];
    data.p2 = &data.m["~1"]["x"];
    data.p3 = &data.d[0.1000001];

    auto res = fon::yaml::deserialize<PtrIntoAmbiguousKeys>(fon::yaml::serialize(data));
    CHECK(res.p1 == &res.m["a/b"]["c"]);
    CHECK(res.p2 == &res.m["~1"]["x"]);
    CHECK(res.p3 == &res.d[0.1000001]);
}

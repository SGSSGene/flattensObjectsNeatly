// SPDX-FileCopyrightText: 2024 Simon Gene Gottlieb
// SPDX-License-Identifier: CC0-1.0
#include <catch2/catch_all.hpp>
#include <fon/json.h>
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

TEST_CASE("test json serialization of raw pointers", "[json][raw][pointer][serialize]") {
    auto data = A{{10, 20, 30}};
    data.ptr = &data.xs[1];

    auto node = fon::json::serialize(data);

    REQUIRE(node.isObject());
    REQUIRE(node["ptr"].asString() == "/xs/1");
}

TEST_CASE("test json deserialization of raw pointers", "[json][raw][pointer][deserialize]") {
    Json::Value node;
    node["xs"][0] = 10;
    node["xs"][1] = 20;
    node["xs"][2] = 30;
    node["ptr"] = "/xs/1";

    auto data = fon::json::deserialize<A>(node);

    REQUIRE(data.xs == (std::vector<int32_t>{10, 20, 30}));
    REQUIRE(data.ptr == &data.xs[1]);
}

TEST_CASE("test json serialization of unique_ptr pointers", "[json][std][unique_ptr][pointer][serialize]") {
    auto data = std::make_unique<int32_t>(42);
    auto node = fon::json::serialize(data);
    REQUIRE(node.isArray());
    CHECK(node[0].asInt() == 42);
}

TEST_CASE("test json deserialization of unique_ptr pointers", "[json][std][unique_ptr][pointer][deserialize]") {
    Json::Value node;
    node[0] = 42;

    auto data = fon::json::deserialize<std::unique_ptr<int32_t>>(node);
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

TEST_CASE("test json serialization of unique_ptr pointers and raw pointers", "[json][std][unique_ptr][raw][pointer][serialize][struct]") {
    auto data = B{};
    data.uptr = std::make_unique<int32_t>(42);
    data.ptr = data.uptr.get();

    auto node = fon::json::serialize(data);

    REQUIRE(node.isObject());
    REQUIRE(node["uptr"].isArray());
    CHECK(node["uptr"][0].asInt() == 42);
    CHECK(node["ptr"].asString() == "/uptr/0");
}

TEST_CASE("test json deserialization of unique_ptr pointers and raw pointers", "[json][std][unique_ptr][raw][pointer][deserialize][struct]") {
    Json::Value node;
    node["uptr"][0] = 43;
    node["ptr"] = "/uptr/0";

    auto data = fon::json::deserialize<B>(node);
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

TEST_CASE("test json serialization of base pointers", "[json][raw][base][pointer][serialize][struct]") {
    auto data = std::make_unique<Derived>();
    data->x = 5;
    data->y = 6;
    data->self = data.get();

    auto node = fon::json::serialize(data);
    REQUIRE(node.isArray());
    REQUIRE(node[0].isObject());
    CHECK(node[0]["x"].asInt() == 5);
    CHECK(node[0]["y"].asInt() == 6);
    CHECK(node[0]["self"].asString() == "/0");
}

TEST_CASE("test json deserialization of base pointers", "[json][raw][base][pointer][deserialize][struct]") {
    Json::Value node;
    node[0]["x"] = 7;
    node[0]["y"] = 8;
    node[0]["self"] = "/0";

    auto data = fon::json::deserialize<std::unique_ptr<Derived>>(node);
    REQUIRE(data != nullptr);
    CHECK(data->x == 7);
    CHECK(data->y == 8);
    CHECK(data->self == data.get());
}

}

namespace {
struct PtrItem {
    int32_t* ptr{};

    auto operator<=>(PtrItem const&) const = default;

    static void reflect(auto& visitor, auto& self) {
        visitor["ptr"] % self.ptr;
    }
};
struct PtrInSet {
    int32_t x{};
    std::set<PtrItem> items;

    static void reflect(auto& visitor, auto& self) {
        visitor["x"]     % self.x;
        visitor["items"] % self.items;
    }
};
}

TEST_CASE("test json deserialization of raw pointers inside set elements", "[json][std][set][raw][pointer][deserialize]") {
    auto data = PtrInSet{};
    data.x = 42;
    data.items.insert(PtrItem{&data.x});

    auto node = fon::json::serialize(data);
    auto res = fon::json::deserialize<PtrInSet>(node);
    REQUIRE(res.items.size() == 1);
    REQUIRE(res.items.begin()->ptr == &res.x);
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

TEST_CASE("test json roundtrip of raw pointers into string keyed maps and pairs", "[json][std][map][pair][raw][pointer][serialize][deserialize]") {
    auto data = PtrIntoKeyed{};
    data.m = {{"a", 1}, {"b", 2}};
    data.p = {3, 4};
    data.ptrM = &data.m["b"];
    data.ptrP = &data.p.second;

    auto input = fon::json::serialize(data);
    auto res = fon::json::deserialize<PtrIntoKeyed>(input);
    REQUIRE(res.m.size() == 2);
    CHECK(res.ptrM == &res.m.at("b"));
    CHECK(res.ptrP == &res.p.second);
}

namespace {
struct JsonNullPtr {
    int32_t* ptr{};
    int32_t x{};

    static void reflect(auto& visitor, auto& self) {
        visitor["ptr"] % self.ptr;
        visitor["x"]   % self.x;
    }
};
}

TEST_CASE("test json roundtrip of null raw pointers", "[json][raw][pointer][serialize][deserialize]") {
    auto node = fon::json::serialize(JsonNullPtr{nullptr, 42});
    CHECK(node["ptr"].isNull());
    auto res = fon::json::deserialize<JsonNullPtr>(node);
    CHECK(res.ptr == nullptr);
    CHECK(res.x == 42);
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

TEST_CASE("test json roundtrip of many raw pointers", "[json][raw][pointer][serialize][deserialize]") {
    auto data = ManyPtrs{};
    size_t const n = 5000;
    data.values.resize(n);
    for (size_t i{0}; i < n; ++i) {
        data.ptrs.push_back(i % 7 == 0 ? nullptr : &data.values[n - 1 - i]);
        data.constPtrs.push_back(&data.values[(i * 13) % n]);
    }
    auto res = fon::json::deserialize<ManyPtrs>(fon::json::serialize(data));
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

TEST_CASE("test json roundtrip of raw pointers inside std::variant", "[json][std][variant][raw][pointer][serialize][deserialize]") {
    auto data = PtrInVariant{};
    data.x = 42;
    data.var = VariantPtrItem{&data.x};

    auto res = fon::json::deserialize<PtrInVariant>(fon::json::serialize(data));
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

TEST_CASE("test json roundtrip of raw pointers into std::unordered_set", "[json][std][unordered_set][raw][pointer][serialize][deserialize]") {
    auto data = PtrIntoUnorderedSet{};
    for (int32_t i{0}; i < 100; ++i) {
        data.values.insert(i * 7919);
        data.names.insert("name" + std::to_string(i * 31));
    }
    for (size_t i{0}; i < 100; i += 9) {
        data.value = &*std::next(data.values.begin(), i);
        data.name  = &*std::next(data.names.begin(), i);

        auto res = fon::json::deserialize<PtrIntoUnorderedSet>(fon::json::serialize(data));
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

TEST_CASE("test json roundtrip of raw pointers into recursive types", "[json][struct][raw][pointer][serialize][deserialize]") {
    auto data = Tree{};
    data.root = TreeNode{1, {TreeNode{2, {}}, TreeNode{3, {TreeNode{4, {}}}}}};
    data.selected = {&data.root, &data.root.children[1], &data.root.children[1].children[0], &data.root.children[0]};

    auto res = fon::json::deserialize<Tree>(fon::json::serialize(data));
    REQUIRE(res.selected.size() == 4);
    CHECK(res.selected[0] == &res.root);
    CHECK(res.selected[1] == &res.root.children[1]);
    CHECK(res.selected[2] == &res.root.children[1].children[0]);
    CHECK(res.selected[3] == &res.root.children[0]);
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

TEST_CASE("test json deserialization of null pointers with non-null default", "[json][raw][pointer][deserialize]") {
    auto data = PtrWithDefault{nullptr};
    auto json = fon::json::serialize(data);
    REQUIRE(json["ptr"].isNull());

    // explicit null loads as nullptr
    CHECK(fon::json::deserialize<PtrWithDefault>(json).ptr == nullptr);
    // a missing key keeps the default
    CHECK(fon::json::deserialize<PtrWithDefault>(Json::Value{Json::objectValue}, fon::keys::lenient).ptr == &defaultTarget);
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

TEST_CASE("test json serialization of pointers to outside objects throws", "[json][raw][pointer][serialize]") {
    auto data = PtrErrors{1, &externalValue};
    CHECK_THROWS_AS(fon::json::serialize(data), std::runtime_error);
}

TEST_CASE("test json deserialization of unknown pointer paths throws", "[json][raw][pointer][deserialize]") {
    auto json = Json::Value{};
    json["x"] = 1;
    json["ptr"] = "/does/not/exist";
    CHECK_THROWS_AS(fon::json::deserialize<PtrErrors>(json), std::runtime_error);
}

namespace {
struct PtrWithJsonValue {
    Json::Value raw;
    std::vector<Json::Value> raws;
    int32_t x{};
    int32_t* ptr{};
    Json::Value const* rawPtr{};

    static void reflect(auto& visitor, auto& self) {
        visitor["raw"]    % self.raw;
        visitor["raws"]   % self.raws;
        visitor["x"]      % self.x;
        visitor["ptr"]    % self.ptr;
        visitor["rawPtr"] % self.rawPtr;
    }
};
}

TEST_CASE("test json roundtrip of raw pointers next to Json::Value members", "[json][raw][pointer][serialize][deserialize]") {
    auto data = PtrWithJsonValue{};
    data.raw["a"] = 1;
    data.raws = {Json::Value{2}, Json::Value{"three"}};
    data.x = 4;
    data.ptr = &data.x;
    data.rawPtr = &data.raws[1];

    auto res = fon::json::deserialize<PtrWithJsonValue>(fon::json::serialize(data));
    CHECK(res.raw == data.raw);
    CHECK(res.ptr == &res.x);
    CHECK(res.rawPtr == &res.raws[1]);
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

TEST_CASE("test json deserialization of raw pointers into the root object", "[json][raw][pointer][serialize][deserialize]") {
    auto data = SmallSelfPtr{5, nullptr};
    data.p = &data.a;
    auto input = fon::json::serialize(data);

    // returned in registers, the pointer would dangle
    CHECK_THROWS_WITH(fon::json::deserialize<SmallSelfPtr>(input), Catch::Matchers::ContainsSubstring("deserialize(input, out)"));

    // loading in place keeps the pointer valid
    auto res = SmallSelfPtr{};
    fon::json::deserialize(input, res);
    CHECK(res.a == 5);
    CHECK(res.p == &res.a);

    // pointers to other memory are fine
    data.p = nullptr;
    CHECK(fon::json::deserialize<SmallSelfPtr>(fon::json::serialize(data)).p == nullptr);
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

TEST_CASE("test json roundtrip of raw pointers into maps with keys that look like paths", "[json][std][map][raw][pointer][serialize][deserialize]") {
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

    auto res = fon::json::deserialize<PtrIntoAmbiguousKeys>(fon::json::serialize(data));
    CHECK(res.p1 == &res.m["a/b"]["c"]);
    CHECK(res.p2 == &res.m["~1"]["x"]);
    CHECK(res.p3 == &res.d[0.1000001]);
}

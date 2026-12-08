// SPDX-FileCopyrightText: 2024 Simon Gene Gottlieb
// SPDX-License-Identifier: CC0-1.0
#include <catch2/catch_all.hpp>
#include <fon/binary.h>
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
}

TEST_CASE("test binary serialization of raw pointers", "[binary][raw][pointer][serialize]") {
    auto data = A{{10, 20, 30}};
    data.ptr = &data.xs[1];

    auto buffer = fon::binary::serialize(data);

    auto expected = std::vector<std::byte>{
        std::byte{0x02}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, // "xs"
        std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00},
        std::byte{'x'},  std::byte{'s'},
        std::byte{0x03}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, // xs.size()
        std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00},
        std::byte{0x0a}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, // xs[0]
        std::byte{0x14}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, // xs[1]
        std::byte{0x1e}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, // xs[2]
        std::byte{0x03}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, // "ptr"
        std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00},
        std::byte{'p'},  std::byte{'t'},  std::byte{'r'},
        std::byte{0x05}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, // ptr
        std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00},
        std::byte{'/'},  std::byte{'x'},  std::byte{'s'},  std::byte{'/'},
        std::byte{'1'}
    };
    REQUIRE(buffer == expected);
}


TEST_CASE("test binary deserialization of raw pointers", "[binary][raw][pointer][deserialize]") {
    auto input = std::vector<std::byte>{
        std::byte{0x02}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, // "xs"
        std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00},
        std::byte{'x'},  std::byte{'s'},
        std::byte{0x03}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, // xs.size()
        std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00},
        std::byte{0x0a}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, // xs[0]
        std::byte{0x14}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, // xs[1]
        std::byte{0x1e}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, // xs[2]
        std::byte{0x03}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, // "ptr"
        std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00},
        std::byte{'p'},  std::byte{'t'},  std::byte{'r'},
        std::byte{0x05}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, // ptr
        std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00},
        std::byte{'/'},  std::byte{'x'},  std::byte{'s'},  std::byte{'/'},
        std::byte{'1'}
    };

    auto data = fon::binary::deserialize<A>(input);

    REQUIRE(data.xs == (std::vector<int32_t>{10, 20, 30}));
    REQUIRE(data.ptr == &data.xs[1]);
}

TEST_CASE("test binary serialization of unique_ptr pointers", "[binary][std][unique_ptr][pointer][serialize]") {
    auto data = std::make_unique<int32_t>(42);
    auto buffer = fon::binary::serialize(data);

    auto expected = std::vector<std::byte>{
        std::byte{0x01}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, // size()
        std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00},
        std::byte{0x2a}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, // 42
    };

    REQUIRE(buffer == expected);
}

TEST_CASE("test binary deserialization of unique_ptr pointers", "[binary][std][unique_ptr][pointer][deserialize]") {
    auto input = std::vector<std::byte>{
        std::byte{0x01}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, // size()
        std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00},
        std::byte{0x2a}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, // 42
    };

    auto data = fon::binary::deserialize<std::unique_ptr<int32_t>>(input);
    REQUIRE(data);
    CHECK(*data == 42);
}

namespace {
struct B {
    std::unique_ptr<int32_t> uptr;
    int* ptr{nullptr};

    static void reflect(auto& visitor,auto& self) {
        visitor["uptr"] % self.uptr;
        visitor["ptr"]  % self.ptr;
    }
};
}

TEST_CASE("test binary serialization of unique_ptr pointers and raw pointers", "[binary][std][unique_ptr][raw][pointer][serialize][struct]") {
    auto data = B{};
    data.uptr = std::make_unique<int32_t>(42);
    data.ptr = data.uptr.get();

    auto buffer = fon::binary::serialize(data);

    auto expected = std::vector<std::byte> {
        std::byte{0x04}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, // B["uptr"]
        std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00},
        std::byte{'u'},  std::byte{'p'},  std::byte{'t'},  std::byte{'r'},
        std::byte{0x01}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, // B.uptr
        std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00},
        std::byte{0x2a}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00},
        std::byte{0x03}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, // B["ptr"]
        std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00},
        std::byte{'p'},  std::byte{'t'},  std::byte{'r'},
        std::byte{0x07}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, // B.ptr
        std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00},
        std::byte{'/'},  std::byte{'u'},  std::byte{'p'},  std::byte{'t'},
        std::byte{'r'},  std::byte{'/'},  std::byte{'0'},
    };

    REQUIRE(buffer == expected);
}

TEST_CASE("test binary deserialization of unique_ptr pointers and raw pointers", "[binary][std][unique_ptr][raw][pointer][deserialize][struct]") {
    auto input = std::vector<std::byte>{
        std::byte{0x04}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, // B["uptr"]
        std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00},
        std::byte{'u'},  std::byte{'p'},  std::byte{'t'},  std::byte{'r'},
        std::byte{0x01}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, // B.uptr
        std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00},
        std::byte{0x2b}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00},
        std::byte{0x03}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, // B["ptr"]
        std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00},
        std::byte{'p'},  std::byte{'t'},  std::byte{'r'},
        std::byte{0x07}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, // B.ptr
        std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00},
        std::byte{'/'},  std::byte{'u'},  std::byte{'p'},  std::byte{'t'},
        std::byte{'r'},  std::byte{'/'},  std::byte{'0'},
    };

    auto data = fon::binary::deserialize<B>(input);
    REQUIRE(data.uptr);
    REQUIRE(*data.uptr == 43);
    REQUIRE(data.ptr == data.uptr.get());
}

namespace {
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
}

TEST_CASE("test binary serialization of base pointers", "[binary][raw][base][pointer][serialize][struct]") {
    auto data = std::make_unique<Derived>();
    data->x = 5;
    data->y = 6;
    data->self = data.get();

    auto buffer = fon::binary::serialize(data);

    auto expected = std::vector<std::byte>{
        std::byte{0x01}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, // unique_ptr
        std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00},
        std::byte{0x01}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, // B["x"]
        std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00},
        std::byte{'x'},
        std::byte{0x05}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, // B.x
        std::byte{0x01}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, // B["y"]
        std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00},
        std::byte{'y'},
        std::byte{0x06}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, // B.y
        std::byte{0x04}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, // B["self"]
        std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00},
        std::byte{'s'},  std::byte{'e'},  std::byte{'l'},  std::byte{'f'},
        std::byte{0x02}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, // B.self
        std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00},
        std::byte{'/'},  std::byte{'0'},
    };

    REQUIRE(buffer == expected);
}

TEST_CASE("test binary deserialization of base pointers", "[binary][raw][base][pointer][deserialize][struct]") {
    auto input = std::vector<std::byte>{
        std::byte{0x01}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, // unique_ptr
        std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00},
        std::byte{0x01}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, // B["x"]
        std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00},
        std::byte{'x'},
        std::byte{0x07}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, // B.x
        std::byte{0x01}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, // B["y"]
        std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00},
        std::byte{'y'},
        std::byte{0x08}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, // B.y
        std::byte{0x04}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, // B["self"]
        std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00},
        std::byte{'s'},  std::byte{'e'},  std::byte{'l'},  std::byte{'f'},
        std::byte{0x02}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, // B.self
        std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00},
        std::byte{'/'},  std::byte{'0'},
    };

    auto data = fon::binary::deserialize<std::unique_ptr<Derived>>(input);
    REQUIRE(data != nullptr);
    CHECK(data->x == 7);
    CHECK(data->y == 8);
    CHECK(data->self == data.get());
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

TEST_CASE("test binary deserialization of raw pointers inside map values", "[binary][std][map][raw][pointer][deserialize]") {
    auto data = PtrInMap{};
    data.x = 42;
    data.items[1].ptr = &data.x;

    auto input = fon::binary::serialize(data);
    auto res = fon::binary::deserialize<PtrInMap>(input);
    REQUIRE(res.items.size() == 1);
    REQUIRE(res.items.at(1).ptr == &res.x);
}

namespace {
struct NullPtr {
    int32_t* ptr{};
    int32_t x{};

    static void reflect(auto& visitor, auto& self) {
        visitor["ptr"] % self.ptr;
        visitor["x"]   % self.x;
    }
};
}

TEST_CASE("test binary roundtrip of null raw pointers", "[binary][raw][pointer][serialize][deserialize]") {
    auto data = NullPtr{};
    data.x = 42;

    auto buffer = fon::binary::serialize(data);
    auto res = fon::binary::deserialize<NullPtr>(buffer);
    CHECK(res.ptr == nullptr);
    CHECK(res.x == 42);
}

TEST_CASE("test binary serialization of raw pointers to external objects", "[binary][raw][pointer][serialize]") {
    int32_t external{};
    auto data = NullPtr{&external, 42};

    CHECK_THROWS_AS(fon::binary::serialize(data), std::runtime_error);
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

TEST_CASE("test binary roundtrip of raw pointers into string keyed maps and pairs", "[binary][std][map][pair][raw][pointer][serialize][deserialize]") {
    auto data = PtrIntoKeyed{};
    data.m = {{"a", 1}, {"b", 2}};
    data.p = {3, 4};
    data.ptrM = &data.m["b"];
    data.ptrP = &data.p.second;

    auto input = fon::binary::serialize(data);
    auto res = fon::binary::deserialize<PtrIntoKeyed>(input);
    REQUIRE(res.m.size() == 2);
    CHECK(res.ptrM == &res.m.at("b"));
    CHECK(res.ptrP == &res.p.second);
}

TEST_CASE("test binary deserialization of raw pointers with corrupted key size", "[binary][raw][pointer][corrupted][deserialize]") {
    auto buffer = fon::binary::serialize(NullPtr{});
    // layout: key "ptr" (size + 3 bytes), key size of the pointer
    auto offset = sizeof(uint64_t) + 3;
    auto size = std::numeric_limits<uint64_t>::max() - 1; // sizes are stored as 64bit integers
    std::memcpy(&buffer[offset], &size, sizeof(size));
    CHECK_THROWS_AS(fon::binary::deserialize<NullPtr>(buffer), std::runtime_error);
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

TEST_CASE("test binary roundtrip of many raw pointers", "[binary][raw][pointer][serialize][deserialize]") {
    auto data = ManyPtrs{};
    size_t const n = 5000;
    data.values.resize(n);
    for (size_t i{0}; i < n; ++i) {
        data.ptrs.push_back(i % 7 == 0 ? nullptr : &data.values[n - 1 - i]);
        data.constPtrs.push_back(&data.values[(i * 13) % n]);
    }
    auto res = fon::binary::deserialize<ManyPtrs>(fon::binary::serialize(data));
    REQUIRE(res.ptrs.size() == n);
    REQUIRE(res.constPtrs.size() == n);
    for (size_t i{0}; i < n; ++i) {
        CHECK(res.ptrs[i] == (i % 7 == 0 ? nullptr : &res.values[n - 1 - i]));
        CHECK(res.constPtrs[i] == &res.values[(i * 13) % n]);
    }
}

TEST_CASE("test fon::filter provides const access", "[filter]") {
    auto data = std::map<std::string, std::vector<int32_t>>{{"a", {1, 2}}, {"b", {3}}};
    auto paths = std::vector<std::string>{};
    int32_t sum{};
    fon::filter<int32_t>([&](auto const& keys, auto& value) {
        static_assert(std::is_const_v<std::remove_reference_t<decltype(value)>>);
        paths.push_back(fon::detail::join_path(keys));
        sum += value;
    }, data);
    CHECK(sum == 6);
    CHECK(paths == std::vector<std::string>{"/a/0", "/a/1", "/b/0"});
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

TEST_CASE("test binary roundtrip of raw pointers inside std::variant", "[binary][std][variant][raw][pointer][serialize][deserialize]") {
    auto data = PtrInVariant{};
    data.x = 42;
    data.var = VariantPtrItem{&data.x};

    auto res = fon::binary::deserialize<PtrInVariant>(fon::binary::serialize(data));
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

TEST_CASE("test binary roundtrip of raw pointers into std::unordered_set", "[binary][std][unordered_set][raw][pointer][serialize][deserialize]") {
    auto data = PtrIntoUnorderedSet{};
    for (int32_t i{0}; i < 100; ++i) {
        data.values.insert(i * 7919);
        data.names.insert("name" + std::to_string(i * 31));
    }
    for (size_t i{0}; i < 100; i += 9) {
        data.value = &*std::next(data.values.begin(), i);
        data.name  = &*std::next(data.names.begin(), i);

        auto res = fon::binary::deserialize<PtrIntoUnorderedSet>(fon::binary::serialize(data));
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
struct HashablePoint {
    int32_t x{};
    bool operator==(HashablePoint const&) const = default;
};
struct HashablePointHash {
    auto operator()(HashablePoint const& p) const -> size_t { return std::hash<int32_t>{}(p.x); }
};
struct PtrIntoUnorderedStructSet {
    std::unordered_set<HashablePoint, HashablePointHash> points;
    HashablePoint const* point{};

    static void reflect(auto& visitor, auto& self) {
        visitor["points"] % self.points;
        visitor["point"]  % self.point;
    }
};
}

TEST_CASE("test binary rejects raw pointers into std::unordered_set without stable key", "[binary][std][unordered_set][raw][pointer][serialize]") {
    auto data = PtrIntoUnorderedStructSet{};
    data.points = {{1}, {2}, {3}};
    data.point = &*data.points.begin();
    CHECK_THROWS_AS(fon::binary::serialize(data), std::runtime_error);

    data.point = nullptr; // the set itself still round trips
    auto res = fon::binary::deserialize<PtrIntoUnorderedStructSet>(fon::binary::serialize(data));
    CHECK(res.points == data.points);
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

TEST_CASE("test binary roundtrip of raw pointers into recursive types", "[binary][struct][raw][pointer][serialize][deserialize]") {
    auto data = Tree{};
    data.root = TreeNode{1, {TreeNode{2, {}}, TreeNode{3, {TreeNode{4, {}}}}}};
    data.selected = {&data.root, &data.root.children[1], &data.root.children[1].children[0], &data.root.children[0]};

    auto res = fon::binary::deserialize<Tree>(fon::binary::serialize(data));
    REQUIRE(res.selected.size() == 4);
    CHECK(res.selected[0] == &res.root);
    CHECK(res.selected[1] == &res.root.children[1]);
    CHECK(res.selected[2] == &res.root.children[1].children[0]);
    CHECK(res.selected[3] == &res.root.children[0]);
}

namespace {
struct PtrUnknownPath {
    int32_t x{};
    int32_t* ptr{};

    static void reflect(auto& visitor, auto& self) {
        visitor["x"]   % self.x;
        visitor["ptr"] % self.ptr;
    }
};
}

TEST_CASE("test binary deserialization of unknown pointer paths throws", "[binary][raw][pointer][deserialize]") {
    auto data = PtrUnknownPath{1, nullptr};
    data.ptr = &data.x;
    auto buffer = fon::binary::serialize(data);
    // the path "/x" is stored last, change it to "/y"
    REQUIRE(buffer.back() == std::byte{'x'});
    buffer.back() = std::byte{'y'};
    CHECK_THROWS_AS(fon::binary::deserialize<PtrUnknownPath>(buffer), std::runtime_error);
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

TEST_CASE("test binary deserialization of raw pointers into the root object", "[binary][raw][pointer][serialize][deserialize]") {
    auto data = SmallSelfPtr{5, nullptr};
    data.p = &data.a;
    auto input = fon::binary::serialize(data);

    // returned in registers, the pointer would dangle
    CHECK_THROWS_WITH(fon::binary::deserialize<SmallSelfPtr>(input), Catch::Matchers::ContainsSubstring("deserialize(input, out)"));

    // loading in place keeps the pointer valid
    auto res = SmallSelfPtr{};
    fon::binary::deserialize(input, res);
    CHECK(res.a == 5);
    CHECK(res.p == &res.a);

    // pointers to other memory are fine
    data.p = nullptr;
    CHECK(fon::binary::deserialize<SmallSelfPtr>(fon::binary::serialize(data)).p == nullptr);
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

TEST_CASE("test binary roundtrip of raw pointers into maps with keys that look like paths", "[binary][std][map][raw][pointer][serialize][deserialize]") {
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

    auto res = fon::binary::deserialize<PtrIntoAmbiguousKeys>(fon::binary::serialize(data));
    CHECK(res.p1 == &res.m["a/b"]["c"]);
    CHECK(res.p2 == &res.m["~1"]["x"]);
    CHECK(res.p3 == &res.d[0.1000001]);
}

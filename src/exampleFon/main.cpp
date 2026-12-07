// SPDX-FileCopyrightText: 2024 Simon Gene Gottlieb
// SPDX-License-Identifier: CC0-1.0
#include <fon/yaml.h>
#include <fon/std/all.h>

#include <iostream>
#include <map>
#include <vector>

struct B {
    int x{5};
    static constexpr void reflect(auto& visitor, auto& self) {
        visitor["x"] % self.x;
    }
};

struct C {
    int a = 1;
    std::vector<int> b{1, 2, 3};
    std::map<int, int> c{{101, 1}, {102, 2}, {103, 3}};
    B d;
    static constexpr void reflect(auto& visitor, auto& self) {
        visitor["a"] % self.a;
        visitor["b"] % self.b;
        visitor["c"] % self.c;
        visitor["d"] % self.d;
    }
};

int main() {
    C a;
    a.a += 1000;
    for (auto& e : a.b) {
        e += 1000;
    }
    for (auto& [key, value] : a.c) {
        value += 1000;
    }
    a.d.x += 1000;

    static_assert(fon::has_struct_adapter_v<B>);

    auto node = fon::yaml::serialize(a);

    std::cout << "node: " << node << "\n";

    auto a2 = fon::yaml::deserialize<decltype(a)>(node);
    {
        auto node2 = fon::yaml::serialize(a2);
        std::cout << "node2: " << node2 << "\n";
    }
}

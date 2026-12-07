// SPDX-FileCopyrightText: 2024 Simon Gene Gottlieb
// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once

#include <utility>

namespace fon {

namespace detail {
struct FakeLambda {
    template <typename ...Args>
    void operator()(Args&&...) {}
};
}

template <typename CB>
struct Visitor {
    CB cb;

    Visitor(CB cb) : cb{std::move(cb)} {}

    template <typename V>
    void operator%(V const& v) {
        cb(*this, v);
    }
    template <typename V>
    void operator%(V& v) {
        cb(*this, v);
    }
    template <typename V>
    void operator%(V&& v) {
        cb(*this, v);
    }
};

using MockVisitor = Visitor<detail::FakeLambda>;

template <typename CB, typename T>
void visit(CB cb, T& t) {
    auto visitor = Visitor<CB>{std::move(cb)};
    visitor % t;
}

}

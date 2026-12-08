// SPDX-FileCopyrightText: 2024 Simon Gene Gottlieb
// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once

#include <chrono>
#include <cstdint>
#include <ratio>
#include <stdexcept>
#include <type_traits>

#include "../proxy.h"

namespace fon {

namespace detail {
template <typename T>
constexpr bool is_duration_v = false;
template <typename Rep, typename Period>
constexpr bool is_duration_v<std::chrono::duration<Rep, Period>> = true;

template <typename Clock>
struct clock_duration {
    using type = typename Clock::duration;
};
// the duration of a clock, void for a duration used as clock (Clock::duration would name its constructor)
template <typename Clock>
using clock_duration_t = typename std::conditional_t<is_duration_v<Clock>, std::type_identity<void>, clock_duration<Clock>>::type;
}

template <typename Clock, typename Duration>
struct proxy<std::chrono::time_point<Clock, Duration>> {
    // the unit of a clock's own duration differs between standard libraries (e.g. system_clock:
    // ns in libstdc++, us in libc++, 100ns in MSVC), time points using it are stored in nanoseconds.
    // (a duration used as clock, e.g. time_point<milliseconds>, has a fixed unit)
    static constexpr bool inNanoseconds = std::is_same_v<Duration, detail::clock_duration_t<Clock>>;
    using Nanoseconds = std::chrono::duration<int64_t, std::nano>;
    static_assert(!inNanoseconds or std::ratio_greater_equal_v<typename Duration::period, std::nano>,
                  "fon: clocks with a resolution finer than nanoseconds are not supported");

    static constexpr void reflect(auto& visitor, auto& self) {
        if constexpr (inNanoseconds) {
            int64_t val{};
            visitor % val;
            self = std::chrono::time_point<Clock, Duration>(std::chrono::floor<Duration>(Nanoseconds{val}));
        } else {
            decltype(self.time_since_epoch().count()) val{};
            visitor % val;
            self = std::chrono::time_point<Clock, Duration>(Duration(val));
        }
    }

    static constexpr void reflect(auto& visitor, auto const& self) {
        if constexpr (inNanoseconds) {
            auto t = self.time_since_epoch();
            if (t > std::chrono::floor<Duration>(Nanoseconds::max()) or t < std::chrono::ceil<Duration>(Nanoseconds::min())) {
                throw std::runtime_error("time point out of range (stored as 64bit nanoseconds, about +-292 years around the epoch)");
            }
            auto val = std::chrono::duration_cast<Nanoseconds>(t).count();
            visitor % val;
        } else {
            auto val = self.time_since_epoch().count();
            visitor % val;
        }
    }
};

template <typename Rep, typename Period>
struct proxy<std::chrono::duration<Rep, Period>> {
    static constexpr void reflect(auto& visitor, auto& self) {
        decltype(self.count()) val{};
        visitor % val;
        self = std::chrono::duration<Rep, Period>(val);
    }

    static constexpr void reflect(auto& visitor, auto const& self) {
        auto val = self.count();
        visitor % val;
    }
};

}

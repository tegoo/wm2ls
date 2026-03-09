// SPDX-FileCopyrightText: 2026 Vladimir Berlev <mail@berlev.me>
//
// SPDX-License-Identifier: MIT

#include <wm2ls/utils/TimerRegistry.hpp>

#include <chrono>
#include <functional>
#include <gmock/gmock.h>
#include <gtest/gtest.h>
#include <optional>

// IWYU pragma: no_include <memory>
// IWYU pragma: no_include <type_traits>

using namespace std::chrono_literals;

namespace {

class MockClock {
  public:
    using duration = std::chrono::milliseconds;
    using rep = duration::rep;
    using period = duration::period;
    using time_point = std::chrono::time_point<MockClock>;

    static constexpr bool is_steady = true;
    static time_point now() noexcept { return time_point(current_time); }

    static void advance(duration d) { current_time += d; }

  private:
    static duration current_time;
};

MockClock::duration MockClock::current_time{MockClock::duration::zero()};

static_assert(std::chrono::is_clock_v<MockClock>);

} // namespace

TEST(TimerRegistryTest, runShouldReturnTimeToNextTimer)
{
    auto r = wm2ls::utils::TimerRegistry<MockClock>();

    EXPECT_EQ(std::nullopt, r.run());

    r.add(1000ms, []() {});

    EXPECT_EQ(1000ms, r.run());

    r.add(1500ms, []() {});

    EXPECT_EQ(1000ms, r.run());

    r.add(100ms, []() {});

    EXPECT_EQ(100ms, r.run());

    MockClock::advance(98ms);

    EXPECT_EQ(2ms, r.run());

    MockClock::advance(2ms);

    EXPECT_EQ(900ms, r.run());

    MockClock::advance(10s);

    EXPECT_EQ(std::nullopt, r.run());
}

TEST(TimerRegistryTest, runShouldRunCallbackWhenTimerIsExpired)
{
    auto r = wm2ls::utils::TimerRegistry<MockClock>();

    auto c1 = testing::MockFunction<void()>{};
    auto c2 = testing::MockFunction<void()>{};
    r.add(100ms, c1.AsStdFunction());
    r.add(200ms, c2.AsStdFunction());

    {
        EXPECT_CALL(c1, Call()).Times(0);
        EXPECT_CALL(c2, Call()).Times(0);
        r.run();
    }

    MockClock::advance(100ms);

    {
        EXPECT_CALL(c1, Call()).Times(1);
        EXPECT_CALL(c2, Call()).Times(0);
        r.run();
    }

    MockClock::advance(50ms);

    {
        EXPECT_CALL(c1, Call()).Times(0);
        EXPECT_CALL(c2, Call()).Times(0);
        r.run();
    }

    MockClock::advance(50ms);

    {
        EXPECT_CALL(c1, Call()).Times(0);
        EXPECT_CALL(c2, Call()).Times(1);
        r.run();
    }
}

TEST(TimerRegistryTest, runShouldNotRunRemovedTimers)
{
    auto r = wm2ls::utils::TimerRegistry<MockClock>();

    auto c = testing::MockFunction<void()>{};
    auto t = r.add(100ms, c.AsStdFunction());

    MockClock::advance(100ms);

    r.remove(t);

    {
        EXPECT_CALL(c, Call()).Times(0);
        r.run();
    }
}

TEST(TimerRegistryTest, resetTimerFromWithinCallback)
{
    auto r = std::make_optional(wm2ls::utils::TimerRegistry<MockClock>());
    auto t = std::optional<wm2ls::utils::TimerRegistry<MockClock>::TimerId>();
    t = r->add(100ms, [&]() { r->remove(t.value()); });
    MockClock::advance(100ms);
    r->run();
}

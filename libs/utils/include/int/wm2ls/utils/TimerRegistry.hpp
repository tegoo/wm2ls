// SPDX-FileCopyrightText: 2026 Vladimir Berlev <mail@berlev.me>
//
// SPDX-License-Identifier: MIT

#ifndef WM2LS_UTILS_TIMERREGISTRY_HPP
#define WM2LS_UTILS_TIMERREGISTRY_HPP

#include <chrono>
#include <cstdint>
#include <functional>
#include <map>
#include <memory>
#include <optional>
#include <utility>

namespace wm2ls::utils {

template <typename Clock> class TimerRegistry {
  public:
    using TimerId = std::pair<std::chrono::time_point<Clock>, uint64_t>;

    TimerRegistry() = default;
    ~TimerRegistry() = default;

    TimerRegistry(const TimerRegistry &) = delete;
    TimerRegistry &operator=(const TimerRegistry &) = delete;

    TimerRegistry(TimerRegistry &&) = default;
    TimerRegistry &operator=(TimerRegistry &&) = default;

    auto add(std::chrono::milliseconds timeout, std::function<void()> callback) -> TimerId;
    auto remove(TimerId id) -> void;
    auto run() -> std::optional<std::chrono::milliseconds>;

  private:
    uint64_t counter;
    std::shared_ptr<std::map<TimerId, std::function<void()>>> timers =
        std::make_shared<std::map<TimerId, std::function<void()>>>();
};

template <typename Clock>
auto TimerRegistry<Clock>::add(std::chrono::milliseconds timeout,
                               std::function<void()> callback) -> TimerId
{
    const auto id = std::make_pair(Clock::now() + timeout, counter++);
    timers->emplace(id, std::move(callback));
    return id;
}

template <typename Clock> auto TimerRegistry<Clock>::remove(TimerId id) -> void
{
    timers->erase(id);
}

template <typename Clock>
auto TimerRegistry<Clock>::run() -> std::optional<std::chrono::milliseconds>
{
    while (true) {
        if (timers->empty()) {
            return std::nullopt;
        }

        const auto next_timer_id = timers->begin()->first;
        const auto next_timer_callback = timers->begin()->second;

        const auto expires_in = std::chrono::duration_cast<std::chrono::milliseconds>(
            next_timer_id.first - Clock::now());

        if (expires_in.count() > 0) {
            return std::make_optional(expires_in);
        }

        next_timer_callback();
        timers->erase(next_timer_id);
    }
}

} // namespace wm2ls::utils

#endif // WM2LS_UTILS_TIMERREGISTRY_HPP

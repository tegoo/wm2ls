// SPDX-FileCopyrightText: 2026 Vladimir Berlev <mail@berlev.me>
//
// SPDX-License-Identifier: MIT

#ifndef WM2LS_UTILS_EVENTLOOP_HPP
#define WM2LS_UTILS_EVENTLOOP_HPP

#include <chrono>
#include <cstdint>
#include <functional>
#include <memory>
#include <utility>

namespace wm2ls::utils {

using TimerId = std::pair<std::chrono::time_point<std::chrono::steady_clock>, uint64_t>;

class EventLoop {
  public:
    virtual ~EventLoop() = default;

    virtual auto run() -> void = 0;
    virtual auto stop() -> void = 0;

    virtual auto add(int fd, std::function<void()> callback) -> void = 0;
    virtual auto add(std::chrono::milliseconds timeout,
                     std::function<void()> callback) -> TimerId = 0;
    virtual auto add(std::function<void(int)> signal_handler) -> void = 0;
    virtual auto remove(TimerId timer_id) -> void = 0;
};

auto createEventLoop() -> std::unique_ptr<EventLoop>;

} // namespace wm2ls::utils

#endif // WM2LS_UTILS_EVENTLOOP_HPP

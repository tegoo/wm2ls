// SPDX-FileCopyrightText: 2026 Vladimir Berlev <mail@berlev.me>
//
// SPDX-License-Identifier: MIT

#include <wm2ls/utils/EventLoop.hpp>
#include <wm2ls/utils/NonBlockingPipe.hpp>
#include <wm2ls/utils/TimerRegistry.hpp>

#include <cerrno>
#include <chrono>
#include <csignal>
#include <functional>
#include <initializer_list>
#include <map>
#include <memory>
#include <optional>
#include <stdexcept>
#include <system_error>
#include <utility>
#include <vector>

extern "C" {
#include <poll.h>
#include <unistd.h>
}

// IWYU pragma: no_include <algorithm>

namespace {

volatile sig_atomic_t sig_write_fd = -1;

void signalHandler(const int signum)
{
    if (sig_write_fd == -1 || signum <= 0 || signum > 255) {
        return;
    }
    const unsigned char data = static_cast<unsigned char>(signum);
    write(sig_write_fd, &data, 1);
}

auto installSignalHandler(int write_fd) -> void
{
    sig_write_fd = write_fd;
    struct ::sigaction sa {};
    sa.sa_handler = &signalHandler;
    for (auto s : {SIGINT, SIGTERM, SIGQUIT}) {
        if (-1 == ::sigaction(s, &sa, NULL)) {
            throw std::system_error(errno, std::system_category());
        }
    }
}

auto uninstallSignalHandler() -> void { sig_write_fd = -1; }

auto hasEvent(const unsigned int revents, unsigned int expected) -> bool
{
    if (revents == 0) {
        return false;
    }
    if (((revents & expected) != 0) && ((revents & ~expected) == 0)) {
        return true;
    }
    throw std::runtime_error("unexpected event in revents");
}

class EventLoop final : public wm2ls::utils::EventLoop {
  public:
    EventLoop()
        : signal_handler([&](int signal) {
              if (signal == SIGTERM || signal == SIGINT || signal == SIGQUIT) {
                  this->stop();
              }
          })
    {
        add(sigpipe.getReadFd(), [this]() { this->handleSignal(); });
        installSignalHandler(sigpipe.getWriteFd());
    }

    ~EventLoop() { uninstallSignalHandler(); }

    auto add(int fd, std::function<void()> callback) -> void override
    {
        events.emplace(fd, std::move(callback));
    }

    auto run() -> void override
    {
        while (is_running) {
            auto fds = std::vector<struct pollfd>{};

            for (const auto &event : events) {
                fds.emplace_back(pollfd{.fd = event.first, .events = POLLIN, .revents = 0});
            }

            const auto time_to_next_timer = timer_registry.run();

            const auto r = poll(fds.data(), static_cast<nfds_t>(fds.size()),
                                time_to_next_timer ? time_to_next_timer->count() : -1);

            if (r < 0 && errno != EINTR) {
                throw std::system_error(errno, std::system_category());
            }

            for (const auto &fd : fds) {
                if (hasEvent(fd.revents, POLLIN)) {
                    events[fd.fd]();
                }
            }
        }
    }

    auto stop() -> void override { is_running = false; }

    auto add(std::chrono::milliseconds timeout,
             std::function<void()> callback) -> wm2ls::utils::TimerId override
    {
        return timer_registry.add(timeout, std::move(callback));
    }

    auto add(std::function<void(int)> signal_handler) -> void override
    {
        this->signal_handler = std::move(signal_handler);
    }

    auto remove(wm2ls::utils::TimerId timer_id) -> void override
    {
        timer_registry.remove(timer_id);
    }

  private:
    auto handleSignal() -> void
    {
        unsigned char s;
        if (1 != ::read(sigpipe.getReadFd(), &s, 1)) {
            throw std::runtime_error("failed to read signum");
        }
        signal_handler(s);
    }

    bool is_running{true};
    std::vector<std::function<void()>> callbacks;
    std::map<int, std::function<void()>> events;
    std::function<void(int)> signal_handler;
    wm2ls::utils::NonBlockingPipe sigpipe;
    wm2ls::utils::TimerRegistry<std::chrono::steady_clock> timer_registry;
};

} // namespace

namespace wm2ls::utils {

auto createEventLoop() -> std::unique_ptr<EventLoop> { return std::make_unique<::EventLoop>(); }

} // namespace wm2ls::utils

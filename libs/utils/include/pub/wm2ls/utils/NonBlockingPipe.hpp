// SPDX-FileCopyrightText: 2026 Vladimir Berlev <mail@berlev.me>
//
// SPDX-License-Identifier: MIT

#ifndef WM2LS_UTILS_NONBLOCKINGPIPE_HPP
#define WM2LS_UTILS_NONBLOCKINGPIPE_HPP

#include <array>

namespace wm2ls::utils {

class NonBlockingPipe final {
  public:
    NonBlockingPipe();
    ~NonBlockingPipe();

    NonBlockingPipe(const NonBlockingPipe &) = delete;
    NonBlockingPipe &operator=(const NonBlockingPipe &) = delete;
    NonBlockingPipe(NonBlockingPipe &&) = delete;
    NonBlockingPipe &operator=(NonBlockingPipe &&) = delete;

    auto getReadFd() const -> int;
    auto getWriteFd() const -> int;

  private:
    std::array<int, 2> fds;
};

} // namespace wm2ls::utils

#endif // WM2LS_UTILS_NONBLOCKINGPIPE_HPP

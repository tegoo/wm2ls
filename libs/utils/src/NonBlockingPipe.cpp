// SPDX-FileCopyrightText: 2026 Vladimir Berlev <mail@berlev.me>
//
// SPDX-License-Identifier: MIT

#include <wm2ls/utils/NonBlockingPipe.hpp>

#include <system_error>

extern "C" {
#include <errno.h>
#include <fcntl.h>
#include <unistd.h>
}

namespace wm2ls::utils {

NonBlockingPipe::NonBlockingPipe()
{
    if (0 != pipe2(fds.data(), O_NONBLOCK)) {
        throw std::system_error(errno, std::generic_category());
    }
}

NonBlockingPipe::~NonBlockingPipe()
{
    ::close(fds[0]);
    ::close(fds[1]);
}

auto NonBlockingPipe::getReadFd() const -> int { return fds[0]; }
auto NonBlockingPipe::getWriteFd() const -> int { return fds[1]; }

} // namespace wm2ls::utils

# SPDX-FileCopyrightText: 2026 Vladimir Berlev <mail@berlev.me>
#
# SPDX-License-Identifier: MIT

wm2ls_add_library(wm2ls-utils
    PUB_HEADERS
        wm2ls/utils/NonBlockingPipe.hpp
        wm2ls/utils/EventLoop.hpp
    INT_HEADERS
        wm2ls/utils/TimerRegistry.hpp
    SOURCES
        NonBlockingPipe.cpp
        EventLoop.cpp
    TEST_SOURCES
        TimerRegistryTest.cpp
)

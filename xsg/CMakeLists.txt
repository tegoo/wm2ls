# SPDX-FileCopyrightText: 2026 Vladimir Berlev <mail@berlev.me>
#
# SPDX-License-Identifier: MIT

wm2ls_add_executable(wm2ls-xsg
    HEADERS
        wm2ls/xsg/App.hpp
        wm2ls/xsg/AutoresetFsm.hpp
        wm2ls/xsg/CliArgs.hpp
    SOURCES
        main.cpp
        App.cpp
        AutoresetFsm.cpp
        CliArgs.cpp
    TEST_SOURCES
        AutoresetFsmTest.cpp
        CliArgsTest.cpp
    DEPS
        wm2ls-utils
        wm2ls-xclient
)
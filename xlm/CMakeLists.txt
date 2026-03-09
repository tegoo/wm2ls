# SPDX-FileCopyrightText: 2026 Vladimir Berlev <mail@berlev.me>
#
# SPDX-License-Identifier: MIT

wm2ls_add_executable(wm2ls-xlm
    SOURCES
        main.cpp
    DEPS
        wm2ls-utils
        wm2ls-xclient
)
# SPDX-FileCopyrightText: 2026 Vladimir Berlev <mail@berlev.me>
#
# SPDX-License-Identifier: MIT

find_package(X11 REQUIRED)

wm2ls_add_library(wm2ls-xclient
    PUB_HEADERS
        wm2ls/xclient/XClient.hpp
    SOURCES
        XClient.cpp
    PUB_DEPS
        X11::xcb
        X11::xcb_xfixes
        X11::xcb_xkb
    INT_DEPS
        wm2ls-utils
)
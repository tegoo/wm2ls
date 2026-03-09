# SPDX-FileCopyrightText: 2026 Vladimir Berlev <mail@berlev.me>
#
# SPDX-License-Identifier: MIT

FROM ubuntu:24.04

RUN apt-get --yes update && \
    apt-get --yes install \
        clang-format \
        clang-tidy \
        clangd \
        cmake \
        g++ \
        git \
        iwyu \
        lcov \
        libgmock-dev \
        libgtest-dev \
        libx11-dev \
        libxcb-xfixes0-dev \
        libxcb-xkb-dev \
        libxcb1-dev \
        ninja-build \
        pipx \
        python3-pytest \
        python3-pytest-asyncio \
        python3-pytest-repeat \
        python3-pytest-timeout \
        xsel \
        xvfb

USER ubuntu

RUN pipx install reuse

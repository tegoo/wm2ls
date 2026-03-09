# SPDX-FileCopyrightText: 2026 Vladimir Berlev <mail@berlev.me>
#
# SPDX-License-Identifier: MIT

find_program(RUN_CLANG_TIDY NAMES run-clang-tidy)

add_custom_target(clang-tidy "${RUN_CLANG_TIDY}" p "${CMAKE_BINARY_DIR}" -quiet)

# SPDX-FileCopyrightText: 2026 Vladimir Berlev <mail@berlev.me>
#
# SPDX-License-Identifier: MIT

find_program(REUSE NAMES reuse)

add_custom_target(reuse-lint
    "${REUSE}" --root "${CMAKE_SOURCE_DIR}" lint
)

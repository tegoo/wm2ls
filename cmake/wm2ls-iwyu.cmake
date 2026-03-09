# SPDX-FileCopyrightText: 2026 Vladimir Berlev <mail@berlev.me>
#
# SPDX-License-Identifier: MIT

find_program(IWYU_TOOL NAMES iwyu_tool)

add_custom_target(iwyu
    "${IWYU_TOOL}" -p "${CMAKE_BINARY_DIR}" -v --
    -Xiwyu --error
    -Xiwyu --mapping_file="${CMAKE_CURRENT_SOURCE_DIR}/.iwyu.imp"
)

# SPDX-FileCopyrightText: 2026 Vladimir Berlev <mail@berlev.me>
#
# SPDX-License-Identifier: MIT

find_package(Python REQUIRED)

add_test(
    NAME it_test
    COMMAND
        ${Python_EXECUTABLE}
            -m pytest
            -v
            -s
            "${CMAKE_CURRENT_SOURCE_DIR}"
            --cmake_build_dir=${CMAKE_BINARY_DIR}
)

set_tests_properties(it_test
    PROPERTIES
        ENVIRONMENT "PYTHONDONTWRITEBYTECODE=1"
)
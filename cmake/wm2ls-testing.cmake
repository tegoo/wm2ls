# SPDX-FileCopyrightText: 2026 Vladimir Berlev <mail@berlev.me>
#
# SPDX-License-Identifier: MIT

find_package(GTest REQUIRED)

include(CTest)
include(GoogleTest)

if("${CMAKE_C_COMPILER_ID}" STREQUAL "GNU")
    add_compile_options(--coverage)
    add_link_options(--coverage)

    add_custom_target(wm2ls-lcov-zero
        COMMAND lcov
            --directory "${CMAKE_BINARY_DIR}" --zerocounters
    )

    add_custom_target(wm2ls-lcov-capture
        COMMAND lcov
            --directory "${CMAKE_BINARY_DIR}"
            --capture
            --rc lcov_branch_coverage=1
            --output-file "${CMAKE_BINARY_DIR}/coverage-all.info"
            --ignore-errors mismatch
        COMMAND lcov
            --extract "${CMAKE_BINARY_DIR}/coverage-all.info" "${CMAKE_SOURCE_DIR}/*"
            --output-file "${CMAKE_BINARY_DIR}/coverage-all-project.info"
            --ignore-errors unused
        COMMAND lcov
            --remove "${CMAKE_BINARY_DIR}/coverage-all-project.info" "*/test/*"
            --output-file "${CMAKE_BINARY_DIR}/coverage.info"
            --ignore-errors unused
    )

    add_custom_target(wm2ls-lcov-summary
        COMMAND lcov
            --summary "${CMAKE_BINARY_DIR}/coverage.info"
    )

    add_custom_target(wm2ls-lcov-genhtml
        COMMAND genhtml
            --output-directory "${CMAKE_BINARY_DIR}/coverage-html"
            --flat
            "${CMAKE_BINARY_DIR}/coverage.info"
    )
endif()

enable_testing()
# SPDX-FileCopyrightText: 2026 Vladimir Berlev <mail@berlev.me>
#
# SPDX-License-Identifier: MIT

cmake_minimum_required(VERSION 3.28)

project(wm2ls LANGUAGES CXX C)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_C_STANDARD 11)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

option(WM2LS_BUILD_TESTING "Build and run tests" OFF)
option(WM2LS_BUILD_SCA "Run static code analysis" OFF)
option(WM2LS_BUILD_STRICT "Add strict compilation options" OFF)

include(cmake/wm2ls-target.cmake)

if (WM2LS_BUILD_STRICT)
    set(CMAKE_COMPILE_WARNING_AS_ERROR ON)
    if("${CMAKE_C_COMPILER_ID}" STREQUAL "GNU")
        add_compile_options(-Wall -Wextra -Wpedantic)
    endif()
endif()

if (WM2LS_BUILD_TESTING)
    include(cmake/wm2ls-testing.cmake)
    add_subdirectory(it_test)
endif()

if (WM2LS_BUILD_SCA)
    include(cmake/wm2ls-check-include-guard.cmake)
    include(cmake/wm2ls-clang-tidy.cmake)
    include(cmake/wm2ls-format.cmake)
    include(cmake/wm2ls-iwyu.cmake)
    include(cmake/wm2ls-reuse.cmake)
endif()

add_subdirectory(libs/utils)
add_subdirectory(libs/xclient)
add_subdirectory(xsg)
add_subdirectory(xlm)
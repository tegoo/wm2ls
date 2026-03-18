# SPDX-FileCopyrightText: 2026 Vladimir Berlev <mail@berlev.me>
#
# SPDX-License-Identifier: MIT

function(wm2ls_add_library NAME)
    set(multiValueArgs
        PUB_HEADERS
        INT_HEADERS
        SOURCES
        TEST_HEADERS
        TEST_SOURCES
        PUB_DEPS
        INT_DEPS
    )

    cmake_parse_arguments(PARSE_ARGV 1 ARG
        "" # options
        "" # one-value args
        "${multiValueArgs}"
    )

    if (WM2LS_BUILD_SCA)
        wm2ls_check_include_guard("include/pub/" ${ARG_PUB_HEADERS})
        wm2ls_check_include_guard("include/int/" ${ARG_INT_HEADERS})
    endif()

    list(TRANSFORM ARG_PUB_HEADERS PREPEND "include/pub/")
    list(TRANSFORM ARG_INT_HEADERS PREPEND "include/int/")
    list(TRANSFORM ARG_SOURCES PREPEND "src/")
    list(TRANSFORM ARG_TEST_HEADERS PREPEND "include/test/")
    list(TRANSFORM ARG_TEST_SOURCES PREPEND "test/")

    if (WM2LS_BUILD_SCA)
        wm2ls_format(
            ${ARG_PUB_HEADERS}
            ${ARG_INT_HEADERS}
            ${ARG_SOURCES}
            ${ARG_TEST_HEADERS}
            ${ARG_TEST_SOURCES}
        )
    endif()

    add_library(${NAME} STATIC
        ${ARG_PUB_HEADERS}
        ${ARG_INT_HEADERS}
        ${ARG_SOURCES}
    )
    target_link_libraries(${NAME}
        PUBLIC ${ARG_PUB_DEPS}
        PRIVATE ${ARG_INT_DEPS}
    )
    target_include_directories(${NAME}
        PUBLIC include/pub
        PRIVATE include/int
    )

    # --- Add test binary ---
    if (ARG_TEST_SOURCES AND WM2LS_BUILD_TESTING)
        add_executable(${NAME}-test
            ${ARG_TEST_HEADERS}
            ${ARG_TEST_SOURCES}
            ${ARG_PUB_HEADERS}
            ${ARG_INT_HEADERS}
            ${ARG_SOURCES}
        )
        target_link_libraries(${NAME}-test
            ${INT_DEPS}
            ${PUB_DEPS}
            GTest::gtest_main
            GTest::gmock
        )
        target_include_directories(${NAME}-test
            PRIVATE
                include/int/
                include/pub/
                include/test/
        )
        gtest_discover_tests(${NAME}-test)
    endif()
endfunction()

function(wm2ls_add_executable NAME)
    cmake_parse_arguments(PARSE_ARGV 1 ARG
        "" # options
        "" # one-value args
        "HEADERS;SOURCES;TEST_HEADERS;TEST_SOURCES;DEPS;" # multi-value args
    )

    if (WM2LS_BUILD_SCA)
        wm2ls_check_include_guard("include/int/" ${ARG_HEADERS})
        wm2ls_check_include_guard("include/test/" ${ARG_TEST_HEADERS})
    endif()

    list(TRANSFORM ARG_HEADERS PREPEND "include/int/")
    list(TRANSFORM ARG_SOURCES PREPEND "src/")
    list(TRANSFORM ARG_TEST_HEADERS PREPEND "include/test/")
    list(TRANSFORM ARG_TEST_SOURCES PREPEND "test/")

    if (WM2LS_BUILD_SCA)
        wm2ls_format(
            ${ARG_HEADERS}
            ${ARG_SOURCES}
            ${ARG_TEST_HEADERS}
            ${ARG_TEST_SOURCES}
        )
    endif()

    add_executable(${NAME}
        ${ARG_HEADERS}
        ${ARG_SOURCES}
    )
    target_include_directories(${NAME}
        PRIVATE
            include/int
    )
    target_link_libraries(${NAME}
        ${ARG_DEPS}
    )

    if (ARG_TEST_SOURCES AND WM2LS_BUILD_TESTING)
        list(REMOVE_ITEM ARG_SOURCES src/main.cpp)
        add_executable(${NAME}-test
            ${ARG_TEST_HEADERS}
            ${ARG_TEST_SOURCES}
            ${ARG_HEADERS}
            ${ARG_SOURCES}
        )
        target_link_libraries(${NAME}-test
            ${ARG_DEPS}
            GTest::gtest_main
            GTest::gmock
        )
        target_include_directories(${NAME}-test
            PRIVATE
                include/int/
                include/test/
        )
        gtest_discover_tests(${NAME}-test)
    endif()

    install(TARGETS ${NAME})
endfunction()

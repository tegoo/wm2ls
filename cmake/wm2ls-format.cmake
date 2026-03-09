# SPDX-FileCopyrightText: 2026 Vladimir Berlev <mail@berlev.me>
#
# SPDX-License-Identifier: MIT

find_program(CLANG_FORMAT NAMES clang-format)
find_program(DIFF NAMES diff)

set(CFG "${CMAKE_SOURCE_DIR}/.clang-format")

add_custom_target(check-format)
add_custom_target(format)

function(wm2ls_format)
    foreach(S ${ARGN})
        file(REAL_PATH "${S}" S)

        # S_ID
        cmake_path(RELATIVE_PATH S
            BASE_DIRECTORY "${CMAKE_SOURCE_DIR}" 
            OUTPUT_VARIABLE S_REL
        )
        string(MAKE_C_IDENTIFIER "${S_REL}" S_ID)

        # S_TMP
        set(S_TMP "${CMAKE_BINARY_DIR}/format/${S_REL}")

        add_custom_target(check-format-${S_ID}
            COMMAND ${CMAKE_COMMAND} -E copy "${S}" "${S_TMP}"
            COMMAND ${CLANG_FORMAT} -i "--style=file:${CFG}" "${S_TMP}"
            COMMAND ${DIFF} --color -p "${S}" "${S_TMP}"
        )

        add_custom_target(format-${S_ID}
            COMMAND ${CLANG_FORMAT} -i "--style=file:${CFG}" "${S}"
        )

        add_dependencies(check-format check-format-${S_ID})
        add_dependencies(format format-${S_ID})
    endforeach()
endfunction()

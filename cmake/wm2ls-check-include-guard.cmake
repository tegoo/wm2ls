# SPDX-FileCopyrightText: 2026 Vladimir Berlev <mail@berlev.me>
#
# SPDX-License-Identifier: MIT

add_custom_target(check-include-guard)

function(wm2ls_check_include_guard ARG_BASE_PATH)
    foreach(H ${ARGN})
        file(REAL_PATH "${ARG_BASE_PATH}/${H}" H_ABS)

        # H_MACRO
        string(MAKE_C_IDENTIFIER "${H}" H_MACRO)
        string(TOUPPER "${H_MACRO}" H_MACRO)

        # H_ID
        cmake_path(RELATIVE_PATH H_ABS
            BASE_DIRECTORY "${CMAKE_SOURCE_DIR}"
            OUTPUT_VARIABLE H_REL
        )
        string(MAKE_C_IDENTIFIER "${H_REL}" H_ID)

        add_custom_target(check-include-guard-${H_ID}
            COMMAND grep -q "^#ifndef ${H_MACRO}$" "${H_ABS}"
            COMMAND grep -q "^#define ${H_MACRO}$" "${H_ABS}"
            COMMAND grep -q "^#endif // ${H_MACRO}$" "${H_ABS}"
            VERBATIM
        )

        add_dependencies(check-include-guard check-include-guard-${H_ID})
    endforeach()
endfunction()

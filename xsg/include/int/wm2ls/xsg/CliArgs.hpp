// SPDX-FileCopyrightText: 2026 Vladimir Berlev <mail@berlev.me>
//
// SPDX-License-Identifier: MIT

#ifndef WM2LS_XSG_CLIARGS_HPP
#define WM2LS_XSG_CLIARGS_HPP

namespace wm2ls::xsg {

constexpr auto DefaultAutoresetTimeoutS = 25;

constexpr auto Usage = "Usage: wm2ls-xsg [OPTION]...\n"
                       "Monitor and reset selections (PRIMARY, CLIPBOARD, SECONDARY) "
                       "ownership.\n\n"
                       "Options: \n"
                       "  -t <s> autoreset timeout\n"
                       "  -r     reset selections\n"
                       "  -h     display this help and exit\n";

struct CliArgs {

    CliArgs(int argc, char *const *argv);

    enum Command {
        AUTORESET,
        RESET,
        HELP,
    };

    Command command = HELP;
    bool enable_verbose;
    int autoreset_timeout_s = DefaultAutoresetTimeoutS;
};

} // namespace wm2ls::xsg

#endif // WM2LS_XSG_CLIARGS_HPP

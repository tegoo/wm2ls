// SPDX-FileCopyrightText: 2026 Vladimir Berlev <mail@berlev.me>
//
// SPDX-License-Identifier: MIT

#include <wm2ls/xsg/CliArgs.hpp>

#include <stdexcept>
#include <string>

extern "C" {
#include <unistd.h>
}

namespace wm2ls::xsg {

CliArgs::CliArgs(int argc, char *const *argv)
{
    bool help = false;
    bool reset = false;

    optind = 1;

    for (;;) {
        int opt = getopt(argc, argv, "t:rh");

        if (opt == -1) {
            break;
        }

        switch (opt) {
        case 't':
            try {
                autoreset_timeout_s = std::stoi(optarg);
            } catch (const std::invalid_argument &) {
                throw std::runtime_error("invalid -t argument");
            }
            break;
        case 'r':
            reset = true;
            break;
        case 'h':
            help = true;
            break;
        default:
            throw std::runtime_error("unknown option");
        }
    }

    if (autoreset_timeout_s <= 0) {
        throw std::runtime_error("-t argument should be greater then 0");
    }

    if (help) {
        command = CliArgs::Command::HELP;
    } else if (reset) {
        command = CliArgs::Command::RESET;
    } else {
        command = CliArgs::Command::AUTORESET;
    }
}

} // namespace wm2ls::xsg

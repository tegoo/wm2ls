// SPDX-FileCopyrightText: 2026 Vladimir Berlev <mail@berlev.me>
//
// SPDX-License-Identifier: MIT

#include <wm2ls/xclient/XClient.hpp>
#include <wm2ls/xsg/App.hpp>
#include <wm2ls/xsg/CliArgs.hpp>

#include <iostream>
#include <memory>
#include <stdexcept>

int main(int argc, char **argv)
try {
    const auto cli_args = wm2ls::xsg::CliArgs(argc, argv);

    if (cli_args.command == wm2ls::xsg::CliArgs::HELP) {
        std::cout << wm2ls::xsg::Usage;
    } else {
        const auto app = wm2ls::xsg::createApp(wm2ls::xsg::createXClient());
        if (cli_args.command == wm2ls::xsg::CliArgs::AUTORESET) {
            app->autoreset(cli_args.autoreset_timeout_s);
        } else if (cli_args.command == wm2ls::xsg::CliArgs::RESET) {
            app->reset();
        }
    }

    return 0;

} catch (const std::runtime_error &e) {
    std::cerr << e.what() << std::endl;
    return 1;
}

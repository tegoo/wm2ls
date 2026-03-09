// SPDX-FileCopyrightText: 2026 Vladimir Berlev <mail@berlev.me>
//
// SPDX-License-Identifier: MIT

#include <wm2ls/utils/EventLoop.hpp>
#include <wm2ls/xclient/XClient.hpp>

#include <csignal>
#include <functional>
#include <iostream>
#include <memory>
#include <stdexcept>
#include <string>

int main(int, char **)
try {
    auto eloop = wm2ls::utils::createEventLoop();

    eloop->add([&](int signal) {
        if (signal == SIGTERM || signal == SIGINT || signal == SIGQUIT) {
            eloop->stop();
        }
    });

    auto xclient = wm2ls::xsg::createXClient();

    xclient->useXkbExtension();
    xclient->selectXkbEvents();

    std::string printed = "";
    const auto print = [&printed, &xclient]() {
        const auto line = xclient->getXkbGroupName(xclient->getCurrentXkbGroup());
        if (line != printed) {
            printed = line;
            std::cout << line << std::endl;
        }
    };

    eloop->add(xclient->getFd(), [&xclient, &print]() {
        xclient->pollForEvent();
        print();
    });

    print();
    eloop->run();

    return 0;
} catch (const std::runtime_error &e) {
    std::cerr << e.what() << std::endl;
    return 1;
}

// SPDX-FileCopyrightText: 2026 Vladimir Berlev <mail@berlev.me>
//
// SPDX-License-Identifier: MIT

#include <wm2ls/utils/EventLoop.hpp>
#include <wm2ls/xclient/XClient.hpp>
#include <wm2ls/xsg/App.hpp>
#include <wm2ls/xsg/AutoresetFsm.hpp>

#include <chrono>
#include <csignal>
#include <functional>
#include <iostream>
#include <memory>
#include <optional>
#include <string>
#include <utility>

// IWYU pragma: no_include <vector>

using namespace std::chrono_literals;

extern "C" {
#include <xcb/xproto.h>
}

namespace {

class App : public wm2ls::xsg::App {
  public:
    App(std::unique_ptr<wm2ls::xsg::XClient> xclient)
        : xclient{std::move(xclient)},
          atom_primary{this->xclient->findAtom("PRIMARY")},
          atom_secondary{this->xclient->findAtom("SECONDARY")},
          atom_clipboard{this->xclient->findAtom("CLIPBOARD")}
    {
        // Client must negotiate the version of XFIXES extension
        this->xclient->requestXfixesVersion();
    }

    auto reset() const -> void override
    {
        xclient->resetSelectionOwner(atom_primary);
        xclient->resetSelectionOwner(atom_clipboard);
        xclient->resetSelectionOwner(atom_secondary);
    }

    auto isClean() const -> bool
    {
        return xclient->getSelectionOwner(atom_primary) == XCB_WINDOW_NONE &&
               xclient->getSelectionOwner(atom_clipboard) == XCB_WINDOW_NONE &&
               xclient->getSelectionOwner(atom_secondary) == XCB_WINDOW_NONE;
    }

    auto autoreset(int timeout_s) const -> void override
    {
        subscribeSelectionsOwnerChangeEvents();

        auto eloop = wm2ls::utils::createEventLoop();

        auto lastPrinted = std::optional<std::string>();
        auto print = [&](std::string line) {
            if (!lastPrinted || lastPrinted != line) {
                lastPrinted = line;
                std::cout << line << std::endl;
            }
        };

        auto timer = std::optional<wm2ls::utils::TimerId>();
        auto scheduleTick = [&](wm2ls::xsg::AutoresetFsm &m) {
            if (timer) {
                eloop->remove(*timer);
            }
            timer = eloop->add(std::chrono::seconds(1),
                               [&]() { m.handleEvent(wm2ls::xsg::AutoresetFsm::Event::Tick); });
        };

        auto onCommands = [&](wm2ls::xsg::AutoresetFsm &m) {
            for (const auto c : m.getCommands()) {
                switch (c) {
                case wm2ls::xsg::AutoresetFsm::Command::Reset:
                    reset();
                    break;
                case wm2ls::xsg::AutoresetFsm::Command::ScheduleTick:
                    scheduleTick(m);
                    break;
                case wm2ls::xsg::AutoresetFsm::Command::Exit:
                    eloop->stop();
                    break;
                }
            }
            print(m.printState());
        };

        auto afsm = wm2ls::xsg::AutoresetFsm(timeout_s, onCommands);

        eloop->add(xclient->getFd(), [&]() {
            xclient->pollForEvent();

            if (isClean()) {
                afsm.handleEvent(wm2ls::xsg::AutoresetFsm::Event::EmptySelection);
            } else {
                afsm.handleEvent(wm2ls::xsg::AutoresetFsm::Event::NewSelection);
            }
        });

        eloop->add([&](int signal) {
            if (signal == SIGTERM || signal == SIGINT || signal == SIGQUIT) {
                afsm.handleEvent(wm2ls::xsg::AutoresetFsm::Event::Stop);
            }
        });

        eloop->run();
    }

  private:
    auto subscribeSelectionsOwnerChangeEvents() const -> void
    {
        for (const auto root : xclient->getScreensRootWindows()) {
            xclient->selectSelectionInput(root, atom_primary);
            xclient->selectSelectionInput(root, atom_secondary);
            xclient->selectSelectionInput(root, atom_clipboard);
        }
    }

    const std::unique_ptr<wm2ls::xsg::XClient> xclient;
    const xcb_atom_t atom_primary;
    const xcb_atom_t atom_secondary;
    const xcb_atom_t atom_clipboard;
};

} // namespace

namespace wm2ls::xsg {

auto createApp(std::unique_ptr<wm2ls::xsg::XClient> xclient) -> std::unique_ptr<App>
{
    return std::make_unique<::App>(std::move(xclient));
}

} // namespace wm2ls::xsg

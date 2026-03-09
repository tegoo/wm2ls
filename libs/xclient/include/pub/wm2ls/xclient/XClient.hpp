// SPDX-FileCopyrightText: 2026 Vladimir Berlev <mail@berlev.me>
//
// SPDX-License-Identifier: MIT

#ifndef WM2LS_XCLIENT_XCLIENT_HPP
#define WM2LS_XCLIENT_XCLIENT_HPP

#include <cstdlib>
#include <memory>
#include <string>
#include <vector>

extern "C" {
#include <xcb/xcb.h>
#include <xcb/xproto.h>
}

namespace wm2ls::xsg {

class XClient {
  public:
    virtual ~XClient() = default;

    virtual auto requestXfixesVersion() -> void = 0;
    virtual auto getScreensRootWindows() -> std::vector<xcb_window_t> = 0;

    virtual auto selectSelectionInput(xcb_window_t window, xcb_atom_t selection) -> void = 0;
    virtual auto getSelectionOwner(xcb_atom_t selection) -> xcb_window_t = 0;
    virtual auto resetSelectionOwner(xcb_atom_t selection) -> void = 0;

    virtual auto findAtom(const std::string &name) -> xcb_atom_t = 0;
    virtual auto getAtomName(xcb_atom_t atom) -> std::string = 0;

    virtual auto useXkbExtension() -> void = 0;
    virtual auto getXkbEventCode() -> uint8_t = 0;
    virtual auto selectXkbEvents() -> void = 0;
    virtual auto getCurrentXkbGroup() -> uint8_t = 0;
    virtual auto getXkbGroupName(uint8_t group) -> std::string = 0;

    virtual auto getFd() -> int = 0;
    virtual auto pollForEvent() -> std::unique_ptr<xcb_generic_event_t, decltype(&free)> = 0;

  protected:
    XClient() = default;
};

auto createXClient() -> std::unique_ptr<XClient>;

} // namespace wm2ls::xsg

#endif // WM2LS_XCLIENT_XCLIENT_HPP

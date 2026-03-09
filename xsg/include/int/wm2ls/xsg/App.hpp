// SPDX-FileCopyrightText: 2026 Vladimir Berlev <mail@berlev.me>
//
// SPDX-License-Identifier: MIT

#ifndef WM2LS_XSG_APP_HPP
#define WM2LS_XSG_APP_HPP

#include <memory>

namespace wm2ls::xsg {

class App {
  public:
    virtual ~App() = default;

    virtual auto reset() const -> void = 0;
    virtual auto autoreset(int timeout_s) const -> void = 0;

  protected:
    App() = default;
};

class XClient;

auto createApp(std::unique_ptr<wm2ls::xsg::XClient> xclient) -> std::unique_ptr<App>;

} // namespace wm2ls::xsg

#endif // WM2LS_XSG_APP_HPP

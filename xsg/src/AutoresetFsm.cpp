// SPDX-FileCopyrightText: 2026 Vladimir Berlev <mail@berlev.me>
//
// SPDX-License-Identifier: MIT

#include <wm2ls/xsg/AutoresetFsm.hpp>

#include <string>
#include <utility>
#include <vector>

namespace wm2ls::xsg {

AutoresetFsm::AutoresetFsm(int ticks_max, std::function<void(AutoresetFsm &)> onCommands)
    : onCommands{std::move(onCommands)}, ticks_max{ticks_max}
{
    commands.push_back(AutoresetFsm::Command::Reset);
    enterClean();
    this->onCommands(*this);
}

auto AutoresetFsm::handleEvent(AutoresetFsm::Event event) -> void
{
    if (is_running && event == AutoresetFsm::Event::NewSelection) {
        ticks_count = ticks_max;
        enterDirty();
    }

    if (is_running && !is_clean && event == AutoresetFsm::Event::Tick) {
        ticks_count--; // what if already 0?
        if (ticks_count > 0) {
            enterDirty();
        } else {
            commands.push_back(AutoresetFsm::Command::Reset);
            enterClean();
        }
    }

    if (is_running && !is_clean && event == AutoresetFsm::Event::EmptySelection) {
        enterClean();
    }

    if (is_running && event == AutoresetFsm::Event::Stop) {
        commands.push_back(AutoresetFsm::Command::Reset);
        enterFinal();
    }

    onCommands(*this);
}

auto AutoresetFsm::getCommands() -> std::vector<AutoresetFsm::Command>
{
    const auto result = commands;
    commands.clear();
    return result;
}

auto AutoresetFsm::printState() -> std::string
{
    if (is_running) {
        if (is_clean) {
            return "-";
        } else {
            return std::to_string(ticks_count);
        }
    } else {
        return "";
    }
}

auto AutoresetFsm::enterDirty() -> void
{
    is_clean = false;
    commands.push_back(AutoresetFsm::Command::ScheduleTick);
}

auto AutoresetFsm::enterClean() -> void { is_clean = true; }

auto AutoresetFsm::enterFinal() -> void
{
    is_running = false;
    commands.push_back(AutoresetFsm::Command::Exit);
}

} // namespace wm2ls::xsg

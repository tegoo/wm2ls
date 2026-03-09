// SPDX-FileCopyrightText: 2026 Vladimir Berlev <mail@berlev.me>
//
// SPDX-License-Identifier: MIT

#ifndef WM2LS_XSG_AUTORESETFSM_HPP
#define WM2LS_XSG_AUTORESETFSM_HPP

#include <functional>
#include <string>
#include <vector>

namespace wm2ls::xsg {

/**
 * @startuml
 *
 * state Running {
 *   state Dirty: entry / ScheduleTick
 *   state TickChoice <<choice>>
 *
 *   [*] --> Clean: / Reset
 *
 *   Clean --> Dirty: NewSelection / count := ticks_max
 *   Dirty --> Clean: EmptySelection
 *
 *   Dirty --> TickChoice: Tick / count--
 *   TickChoice --> Clean: [else] / Reset
 *   TickChoice --> Dirty: [count > 0]
 *
 *   Dirty -> Dirty: NewSelection / count := ticks_max
 * }
 *
 * [*] --> Running
 * Running --> [*]: Stop / Reset
 *
 * @enduml
 */
class AutoresetFsm final {
  public:
    enum Event { Tick, EmptySelection, NewSelection, Stop };
    enum Command { ScheduleTick, Reset, Exit };

    explicit AutoresetFsm(
        int ticks_max, std::function<void(AutoresetFsm &)> onCommands = [](AutoresetFsm) {});

    auto handleEvent(Event event) -> void;
    [[nodiscard]] auto getCommands() -> std::vector<Command>;
    auto printState() -> std::string;

  private:
    auto enterDirty() -> void;
    auto enterClean() -> void;
    auto enterFinal() -> void;

    std::vector<Command> commands;
    std::function<void(AutoresetFsm &)> onCommands;
    const int ticks_max;
    int ticks_count;
    bool is_running{true};
    bool is_clean;
};

} // namespace wm2ls::xsg

#endif // WM2LS_XSG_AUTORESETFSM_HPP

// SPDX-FileCopyrightText: 2026 Vladimir Berlev <mail@berlev.me>
//
// SPDX-License-Identifier: MIT

#include <wm2ls/xsg/AutoresetFsm.hpp>

#include <gmock/gmock.h>
#include <gtest/gtest.h>
#include <tuple>

// IWYU pragma: no_include <memory>

using namespace wm2ls::xsg;
using testing::ElementsAre;
using testing::IsEmpty;
using E = wm2ls::xsg::AutoresetFsm::Event;
using C = wm2ls::xsg::AutoresetFsm::Command;

TEST(AutoresetFsmTest, onStartupShouldRest)
{
    auto afsm = AutoresetFsm(3);
    EXPECT_THAT(afsm.getCommands(), ElementsAre(C::Reset));
    EXPECT_THAT(afsm.getCommands(), IsEmpty());
    EXPECT_EQ("-", afsm.printState());
}

TEST(AutoresetFsmTest, onNewSelectionShouldTickAndReset)
{
    auto afsm = AutoresetFsm(3);
    std::ignore = afsm.getCommands();
    EXPECT_EQ("-", afsm.printState());

    afsm.handleEvent(E::NewSelection);
    EXPECT_THAT(afsm.getCommands(), ElementsAre(C::ScheduleTick));
    EXPECT_EQ("3", afsm.printState());

    afsm.handleEvent(E::Tick);
    EXPECT_THAT(afsm.getCommands(), ElementsAre(C::ScheduleTick));
    EXPECT_EQ("2", afsm.printState());

    afsm.handleEvent(E::Tick);
    EXPECT_THAT(afsm.getCommands(), ElementsAre(C::ScheduleTick));
    EXPECT_EQ("1", afsm.printState());

    afsm.handleEvent(E::Tick);
    EXPECT_THAT(afsm.getCommands(), ElementsAre(C::Reset));
    EXPECT_EQ("-", afsm.printState());
}

TEST(AutoresetFsmTest, whenDirtyOnNewSelectionShouldRestartTicking)
{
    auto afsm = AutoresetFsm(3);
    std::ignore = afsm.getCommands();
    EXPECT_EQ("-", afsm.printState());

    afsm.handleEvent(E::NewSelection);
    EXPECT_THAT(afsm.getCommands(), ElementsAre(C::ScheduleTick));
    EXPECT_EQ("3", afsm.printState());

    afsm.handleEvent(E::Tick);
    EXPECT_THAT(afsm.getCommands(), ElementsAre(C::ScheduleTick));
    EXPECT_EQ("2", afsm.printState());

    afsm.handleEvent(E::Tick);
    EXPECT_THAT(afsm.getCommands(), ElementsAre(C::ScheduleTick));
    EXPECT_EQ("1", afsm.printState());

    afsm.handleEvent(E::NewSelection);
    EXPECT_THAT(afsm.getCommands(), ElementsAre(C::ScheduleTick));
    EXPECT_EQ("3", afsm.printState());

    afsm.handleEvent(E::Tick);
    EXPECT_THAT(afsm.getCommands(), ElementsAre(C::ScheduleTick));
    EXPECT_EQ("2", afsm.printState());

    afsm.handleEvent(E::Tick);
    EXPECT_THAT(afsm.getCommands(), ElementsAre(C::ScheduleTick));
    EXPECT_EQ("1", afsm.printState());

    afsm.handleEvent(E::Tick);
    EXPECT_THAT(afsm.getCommands(), ElementsAre(C::Reset));
    EXPECT_EQ("-", afsm.printState());
}

TEST(AutoresetFsmTest, whenDirtyOnEmptySelectionShouldSwitchToCleanAndDoNothing)
{
    auto afsm = AutoresetFsm(3);
    std::ignore = afsm.getCommands();

    afsm.handleEvent(E::NewSelection);
    EXPECT_THAT(afsm.getCommands(), ElementsAre(C::ScheduleTick));
    EXPECT_EQ("3", afsm.printState());

    afsm.handleEvent(E::EmptySelection);
    EXPECT_THAT(afsm.getCommands(), IsEmpty());
    EXPECT_EQ("-", afsm.printState());
}

TEST(AutoresetFsmTest, whenCleanOnStopShouldResetAndExit)
{
    auto afsm = AutoresetFsm(3);
    std::ignore = afsm.getCommands();
    EXPECT_EQ("-", afsm.printState());

    afsm.handleEvent(E::Stop);
    EXPECT_THAT(afsm.getCommands(), ElementsAre(C::Reset, C::Exit));
    EXPECT_EQ("", afsm.printState());
}

TEST(AutoresetFsmTest, whenDirtyOnStopShouldResetAndExit)
{
    auto afsm = AutoresetFsm(3);
    afsm.handleEvent(E::NewSelection);
    std::ignore = afsm.getCommands();
    EXPECT_EQ("3", afsm.printState());

    afsm.handleEvent(E::Stop);
    EXPECT_THAT(afsm.getCommands(), ElementsAre(C::Reset, C::Exit));
    EXPECT_EQ("", afsm.printState());
}

// SPDX-FileCopyrightText: 2026 Vladimir Berlev <mail@berlev.me>
//
// SPDX-License-Identifier: MIT

#include <wm2ls/xsg/CliArgs.hpp>

#include <gtest/gtest.h>
#include <initializer_list>
#include <stdexcept>
#include <vector>

// IWYU pragma: no_include <memory>

using namespace wm2ls::xsg;

auto makeCliArgs(std::initializer_list<const char *> args) -> CliArgs
{
    std::vector<char *> argv;
    argv.push_back(const_cast<char *>("binary"));
    for (auto arg : args) {
        argv.push_back(const_cast<char *>(arg));
    }
    return CliArgs(static_cast<int>(argv.size()), argv.data());
}

TEST(CliArgsTest, parseCommand)
{
    auto args = makeCliArgs({});
    EXPECT_EQ(CliArgs::Command::AUTORESET, args.command);

    args = makeCliArgs({"-r"});
    EXPECT_EQ(CliArgs::Command::RESET, args.command);

    args = makeCliArgs({"-h"});
    EXPECT_EQ(CliArgs::Command::HELP, args.command);
}

TEST(CliArgsTest, parseTimeout)
{
    auto args = makeCliArgs({});
    EXPECT_EQ(DefaultAutoresetTimeoutS, args.autoreset_timeout_s);

    args = makeCliArgs({"-t", "3"});
    EXPECT_EQ(3, args.autoreset_timeout_s);

    EXPECT_THROW(makeCliArgs({"-t", "aaa"}), std::runtime_error);
    EXPECT_THROW(makeCliArgs({"-t", "-1"}), std::runtime_error);
    EXPECT_THROW(makeCliArgs({"-t", "0"}), std::runtime_error);
}

# SPDX-FileCopyrightText: 2026 Vladimir Berlev <mail@berlev.me>
#
# SPDX-License-Identifier: MIT

import pytest
import os

def pytest_addoption(parser: pytest.Parser):
    parser.addoption(
        "--cmake_build_dir",
        action="store",
        default=None
    )

@pytest.fixture(scope="session", autouse=True)
def cmake_build_dir(request: pytest.FixtureRequest):
    os.environ["CMAKE_BUILD_DIR"] = request.config.getoption("--cmake_build_dir")
    yield None
    del os.environ["CMAKE_BUILD_DIR"]
# SPDX-FileCopyrightText: 2026 Vladimir Berlev <mail@berlev.me>
#
# SPDX-License-Identifier: MIT

import os
from pathlib import Path

from wm2ls.process import Process


def tool(tool: str, *args: str):
    binary = Path(os.environ['CMAKE_BUILD_DIR']) / tool / f'wm2ls-{tool}'
    assert binary.exists()
    return Process([binary, *args])

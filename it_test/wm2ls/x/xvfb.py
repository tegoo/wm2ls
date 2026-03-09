# SPDX-FileCopyrightText: 2026 Vladimir Berlev <mail@berlev.me>
#
# SPDX-License-Identifier: MIT

from wm2ls.process import Process

import asyncio
from pathlib import Path


class _Xvfb(Process):
    def __init__(self):
        self.display = 0
        path = Path(f'/tmp/.X11-unix/X{self.display}')
        assert not path.exists()
        super().__init__(['Xvfb', f':{self.display}', '-noreset'])

    async def wait_for_startup(self):
        path = Path(f'/tmp/.X11-unix/X{self.display}')
        while not path.exists():
            await asyncio.sleep(0.05)

def xvfb():
    return _Xvfb()

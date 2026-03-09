# SPDX-FileCopyrightText: 2026 Vladimir Berlev <mail@berlev.me>
#
# SPDX-License-Identifier: MIT

from wm2ls.process import Process

import asyncio
from pathlib import Path


class _Setxkbmap(Process):
    def __init__(self, *args):
        super().__init__(['setxkbmap', *args])


async def set_xkb_layout(layout, variant=None):
    async with _Setxkbmap('-layout', layout, *(() if variant is None else ('-variant', variant))) as p:
        await p.wait()
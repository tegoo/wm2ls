# SPDX-FileCopyrightText: 2026 Vladimir Berlev <mail@berlev.me>
#
# SPDX-License-Identifier: MIT

from wm2ls.process import Process

import asyncio
import contextlib
import enum


class Selection(enum.Enum):
    PRIMARY = ('-p')
    SECONDARY = ('-s')
    CLIPBOARD = ('-b')

    def __init__(self, xsel_key):
        self.xsel_key = xsel_key

    @contextlib.asynccontextmanager
    async def hold_content(self, value: str):
        async with _xsel('-in', self.xsel_key) as x:
            x.stdin.write(value.encode())
            x.stdin.close()
            await x.stdin.wait_closed()
            await self.wait_content(value)
            yield

    async def get_content(self):
        async with _xsel('-o', self.xsel_key) as x:
            assert 0 == await x.wait()
            return (await x.stdout.read()).decode()

    async def wait_content(self, value: str):
        while value != await self.get_content():
            await asyncio.sleep(0.05)

    @staticmethod
    @contextlib.asynccontextmanager
    async def init_all(value: str = ''):
        async with \
            Selection.PRIMARY.hold_content(value), \
            Selection.SECONDARY.hold_content(value), \
            Selection.CLIPBOARD.hold_content(value):
            yield


def _xsel(*args: str):
    return Process(['xsel', *args])


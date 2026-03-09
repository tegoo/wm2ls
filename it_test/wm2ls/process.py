# SPDX-FileCopyrightText: 2026 Vladimir Berlev <mail@berlev.me>
#
# SPDX-License-Identifier: MIT

import asyncio
import typing


class Process:
    def __init__(
        self,
        cmd: typing.List[str],
        cwd: typing.Optional[str] = None,
        env: typing.Optional[dict] = None):
        self.cmd = cmd
        self.cwd = cwd
        self.env = env
        self.process: typing.Optional[asyncio.subprocess.Process] = None

    async def __aenter__(self):
        await self._start()
        return self

    async def __aexit__(self, exc_type, exc_val, exc_tb):
        await self._stop()
        return False

    async def _start(self):
        if self.process is not None:
            raise RuntimeError('Process is already running')

        self.process = await asyncio.create_subprocess_exec(
            *self.cmd,
            stdin=asyncio.subprocess.PIPE,
            stdout=asyncio.subprocess.PIPE,
            stderr=asyncio.subprocess.PIPE,
            cwd=self.cwd,
            env=self.env
        )

        try:
            await self.wait_for_startup()
        except asyncio.TimeoutError:
            await self._stop()
            raise RuntimeError(f'Process failed to start within {self.startup_timeout}s')

    async def _stop(self):
        if self.process is None:
            # already stopped
            return

        if self.process.returncode is not None:
            # already stopped by itself
            self.process = None
            return

        try:
            # try terminate gracefully (SIGTERM)
            self.process.terminate()
            await asyncio.wait_for(
                self.process.wait(),
                timeout=1
            )
        except asyncio.TimeoutError:
            # terminate forcefully
            self.process.kill()
            await self.process.wait()
            # todo: throw exception here?

        self.process = None

    async def wait(self) -> typing.Optional[int]:
        if self.process is None:
            return None
        if self.process.returncode is None:
            await self.process.wait()
        return self.process.returncode

    async def readline_stdout(self) -> str:
        return (await self.stdout.readline()).decode().strip()

    async def wait_for_startup(self) -> None:
        pass

    @property
    def stdin(self):
        return self.process.stdin

    @property
    def stdout(self):
        return self.process.stdout

    @property
    def stderr(self):
        return self.process.stderr

# SPDX-FileCopyrightText: 2026 Vladimir Berlev <mail@berlev.me>
#
# SPDX-License-Identifier: MIT

import pytest
import wm2ls


@pytest.mark.asyncio
@pytest.mark.timeout(5)
async def test_xlm():
    async with wm2ls.x.xvfb():
        await wm2ls.set_xkb_layout('us')

        async with wm2ls.tool('xlm') as xlm:
            assert 'English (US)' == await xlm.readline_stdout()

            await wm2ls.set_xkb_layout('de')
            assert 'German' == await xlm.readline_stdout()

            await wm2ls.set_xkb_layout('us', 'colemak')
            assert 'English (Colemak)' == await xlm.readline_stdout()


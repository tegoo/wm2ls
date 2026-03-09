# SPDX-FileCopyrightText: 2026 Vladimir Berlev <mail@berlev.me>
#
# SPDX-License-Identifier: MIT

import pytest
import wm2ls


@pytest.mark.asyncio
@pytest.mark.timeout(5)
async def test_xsg_reset():
    async with wm2ls.x.xvfb(), wm2ls.x.Selection.init_all('xyz'):
        assert 'xyz' == await wm2ls.Selection.PRIMARY.get_content()
        assert 'xyz' == await wm2ls.Selection.SECONDARY.get_content()
        assert 'xyz' == await wm2ls.Selection.CLIPBOARD.get_content()

        async with wm2ls.tool('xsg', '-r') as xsg:
            assert 0 == await xsg.wait()

        assert '' == await wm2ls.Selection.PRIMARY.get_content()
        assert '' == await wm2ls.Selection.SECONDARY.get_content()
        assert '' == await wm2ls.Selection.CLIPBOARD.get_content()


@pytest.mark.asyncio
@pytest.mark.timeout(30)
async def test_xsg_autoreset():
    async with wm2ls.x.xvfb(), wm2ls.x.Selection.init_all('xyz'):
        async with wm2ls.tool('xsg', '-t', '1'):
            await wm2ls.x.Selection.PRIMARY.wait_content('')
            await wm2ls.x.Selection.SECONDARY.wait_content('')
            await wm2ls.x.Selection.CLIPBOARD.wait_content('')

            async with wm2ls.x.Selection.PRIMARY.hold_content('test'):
                await wm2ls.x.Selection.PRIMARY.wait_content('')

            async with wm2ls.x.Selection.SECONDARY.hold_content('test'):
                await wm2ls.x.Selection.SECONDARY.wait_content('')

            async with wm2ls.x.Selection.CLIPBOARD.hold_content('test'):
                await wm2ls.x.Selection.CLIPBOARD.wait_content('')

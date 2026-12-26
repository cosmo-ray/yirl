/*
**Copyright (C) 2017-2023 Matthias Gatto
**
**This program is free software: you can redistribute it and/or modify
**it under the terms of the GNU Lesser General Public License as published by
**the Free Software Foundation, either version 3 of the License, or
**(at your option) any later version.
**
**This program is distributed in the hope that it will be useful,
**but WITHOUT ANY WARRANTY; without even the implied warranty of
**MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
**GNU General Public License for more details.
**
**You should have received a copy of the GNU Lesser General Public License
**along with this program.  If not, see <http://www.gnu.org/licenses/>.
*/

#include "yirl/game.h"
#include "yirl/text-screen.h"
#include "tests.h"

void testTextInputMod(void)
{
  yeInitMem();
  GameConfig cfg;
  Entity *ti_example;
  Entity *mod;
  YWidgetState *wid;
  RenderType rt = testGameRenderType();
  int renderType = -1;

  g_assert(!ygInitGameConfig(&cfg, NULL, rt));
  g_assert(!ygInit(&cfg));
  if (rt == YNONE)
    g_assert(ywTextScreenInit() != -1);
  renderType = testInitNoGraphic("text-screen");
  g_assert(renderType >= 0);

  mod = ygLoadMod(TESTS_PATH"../modules/TextInput/");
  g_assert(mod);
  ti_example = ygFileToEnt(YJSON,
			   TESTS_PATH"../modules/TextInput/input_test.json",
			   NULL);
  g_assert(ti_example);
  wid = ywidNewWidget(ti_example, NULL);
  g_assert(wid);
  ywidSetMainWid(wid);

  /* text_input_action reads only the head of the event list: stagger events
   * so that each replayed key is handled in its own turn. */
  ywSetTurnLengthOverwrite(Y_REQUEST_ANIMATION_FRAME);
  testPushReplayKeyAt(wid, '\n', 10000);
  testPushReplayKeyAt(wid, 'c', 10000);
  testPushReplayKeyAt(wid, '\b', 10000);
  testPushReplayKeyAt(wid, 'b', 10000);
  testPushReplayKeyAt(wid, 'a', 0);
  ygDoLoop();

  g_assert_cmpint(testRenderCount, >, 0);
  g_assert_cmpstr(yeGetString(yeGet(ti_example, "text")), ==, "ac");
  g_assert_cmpint(yeGetInt(yeGet(ti_example, "cursor")), ==, 2);

  ywSetTurnLengthOverwrite(-2);
  ywidSetMainWid(NULL);
  ywidSetMainWid(NULL);
  ywidRemoveRender(renderType);
  if (rt == YNONE)
    g_assert(!ywTextScreenEnd());
  yeDestroy(mod);
  yeDestroy(ti_example);
  ygCleanGameConfig(&cfg);
  ygEnd();
}

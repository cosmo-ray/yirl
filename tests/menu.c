/*
**Copyright (C) 2015 Matthias Gatto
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

#include <glib.h>
#include <stdio.h>
#include <unistd.h>
#include "tests.h"
#include "entity.h"
#include "json-desc.h"
#include "menu.h"
#include "native-script.h"
#include "yirl/game.h"

static void *testMenuEnter(va_list ap)
{
  (void)ap;
  ygTerminate();
  return (void *)ACTION;
}

void testPanelMenuSdl2(void)
{
  yeInitMem();
  int t = ydJsonInit();
  void *jsonManager;
  Entity *oret, *ret;
  YWidgetState *wid;
  int renderType;

  ysRegistreFunc(ysNativeManager(), "menuTest", testMenuEnter);

  /* load files */
  g_assert(t != -1);
  g_assert(ydJsonGetType() == t);
  jsonManager = ydNewManager(t);
  g_assert(jsonManager != NULL);
  oret = ydFromFile(jsonManager, TESTS_PATH"/widget.json", NULL);
  ret = yeGet(oret, "MenuTest");
  g_assert(ret);
  g_assert(!ydJsonEnd());
  g_assert(!ydDestroyManager(jsonManager));

  yeCreateString("panel", ret, "mn-type");
  t = ywMenuInit();
  g_assert(t == 0);

  renderType = testInitRender("menu");
  g_assert(renderType >= 0);

  wid = ywidNewWidget(ret, NULL);
  g_assert(wid);
  ywidSetMainWid(wid);
  ywSetTurnLengthOverwrite(Y_REQUEST_ANIMATION_FRAME);
  testPushReplayKey(wid, '\n');
  testPushReplayKey(wid, Y_RIGHT_KEY);

  ygDoLoop();

  g_assert_cmpint(ywMenuGetCurrent(wid), ==, 1);
  g_assert_cmpstr(yeGetString(yeGet(ywMenuGetCurrentEntry(ret), "text")),
		  ==, "choose 2");

  g_assert(!ywMenuEnd());
  ywSetTurnLengthOverwrite(-2);
  /* clear mainWid then oldWid without touching other global registries */
  ywidSetMainWid(NULL);
  ywidSetMainWid(NULL);
  testCleanManualRender(renderType);
  /* end libs */
  YE_DESTROY(oret);
  yeEnd();
}

void testYWMenuSdl2(void)
{
  yeInitMem();
  int t = ydJsonInit();
  void *jsonManager;
  Entity *oret, *ret;
  YWidgetState *wid;
  int renderType;

  ysRegistreFunc(ysNativeManager(), "menuTest", testMenuEnter);

  /* load files */
  g_assert(t != -1);
  g_assert(ydJsonGetType() == t);
  jsonManager = ydNewManager(t);
  g_assert(jsonManager != NULL);
  oret = ydFromFile(jsonManager, TESTS_PATH"/widget.json", NULL);
  ret = yeGet(oret, "MenuTest");
  g_assert(ret);
  g_assert(!ydJsonEnd());
  g_assert(!ydDestroyManager(jsonManager));

  t = ywMenuInit();
  g_assert(t == 0);

  renderType = testInitRender("menu");
  g_assert(renderType >= 0);

  wid = ywidNewWidget(ret, NULL);
  g_assert(wid);
  ywidSetMainWid(wid);
  ywSetTurnLengthOverwrite(Y_REQUEST_ANIMATION_FRAME);
  testPushReplayKey(wid, '\n');
  testPushReplayKey(wid, Y_DOWN_KEY);

  ygDoLoop();

  g_assert_cmpint(ywMenuGetCurrent(wid), ==, 1);
  g_assert_cmpstr(yeGetString(yeGet(ywMenuGetCurrentEntry(ret), "text")),
		  ==, "choose 2");

  g_assert(!ywMenuEnd());
  ywSetTurnLengthOverwrite(-2);
  /* clear mainWid then oldWid without touching other global registries */
  ywidSetMainWid(NULL);
  ywidSetMainWid(NULL);
  testCleanManualRender(renderType);
  /* end libs */
  YE_DESTROY(oret);
  yeEnd();
}

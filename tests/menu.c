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
#include "widget.h"

static void *testMenuEnter(va_list ap)
{
  (void)ap;
  return (void *)ACTION;
}

static void checkResize(YWidgetState *wid, int t) { (void)wid; (void)t; }
static Entity *checkPollEvent(void) { return NULL; }
static Entity *checkWaitEvent(void) { return NULL; }
static int checkDraw(void) { return 0; }
static int checkChangeResolution(void) { return 0; }
static void checkChangeWinName(const char *name) { (void)name; }
static int checkMenuRender(YWidgetState *state, int t) { (void)state; (void)t; return 0; }
static int checkMenuInit(YWidgetState *wid, int t) { wid->renderStates[t].opac = NULL; return 0; }
static void checkMenuDestroy(YWidgetState *wid, int t) { (void)wid; (void)t; }

static int initNoGraphicMenu(void)
{
  int renderType = ywidRegistreRender(checkResize, checkPollEvent,
				      checkWaitEvent, checkDraw,
				      checkChangeResolution, checkChangeWinName);
  if (renderType < 0)
    return -1;
  if (ywidRegistreTypeRender("menu", renderType, checkMenuRender,
			     checkMenuInit, checkMenuDestroy) < 0)
    return -1;
  return renderType;
}

static void pushReplayKey(YWidgetState *wid, int key)
{
  Entity *stack = yeGet(wid->entity, "playEvents");
  Entity *e;

  if (!stack)
    stack = yeCreateArray(wid->entity, "playEvents");
  e = yeCreateArray(NULL, NULL);
  yeCreateIntAt(YKEY_DOWN, e, NULL, 0);
  yeCreateIntAt(key, e, NULL, 1);
  yeCreateIntAt(0, e, NULL, 13);
  yeCreateIntAt(0, e, NULL, 14);
  yePushBack(stack, e, NULL);
  yeDestroy(e);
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

  renderType = initNoGraphicMenu();
  g_assert(renderType >= 0);

  wid = ywidNewWidget(ret, NULL);
  g_assert(wid);
  ywidSetMainWid(wid);
  ywSetTurnLengthOverwrite(Y_REQUEST_ANIMATION_FRAME);
  pushReplayKey(wid, '\n');
  pushReplayKey(wid, Y_RIGHT_KEY);

  do {
    g_assert(ywidRend(wid) != -1);
  } while(ywidDoTurn(wid) != ACTION);

  g_assert_cmpint(ywMenuGetCurrent(wid), ==, 1);
  g_assert_cmpstr(yeGetString(yeGet(ywMenuGetCurrentEntry(ret), "text")),
		  ==, "choose 2");

  g_assert(!ywMenuEnd());
  ywSetTurnLengthOverwrite(-2);
  /* clear mainWid then oldWid without touching other global registries */
  ywidSetMainWid(NULL);
  ywidSetMainWid(NULL);
  ywidRemoveRender(renderType);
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

  renderType = initNoGraphicMenu();
  g_assert(renderType >= 0);

  wid = ywidNewWidget(ret, NULL);
  g_assert(wid);
  ywidSetMainWid(wid);
  ywSetTurnLengthOverwrite(Y_REQUEST_ANIMATION_FRAME);
  pushReplayKey(wid, '\n');
  pushReplayKey(wid, Y_DOWN_KEY);

  do {
    g_assert(ywidRend(wid) != -1);
  } while(ywidDoTurn(wid) != ACTION);

  g_assert_cmpint(ywMenuGetCurrent(wid), ==, 1);
  g_assert_cmpstr(yeGetString(yeGet(ywMenuGetCurrentEntry(ret), "text")),
		  ==, "choose 2");

  g_assert(!ywMenuEnd());
  ywSetTurnLengthOverwrite(-2);
  /* clear mainWid then oldWid without touching other global registries */
  ywidSetMainWid(NULL);
  ywidSetMainWid(NULL);
  ywidRemoveRender(renderType);
  /* end libs */
  YE_DESTROY(oret);
  yeEnd();
}

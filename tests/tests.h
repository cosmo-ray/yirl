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

#ifndef _TESTS_H_
#define _TESTS_H_

#include <glib.h>
#include <stdlib.h>
#include <string.h>
#include "yirl/entity.h"
#include "yirl/game.h"
#include "yirl/sdl-driver.h"
#include "yirl/widget.h"
#include "yirl/canvas.h"

static inline void testPushReplayKeyEnt(Entity *ent, int key, int delay)
{
  Entity *stack = yeGet(ent, "playEvents");
  Entity *e;

  if (!stack)
    stack = yeCreateArray(ent, "playEvents");
  e = yeCreateArray(NULL, NULL);
  yeCreateIntAt(YKEY_DOWN, e, NULL, 0);
  yeCreateIntAt(key, e, NULL, 1);
  yeCreateIntAt(0, e, NULL, 13);
  yeCreateIntAt(delay, e, NULL, 14);
  yeCreateIntAt(0, e, NULL, 15);
  yePushBack(stack, e, NULL);
  yeDestroy(e);
}

static inline void testPushReplayKeyAt(YWidgetState *wid, int key, int delay)
{
  testPushReplayKeyEnt(wid->entity, key, delay);
}

static inline void testPushReplayKey(YWidgetState *wid, int key)
{
  testPushReplayKeyEnt(wid->entity, key, 0);
}

static int testRenderCount;

static inline void testNoGraphicResize(YWidgetState *wid, int t) { (void)wid; (void)t; }
static inline Entity *testNoGraphicPollEvent(void) { return NULL; }
static inline Entity *testNoGraphicWaitEvent(void) { return NULL; }
static inline int testNoGraphicDraw(void) { return 0; }
static inline int testNoGraphicChangeResolution(void) { return 0; }
static inline void testNoGraphicChangeWinName(const char *name) { (void)name; }
static inline int testNoGraphicRender(YWidgetState *state, int t)
{
  (void)state;
  (void)t;
  ++testRenderCount;
  return 0;
}
static inline int testNoGraphicInit(YWidgetState *wid, int t) { wid->renderStates[t].opac = NULL; return 0; }
static inline void testNoGraphicDestroy(YWidgetState *wid, int t) { (void)wid; (void)t; }

static inline int testInitNoGraphic(const char *type)
{
  int renderType;

  testRenderCount = 0;
  renderType = ywidRegistreRender(testNoGraphicResize, testNoGraphicPollEvent,
				      testNoGraphicWaitEvent, testNoGraphicDraw,
				      testNoGraphicChangeResolution,
				      testNoGraphicChangeWinName);
  if (renderType < 0)
    return -1;
  if (ywidRegistreTypeRender(type, renderType, testNoGraphicRender,
			     testNoGraphicInit, testNoGraphicDestroy) < 0)
    return -1;
  return renderType;
}

static inline int testUseGraphic(void)
{
  const char *env = getenv("YIRL_TEST_GRAPHIC");

  return env && env[0] && strcmp(env, "0") != 0;
}

static inline RenderType testGameRenderType(void)
{
  return testUseGraphic() ? YSDL2 : YNONE;
}

static inline int testInitRender(const char *type)
{
  if (testUseGraphic()) {
    int ret;

    if (ysdl2Init() < 0)
      return -1;
    if (!strcmp(type, "menu"))
      ret = ysdl2RegistreMenu();
    else if (!strcmp(type, "canvas"))
      ret = ysdl2RegistreCanvas();
    else if (!strcmp(type, "text-screen"))
      ret = ysdl2RegistreTextScreen();
    else
      return -1;
    if (ret < 0)
      return -1;
  }
  /* registers a lightweight render alongside SDL to keep testRenderCount */
  return testInitNoGraphic(type);
}

static inline void testCleanManualRender(int renderType)
{
  if (renderType >= 0)
    ywidRemoveRender(renderType);
  if (testUseGraphic())
    ysdl2Destroy();
}

static inline void testCanvasAssertObjects(Entity *objs, int expectedCount)
{
  g_assert_cmpint(yeLen(objs), ==, expectedCount);
  YE_ARRAY_FOREACH(objs, displayed) {
    g_assert_cmpint(ywCanvasObjType(displayed), >=, YCanvasResource);
    g_assert_cmpint(ywCanvasObjType(displayed), <, YCnvasEndType);
    g_assert(ywCanvasObjPos(displayed));
  }
}

void testMaths(void);

void testMisc(void);

void testBlockArray(void);

void testLifecycleSimple(void);
void testLifecycleFlow(void);
void testLifecycleComplex(void);
void testLifecycleAkwarde(void);
void testLifeDeathRebirdAndAgain(void);
void testAutoFree(void);

void stringsTests(void);

void testCopy(void);
void testEntityPatch(void);

void testGet(void);
void testGetByEntity(void);

void testSwap(void);

void testSorting(void);

void testSetSimple(void);
void testSetComplex(void);
void testSetGeneric(void);

void ysciptAdd(void);
void yscriptLoop(void);
void yscriptBenchLoop(void);
void ysciptAddFunction(void);
void ybytecodeScript(void);
void ybytecodeAddFunction(void);
void ybytecodeLoopCallFunction(void);
void ybytecodeConditions(void);
void ybytecodeReadFile(void);

void testLuaScritLifecycle(void);
void testLuaScritEntityBind(void);

void testS7ScriptCall(void);

void testQjsScriptCall(void);
void testQjsNoDoubleFree(void);
void testQjsCallNoLeak(void);
void testQjsGetiTypeError(void);

void testPH7ScriptCall(void);

void testTccScritLifecycle(void);
void testTccTestsMacros(void);
void testTccAddDefine(void);

void testScriptAddFunction(void);

void testJsonLoadFile(void);
void testJsonMultipleObj(void);
void testJsonToFile(void);

void testRawFileLoad(void);

void testSdlLife(void);

void testYWTextScreenSdl2(void);
void fmtTxtScreen(void);

void testCanvasSdl2(void);
void testCanvasMergable(void);

void testYWMenuSdl2(void);
void testPanelMenuSdl2(void);

void testYWMapSdl2(void);

void testYBigWMapSdl2(void);

void testHorizontalContainerSdl(void);
void testVerticalContainerSdl(void);
void testStackContainerSdl(void);
void testMixContainerSdl(void);
void testDynamicStackContainerSdl(void);

void testYGameLifecycle(void);
void testYGameSdlLibBasic(void);
void testYGameAllLibBasic(void);

void testYSoundLib(void);

void testListMod(void);

void testsTiled(void);
void testsLpcSpritesheet(void);

void testDialogueBox(void);
void testDialogueMod(void);
void testDialogueCanvasMod(void);
void testTextInputMod(void);
void testSukeFightMod(void);

void testMazeGenMod(void);
#endif

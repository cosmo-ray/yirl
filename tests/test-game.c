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

#include "tests.h"
#include "game.h"
#include "utils.h"
#include "native-script.h"

static const char *testPath = TESTS_PATH"./testMod";

#define MAP_SIZE_W 5
#define MAP_SIZE_H 5

static void *shooterAction(int nb, union ycall_arg *args, int *types)
{
  Entity *eve = args[1].e;
  InputStatue ret = NOTHANDLE;

  if (!eve)
    return  (void *)NOTHANDLE;
  if (ywidEveKey(eve) == '\t' || ywidEveKey(eve) == 'q') {
    ygCall(NULL, "FinishGame");
    ret = ACTION;
  }

  return (void *)ret;
}

static void *shooterInit(int nb, union ycall_arg *args, int *types)
{
  Entity *wid = args[0].e;
  Entity *map = yeCreateArray(wid, "map");

  for (int i = 0; i < MAP_SIZE_W * MAP_SIZE_H; ++i) {
    yeCreateInt(0, yeCreateArray(map, NULL), NULL);
  }
  ywMapSetW(wid, MAP_SIZE_W);
  ysRegistreNativeFunc("shooterAction", shooterAction);
  yeCreateString("shooterAction", wid, "action");
  /* MapTest becomes the new main widget, so replay 'q' on its own entity */
  testPushReplayKeyEnt(wid, 'q', 0);
  return (void *)NOTHANDLE;
}

void testYGameSdlLibBasic(void)
{
  GameConfig cfg;
  Entity *mod;
  Entity *starting;

  ysRegistreNativeFunc("shooterInit", shooterInit);
  g_assert(!ygInitGameConfig(&cfg, testPath, YSDL2));
  g_assert(!ygInit(&cfg));
  mod = ygLoadMod(testPath);
  g_assert(mod);
  starting = yeGet(mod, "$starting widget");
  g_assert(starting);
  /* menu: down -> entry 2 (MapTest), enter; 'q' is pushed by shooterInit */
  testPushReplayKeyEnt(starting, '\n', 10000);
  testPushReplayKeyEnt(starting, Y_DOWN_KEY, 0);
  g_assert(!ygStartLoop(&cfg));

  ygCleanGameConfig(&cfg);
  ygEnd();
}

void testYGameLifecycle(void)
{
  GameConfig cfg;

  g_assert(!ygInitGameConfig(&cfg, testPath, YNONE));
  g_assert(!ygInit(&cfg));
  ygEnd();
  for (int i = 0; i < 100; ++i) {
    g_assert(!ygInit(&cfg));
    ygEnd();
  }

  ygCleanGameConfig(&cfg);
}

void testYGameAllLibBasic(void)
{
  GameConfig cfg;

  g_assert(!ygInitGameConfig(&cfg, testPath, YALL));
  g_assert(!ygInit(&cfg));
  ysRegistreNativeFunc("shooterInit", shooterInit);
  g_assert(!ygStartLoop(&cfg));
  ygCleanGameConfig(&cfg);
  ygEnd();
}

#include "yirl/game.h"
#include "yirl/pos.h"
#include "yirl/canvas.h"
#include "yirl/rect.h"
#include "yirl/texture.h"
#include "tests.h"

static Entity *dummyCanvasAppendObj(Entity *wid, int type, int x, int y)
{
  Entity *objs = yeGet(wid, "objs");
  Entity *obj = yeCreateArray(NULL, NULL);

  if (!objs)
    objs = yeCreateArray(wid, "objs");
  yeCreateInt(type, obj, "canvas-type");
  ywPosCreateInts(x, y, obj, "pos");
  yePushBack(objs, obj, NULL);
  return obj;
}

static Entity *dummyCanvasNewObj(Entity *wid, int x, int y, int id)
{
  Entity *obj;

  if (testUseGraphic())
    return ywCanvasNewObj(wid, x, y, id);
  obj = dummyCanvasAppendObj(wid, YCanvasResource, x, y);
  yeCreateInt(id, obj, "id");
  return obj;
}

static Entity *dummyCanvasNewImgByPath(Entity *wid, int x, int y,
				       const char *path)
{
  Entity *obj;

  if (testUseGraphic())
    return ywCanvasNewImgByPath(wid, x, y, path);
  obj = dummyCanvasAppendObj(wid, YCanvasImg, x, y);
  yeCreateString((char *)path, obj, "img");
  return obj;
}

static Entity *dummyCanvasCreateYTexture(Entity *obj, Entity *father,
					 const char *name)
{
  Entity *ret;

  if (testUseGraphic())
    return ywCanvasCreateYTexture(obj, father, name);
  ret = yeCreateArray(father, name);
  (void)obj;
  yeCreateInt(YCanvasTexture, ret, "canvas-type");
  return ret;
}

static Entity *dummyCanvasNewImgFromTexture(Entity *wid, int x, int y,
					    Entity *texture,
					    Entity *img_src_rect)
{
  if (testUseGraphic())
    return ywCanvasNewImgFromTexture(wid, x, y, texture, img_src_rect);
  return dummyCanvasAppendObj(wid, YCanvasImg, x, y);
}

static Entity *dummyCanvasNewText(Entity *wid, int x, int y, Entity *string)
{
  Entity *obj;

  if (testUseGraphic())
    return ywCanvasNewText(wid, x, y, string);
  if (!string)
    return NULL;
  obj = dummyCanvasAppendObj(wid, YCanvasString, x, y);
  yePushBack(obj, string, "str");
  return obj;
}

static Entity *dummyTextureNewImg(const char *path, Entity *size,
				  Entity *father, const char *name)
{
  Entity *ret;

  if (testUseGraphic())
    return ywTextureNewImg(path, size, father, name);
  ret = yeCreateArray(father, name);
  yeCreateInt(YCanvasTexture, ret, "canvas-type");
  return ret;
}

#define ywCanvasNewObj dummyCanvasNewObj
#define ywCanvasNewImgByPath dummyCanvasNewImgByPath
#define ywCanvasCreateYTexture dummyCanvasCreateYTexture
#define ywCanvasNewImgFromTexture dummyCanvasNewImgFromTexture
#define ywCanvasNewText dummyCanvasNewText
#define ywTextureNewImg dummyTextureNewImg

static void *moveImg(int n, union ycall_arg *args, int *types)
{
  Entity *wid = args[0].e;
  Entity *eve = args[1].e;
  static int i;
  Entity *pos;

  if (eve && (ywidEveType(eve) == YKEY_DOWN)) {

    ywCanvasStringSet(yeGet(wid, "song"), yeGet(yeGet(wid, "strings"), i));
    ++i;
    i = i % 3;
    if (ywidEveKey(eve) == Y_UP_KEY) {
      pos = ywPosCreate(0, -10, NULL, NULL);
      ywCanvasMoveObjByIdx(wid, 0, pos);
      yeDestroy(pos);
      return (void *)ACTION;
    }
    if (ywidEveKey(eve) == Y_DOWN_KEY) {
      pos = ywPosCreate(0, 10, NULL, NULL);
      ywCanvasMoveObjByIdx(wid, 0, pos);
      yeDestroy(pos);
      return (void *)ACTION;
    }
    if (ywidEveKey(eve) == Y_LEFT_KEY) {
      pos = ywPosCreate(-10, 0, NULL, NULL);
      ywCanvasMoveObjByIdx(wid, 0, pos);
      yeDestroy(pos);
      return (void *)ACTION;
    }
    if (ywidEveKey(eve) == Y_RIGHT_KEY) {
      pos = ywPosCreate(10, 0, NULL, NULL);
      ywCanvasMoveObjByIdx(wid, 0, pos);
      yeDestroy(pos);
      return (void *)ACTION;
    }
    // if r is press ywCanvasRemoveObj() on rectangles
    if (ywidEveKey(eve) == 'r') {
      ywCanvasRemoveObj(wid, yeGet(wid, "r-rm"));
      yeRemoveChildByStr(wid, "r-rm");
      return (void *)ACTION;
    }
    if (ywidEveKey(eve) == 't') {
      ywCanvasRemoveObj(wid, yeGet(wid, "R-rm"));
      yeRemoveChildByStr(wid, "R-rm");
      return (void *)ACTION;
    }
    if (ywidEveKey(eve) == '0') {
      printf("sara: %d\n",
	     ywCanvasObjectsCheckColisions(ywCanvasObjFromIdx(wid, 0),
					   ywCanvasObjFromIdx(wid, 1)));
      printf("floop square: %d\n",
	     ywCanvasObjectsCheckColisions(ywCanvasObjFromIdx(wid, 0),
					   ywCanvasObjFromIdx(wid, 2)));
      printf("text: %d\n",
	     ywCanvasObjectsCheckColisions(ywCanvasObjFromIdx(wid, 0),
					   ywCanvasObjFromIdx(wid, 3)));
      printf("rect: %d\n",
	     ywCanvasObjectsCheckColisions(ywCanvasObjFromIdx(wid, 0),
					   yeGet(wid, "r-rm")));
      return (void *)NOTHANDLE;
    }
  }
  return (void *)NOTHANDLE;
}

void testCanvasSdl2(void)
{
  yeInitMem();
  GameConfig cfg;
  Entity *canvas_example = yeCreateHash(NULL, NULL);
  Entity *actions;
  Entity *resources;
  Entity *resource;
  Entity *objs;
  Entity *obj;
  YWidgetState *wid;
  RenderType rt = testGameRenderType();
  int renderType = -1;
  int objCount;
  Entity *initialPos;

  g_assert(!ygInitGameConfig(&cfg, NULL, rt));
  g_assert(!ygInit(&cfg));

  if (rt == YNONE)
    g_assert(ywCanvasInit() >= 0);
  renderType = testInitNoGraphic("canvas");
  g_assert(renderType >= 0);

  ysRegistreNativeFunc("moveImg", moveImg);
  yeCreateString("canvas", canvas_example, "<type>");

  actions = yeCreateArray(canvas_example, "actions");
  yeCreateString("QuitOnKeyDown", actions, NULL);
  yeCreateString("moveImg", actions, NULL);

  resources = yeCreateArray(canvas_example, "resources");

  /* Background */
  yeCreateString("rgba: 180 40 200 255", canvas_example, "background");

  /* Load eye into resources */
  resource = yeCreateArray(resources, NULL);
  yeCreateString("tests/head.png", resource, "img");

  /* Load sara into resources */
  resource = yeCreateArray(resources, NULL);
  yeCreateString("tests/SaraFullSheet.png", resource, "img");
  ywRectCreateInts(0, 0, 50, 70, resource, "img-src-rect");

  resource = yeCreateArray(resources, NULL);
  yeCreateString("tests/Street.png", resource, "img");
  ywRectCreateInts(320, 512, 96, 96, resource, "img-src-rect");

  resource = yeCreateArray(resources, NULL);
  yeCreateString("ohh you touch my tralala !", resource, "text");

  Entity *strs = yeCreateArray(canvas_example, "strings");

  yeCreateString("SPAM SPAM SPAM SPAM", strs, NULL);
  yeCreateString("LOVELY SPAM !", strs, NULL);
  yeCreateString("WONDERFUL SPAM !!!", strs, NULL);

  /* Put eye into the canvas */
  objs = yeCreateArray(canvas_example, "objs");
  ywCanvasNewObj(canvas_example, 25, 40, 0);

  /* Put sara into the canvas */
  obj = ywCanvasNewObj(canvas_example, 70, 100, 1);
  ywCanvasRotate(obj, -90);
  ywCanvasForceSize(obj, ywSizeCreate(100, 200, canvas_example, "s0"));
  obj = ywCanvasNewObj(canvas_example, 470, 380, 2);
  ywCanvasForceSize(obj, ywSizeCreate(200, 200, canvas_example, "s1"));
  obj = ywCanvasNewObj(canvas_example, 200, 250, 3);
  ywCanvasRotate(obj, 45);

  /* textures */
  obj = ywCanvasNewImgByPath(canvas_example, 200, 250, "tests/hero.png");
  Entity *texture = ywCanvasCreateYTexture(obj, NULL, NULL);
  ywCanvasNewImgFromTexture(canvas_example, 300, 30, texture, NULL);
  Entity *rect = ywRectCreateInts(0, 0, 50, 40, NULL, NULL);
  ywCanvasNewImgFromTexture(canvas_example, 200, 70, texture, rect);

  resource = yeCreateArray(resources, NULL);
  yePushBack(resource, texture, "texture");
  ywRectCreateInts(0, 10, 50, 20, resource, "img-src-rect");
  ywCanvasNewObj(canvas_example, 20, 400, 4);

  yeDestroy(texture);
  yeDestroy(rect);

  texture = ywTextureNewImg("tests/bg.png", NULL, NULL, NULL);
  ywCanvasNewImgFromTexture(canvas_example, 360, 30, texture, NULL);
  yeDestroy(texture);

  rect = ywRectCreateInts(100, 60, 40, 40, NULL, NULL);
  texture = ywTextureNewImg("tests/Street.png", rect, NULL, NULL);
  printf("txt: %p\n", texture);
  ywCanvasNewImgFromTexture(canvas_example, 400, 30, texture, NULL);
  yeMultDestroy(texture, rect);


  /* rects */
  obj = yeCreateArray(objs, NULL);
  yeCreateInt(YCanvasRect, obj, NULL);
  ywPosCreateInts(400, 250, obj, NULL);
  rect = yeCreateArray(obj, "rect");

  ywSizeCreate(200, 10, rect, NULL);
  yeCreateString("rgba: 180 0 0 160", rect, NULL);
  yePushBack(canvas_example, obj, "r-rm");

  yePushBack(canvas_example,
	     ywCanvasNewRect(canvas_example, 100, 250, rect),
	     "R-rm");
  ywCanvasForceSize(yeGet(canvas_example, "r-rm"),
		    ywSizeCreate(50, 50, canvas_example, "s2"));
  yePushBack(canvas_example,
	     ywCanvasNewText(canvas_example, 100, 300, yeGet(strs, 0)),
	     "song");

  wid = ywidNewWidget(canvas_example, NULL);
  g_assert(wid);
  ywidSetMainWid(wid);
  objCount = yeLen(objs);
  initialPos = yeCreateArray(NULL, NULL);
  YE_ARRAY_FOREACH(objs, o)
    ywPosCreateInts(ywPosX(ywCanvasObjPos(o)), ywPosY(ywCanvasObjPos(o)),
		    initialPos, NULL);

  ywSetTurnLengthOverwrite(Y_REQUEST_ANIMATION_FRAME);
  testPushReplayKey(wid, Y_ESC_KEY);
  testPushReplayKey(wid, Y_RIGHT_KEY);

  ygDoLoop();

  g_assert_cmpint(testRenderCount, >, 0);
  testCanvasAssertObjects(objs, objCount);
  {
    int i = 0;

    YE_ARRAY_FOREACH(objs, o) {
      Entity *p = yeGet(initialPos, i);
      int ex = ywPosX(p);
      int ey = ywPosY(p);

      if (i == 0) {
	ex = 35;
	ey = 40;
      }
      g_assert_cmpint(ywCanvasObjPosX(o), ==, ex);
      g_assert_cmpint(ywCanvasObjPosY(o), ==, ey);
      ++i;
    }
  }
  yeDestroy(initialPos);

  ywSetTurnLengthOverwrite(-2);
  ywidSetMainWid(NULL);
  ywidSetMainWid(NULL);
  ywidRemoveRender(renderType);
  if (rt == YNONE)
    ywCanvasEnd();
  yeDestroy(canvas_example);
  ygEnd();
  ygCleanGameConfig(&cfg);
}

void testCanvasMergable(void)
{
	yeInitMem();
	GameConfig cfg;
	Entity *canvas_example = yeCreateArray(NULL, NULL);
	Entity *actions;
	YWidgetState *wid;

	g_assert(!ygInitGameConfig(&cfg, NULL, YSDL2));
	g_assert(!ygInit(&cfg));

	yeCreateString("canvas", canvas_example, "<type>");
	actions = yeCreateArray(canvas_example, "actions");
	yeCreateString("QuitOnKeyDown", actions, NULL);
	yeCreateInt(1, canvas_example, "mergable");

	wid = ywidNewWidget(canvas_example, NULL);
	g_assert(wid);

	ywCanvasNewImgByPath(canvas_example, 200, 250, "tests/hero.png");
	ywCanvasNewImgByPath(canvas_example, 10, 20, "tests/hero.png");
	ywidSetMainWid(wid);
	ygDoLoop();
	ygEnd();
	ygCleanGameConfig(&cfg);
}

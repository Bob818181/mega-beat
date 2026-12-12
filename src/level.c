#include "level.h"
#include "camera.h"
#include "resources.h"

static Map* bgA;

void level_init(void)
{
    VDP_loadTileSet(&ts_bg, TILE_USER_INDEX, DMA);
    PAL_setColors(0, pal_bg.data, 32, DMA);
    bgA = MAP_create(&map_bg, BG_A, TILE_ATTR_FULL(PAL0, FALSE, FALSE, FALSE, TILE_USER_INDEX));
    MAP_scrollToEx(bgA, 0, 0, TRUE);
    VDP_setBackgroundColor(1);
}

void level_update(void)
{
    MAP_scrollTo(bgA, cameraX, 0);
}

void level_release(void)
{
    MAP_release(bgA);
    bgA = NULL;
}

s16 level_width(void)
{
    return map_bg.w * 128;      /* MapDefinition.w e' in blocchi da 128 pixel */
}

u16 level_tileEnd(void)
{
    return TILE_USER_INDEX + ts_bg.numTile;
}

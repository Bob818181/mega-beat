#include "hud.h"

/* Una riga di 16 tile, ognuno pieno del colore i della palette 1: verifica visiva di CRAM e VRAM. */
void hud_drawPaletteTest(u16 row)
{
    static const u16 ramp[16] = {
        0x000, 0x002, 0x004, 0x006, 0x008, 0x00A, 0x00C, 0x00E,
        0x02E, 0x04E, 0x06E, 0x08E, 0x0AE, 0x0CE, 0x0EE, 0xEEE
    };
    u32 tile[8];
    PAL_setColors(16, ramp, 16, CPU);
    for (u16 i = 0; i < 16; i++) {
        u32 v = (u32)i * 0x11111111UL;
        for (u16 k = 0; k < 8; k++) tile[k] = v;
        VDP_loadTileData(tile, TILE_USER_INDEX + i, 1, CPU);
        VDP_setTileMapXY(BG_A, TILE_ATTR_FULL(PAL1, FALSE, FALSE, FALSE, TILE_USER_INDEX + i), 12 + i, row);
    }
}

#include "game.h"
#include "input.h"
#include "audio.h"
#include "hud.h"

__attribute__((used)) volatile u32 gameFrame;
__attribute__((used)) volatile u16 gameBootOk;

static GameState state;

static void enter(GameState s)
{
    state = s;
    VDP_clearPlane(BG_A, TRUE);
    if (s == GS_BOOT_TEST) {
        VDP_drawText("MEGA BEAT", 15, 6);
        VDP_drawText("VERSIONE " GAME_VERSION " - FASE 2", 11, 8);
        VDP_drawText("M68000  H40 320x224  SGDK", 7, 11);
        VDP_drawText("FRAME", 7, 14);
        VDP_drawText("TASTI", 7, 16);
        hud_drawPaletteTest(20);
    }
}

void game_init(void)
{
    gameFrame = 0;
    enter(GS_BOOT_TEST);
    gameBootOk = 0xB007;
}

static void bootTestUpdate(void)
{
    char buf[12];
    uintToStr((u32)gameFrame, buf, 7);
    VDP_drawText(buf, 14, 14);

    static const char names[] = "UDLRBCAS";
    char keys[9];
    for (u16 i = 0; i < 8; i++)
        keys[i] = (pad1.held & (1 << i)) ? names[i] : '.';
    keys[8] = 0;
    VDP_drawText(keys, 14, 16);

    if (pad1.pressed & (BUTTON_A | BUTTON_B | BUTTON_C)) audio_playTestBeep();
}

void game_update(void)
{
    gameFrame++;
    input_update();
    switch (state) {
        case GS_BOOT_TEST: bootTestUpdate(); break;
        default: break;
    }
    audio_update();
}

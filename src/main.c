/*
 * MEGA BEAT - beat 'em up originale per Sega Mega Drive / Genesis (SGDK).
 * main.c: inizializzazione dell'hardware e ciclo principale (un'iterazione per frame).
 */
#include "defs.h"
#include "game.h"
#include "input.h"
#include "audio.h"

int main(bool hardReset)
{
    if (!hardReset) SYS_hardReset();

    VDP_setScreenWidth320();
    VDP_setScreenHeight224();
    SPR_initEx(640);            /* VRAM riservata agli sprite (tile): protagonista + 2 nemici + ombre + effetti */
    input_init();
    audio_init();
    game_init();

    while (TRUE) {
        game_update();
        SYS_doVBlankProcess();
    }
    return 0;
}

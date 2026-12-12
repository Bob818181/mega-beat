/* MEGA BEAT - flusso del gioco (macchina a stati principale) */
#ifndef GAME_H
#define GAME_H

#include "defs.h"

typedef enum {
    GS_TITLE = 0,       /* (fase 5) */
    GS_PLAY,
} GameState;

extern volatile u32 gameFrame;   /* contatore dei frame, letto anche dai test automatici */
extern volatile u16 gameBootOk;  /* 0xB007 quando l'inizializzazione e' completa */

void game_init(void);
void game_update(void);  /* un frame di logica + disegno */

#endif

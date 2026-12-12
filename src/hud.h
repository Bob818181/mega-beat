/* MEGA BEAT - HUD sul piano window (3 righe in alto): nome, vite, salute, punteggio, salute del nemico */
#ifndef HUD_H
#define HUD_H

#include "defs.h"
#include "entity.h"

#define HUD_ROWS 3

void hud_init(u16 firstTile);                      /* firstTile: dove caricare i tile dell'HUD */
void hud_update(u8 lives, const Entity* enemy);   /* ridisegna solo cio' che e' cambiato */
void hud_message(const char* line1, const char* line2);   /* schermo scuro con messaggio (window a tutto schermo) */
void hud_clearMessage(void);                              /* torna all'HUD di 3 righe */

#endif

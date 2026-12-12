/* MEGA BEAT - livello: fondale a piani (A = strada, B = lontano), limiti del pavimento */
#ifndef LEVEL_H
#define LEVEL_H

#include "defs.h"

#define FLOOR_Y_MIN   132     /* riga dei piedi piu' lontana (bordo del marciapiede vicino ai muri) */
#define FLOOR_Y_MAX   216     /* riga dei piedi piu' vicina */

void level_init(void);        /* carica tile, mappa e palette 0-1 */
void level_update(void);      /* applica lo scorrimento della telecamera */
void level_release(void);
s16 level_width(void);
u16 level_tileEnd(void);      /* primo indice VRAM libero dopo i tile del fondale */

#endif

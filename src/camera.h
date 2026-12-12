/* MEGA BEAT - telecamera orizzontale e scorrimento dei piani */
#ifndef CAMERA_H
#define CAMERA_H

#include "defs.h"

extern s16 cameraX;          /* bordo sinistro dello schermo in pixel del livello */

void camera_init(s16 levelWidth);
void camera_follow(s16 targetX);     /* segue un punto (il protagonista), senza tornare indietro */
void camera_lock(s16 maxX);          /* limite destro temporaneo (ondate di nemici) */

#endif

/* MEGA BEAT - collisioni tra rettangoli nello spazio del beat 'em up (x, profondita' y, altezza z) */
#ifndef COLLISION_H
#define COLLISION_H

#include "entity.h"

#define DEPTH_TOLERANCE  10   /* due entita' si toccano se le loro y distano al massimo cosi' (pixel) */

/* TRUE se il box a di ea tocca il box b di eb (stessa fascia di profondita' e rettangoli sovrapposti). */
bool collision_boxes(const Entity* ea, const HitBox* a, const Entity* eb, const HitBox* b);

#endif

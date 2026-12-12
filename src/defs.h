/* MEGA BEAT - costanti e tipi comuni */
#ifndef DEFS_H
#define DEFS_H

#include <genesis.h>

#define GAME_VERSION   "0.1"

#define SCREEN_W       320
#define SCREEN_H       224

/* Virgola fissa 28.4: 1 pixel = 16 unita'. Posizioni e velocita' sono sempre in virgola fissa. */
typedef s32 fix32p;
#define FP_SHIFT       4
#define FP(v)          ((fix32p)(v) << FP_SHIFT)
#define FP_INT(v)      ((s16)((v) >> FP_SHIFT))

#endif

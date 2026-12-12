/* MEGA BEAT - protagonista: macchina a stati, movimento in 8 direzioni, attacchi (fase 3) */
#ifndef PLAYER_H
#define PLAYER_H

#include "entity.h"

typedef enum {
    PS_IDLE = 0, PS_WALK, PS_PUNCH, PS_KICK, PS_JUMP, PS_HURT, PS_KO
} PlayerState;

extern Entity player;

void player_init(s16 x, s16 y);
void player_update(void);

#endif

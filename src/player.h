/* MEGA BEAT - protagonista: macchina a stati, movimento in 8 direzioni, salto, attacchi */
#ifndef PLAYER_H
#define PLAYER_H

#include "entity.h"

typedef enum {
    PS_IDLE = 0, PS_WALK, PS_PUNCH1, PS_PUNCH2, PS_KICK, PS_JUMP, PS_HURT, PS_KO
} PlayerState;

extern Entity player;

void player_init(s16 x, s16 y);
void player_update(void);          /* logica: input -> stato -> movimento */
void player_draw(void);            /* posiziona sprite e ombra rispetto alla telecamera */
void player_hurt(s16 damage, s8 fromDir);
void player_respawn(void);         /* vita successiva: salute piena e invulnerabilita' */

#endif

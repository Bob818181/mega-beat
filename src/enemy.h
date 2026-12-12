/* MEGA BEAT - nemici controllati dalla CPU: avvicinamento, attacco, reazione ai colpi (fase 4) */
#ifndef ENEMY_H
#define ENEMY_H

#include "entity.h"

#define MAX_ENEMIES  3

typedef enum {
    ES_IDLE = 0, ES_APPROACH, ES_ATTACK, ES_HURT, ES_KNOCKDOWN, ES_KO
} EnemyState;

extern Entity enemies[MAX_ENEMIES];

void enemy_initAll(void);
void enemy_updateAll(void);

#endif

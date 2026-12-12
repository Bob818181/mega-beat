/* MEGA BEAT - nemici controllati dalla CPU: avvicinamento, attacco, reazione ai colpi, sconfitta */
#ifndef ENEMY_H
#define ENEMY_H

#include "entity.h"

#define MAX_ENEMIES  2

typedef enum {
    ES_IDLE = 0,        /* pausa prima della prossima decisione */
    ES_APPROACH,        /* raggiunge una posizione di attacco accanto al protagonista */
    ES_ATTACK,          /* carica (telegrafata) e colpisce */
    ES_HURT,            /* stordito da un colpo */
    ES_KNOCKDOWN,       /* in volo dopo un colpo che atterra */
    ES_DOWN,            /* a terra */
    ES_RISE,            /* si rialza (invulnerabile) */
    ES_DEAD             /* sconfitto: lampeggia e sparisce */
} EnemyState;

extern Entity enemies[MAX_ENEMIES];

void enemy_initAll(void);
bool enemy_spawn(s16 x, s16 y);            /* FALSE se non ci sono posti liberi */
void enemy_updateAll(void);
void enemy_drawAll(void);
void enemy_hit(Entity* e, u8 attack, s8 dir);
u16 enemy_countAlive(void);
Entity* enemy_lastHit(void);               /* ultimo nemico colpito (per l'HUD), o NULL */

#endif

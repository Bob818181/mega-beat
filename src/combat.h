/* MEGA BEAT - combattimento: tabella degli attacchi, hitbox/hurtbox, danni, effetti d'impatto, punteggio */
#ifndef COMBAT_H
#define COMBAT_H

#include "entity.h"

enum {
    ATK_PUNCH1 = 0, ATK_PUNCH2, ATK_KICK, ATK_JUMPKICK, ATK_ENEMY_PUNCH,
    NUM_ATTACKS,
    ATK_NONE = 0xFF
};

typedef struct {
    u8 start, end;      /* frame dello stato in cui la hitbox e' attiva (compresi) */
    HitBox box;         /* hitbox rispetto ai piedi dell'attaccante, verso destra */
    u8 damage;
    u8 knockdown;       /* atterra il bersaglio */
    u8 airborne;        /* attivo mentre l'attaccante e' in aria (stateTime ignorato dopo start) */
} AttackDef;

extern const AttackDef attacks[NUM_ATTACKS];
extern const HitBox hurtBody;       /* hurtbox del corpo per i personaggi da 96 px */
extern volatile u32 score;
extern u8 hitstop;                  /* frame di fermo immagine dopo un colpo */

void combat_init(void);
void combat_startAttack(Entity* e, u8 atk);
/* TRUE se l'attacco in corso di a colpisce b in questo frame (al massimo una volta per attacco) */
bool combat_tryHit(Entity* a, Entity* b);
void combat_addScore(u16 points);
void combat_effectsUpdate(void);    /* anima le scintille d'impatto */

#endif

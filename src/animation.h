/* MEGA BEAT - animazioni guidate da tabelle (durata per fotogramma, fotogrammi di colpo) */
#ifndef ANIMATION_H
#define ANIMATION_H

#include "entity.h"

#define ANIM_LOOP   0x01

typedef struct {
    u8 numFrames;
    u8 flags;                /* ANIM_LOOP */
    const u8* durations;     /* frame di gioco per ogni fotogramma */
} AnimDef;

/* Imposta l'animazione (riparte da capo solo se cambia o se restart). */
void anim_set(Entity* e, u8 anim, bool restart);
/* Avanza di un frame; restituisce TRUE quando un'animazione non ciclica e' finita. */
bool anim_update(Entity* e, const AnimDef* defs);
/* Copia animazione e fotogramma correnti sullo sprite hardware. */
void anim_apply(Entity* e);

#endif

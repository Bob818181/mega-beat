#include "combat.h"
#include "collision.h"
#include "camera.h"
#include "audio.h"
#include "resources.h"

/*                         start end   hitbox {dx, dz, w, h}   danno atterra aria */
const AttackDef attacks[NUM_ATTACKS] = {
    [ATK_PUNCH1]      = {   4,   7, { 10, 56, 34, 16 },   6,  0, 0 },
    [ATK_PUNCH2]      = {   5,   8, { 10, 52, 38, 18 },   8,  0, 0 },
    [ATK_KICK]        = {   6,  11, {  8, 30, 46, 18 },  14,  1, 0 },
    [ATK_JUMPKICK]    = {   2, 255, {  4, 12, 44, 30 },  14,  1, 1 },
    [ATK_ENEMY_PUNCH] = {  12,  15, { 10, 54, 34, 18 },   8,  0, 0 },
};

/* corpo: largo 28 px centrato sui piedi, alto 88 px */
const HitBox hurtBody = { -14, 0, 28, 88 };

__attribute__((used)) volatile u32 score;
u8 hitstop;

#define NUM_SPARKS 2
static Sprite* sparks[NUM_SPARKS];
static u8 sparkTime[NUM_SPARKS];
static s16 sparkX[NUM_SPARKS], sparkY[NUM_SPARKS];
static u8 nextSpark;

void combat_init(void)
{
    score = 0;
    hitstop = 0;
    for (u16 i = 0; i < NUM_SPARKS; i++) {
        sparks[i] = SPR_addSprite(&spr_spark, -64, -64, TILE_ATTR(PAL2, TRUE, FALSE, FALSE));
        SPR_setVisibility(sparks[i], HIDDEN);
        SPR_setDepth(sparks[i], SPR_MIN_DEPTH);
        sparkTime[i] = 0;
    }
}

void combat_startAttack(Entity* e, u8 atk)
{
    e->attack = atk;
    e->hitDone = 0;
}

static void spawnSpark(s16 x, s16 y)
{
    u16 i = nextSpark;
    nextSpark = (nextSpark + 1) % NUM_SPARKS;
    sparkX[i] = x; sparkY[i] = y;
    sparkTime[i] = 1;
    SPR_setFrame(sparks[i], 0);
    SPR_setVisibility(sparks[i], VISIBLE);
}

bool combat_tryHit(Entity* a, Entity* b)
{
    if (a->attack == ATK_NONE || a->hitDone || b->invul) return FALSE;
    const AttackDef* d = &attacks[a->attack];
    if (a->stateTime < d->start) return FALSE;
    if (!d->airborne && a->stateTime > d->end) return FALSE;
    if (!collision_boxes(a, &d->box, b, &hurtBody)) return FALSE;
    a->hitDone = 1;
    hitstop = d->knockdown ? 6 : 4;
    /* scintilla nel punto di contatto: davanti all'attaccante, all'altezza della hitbox */
    s16 hx = FP_INT(a->x) + a->facing * (d->box.dx + d->box.w - 6);
    s16 hz = FP_INT(a->z) + d->box.dz + d->box.h / 2;
    spawnSpark(hx, FP_INT(b->y) - hz);
    audio_playHit(d->knockdown);
    return TRUE;
}

void combat_addScore(u16 points)
{
    score += points;
}

void combat_effectsUpdate(void)
{
    for (u16 i = 0; i < NUM_SPARKS; i++) {
        if (!sparkTime[i]) continue;
        u16 f = (sparkTime[i] - 1) / 3;           /* 4 fotogrammi da 3 frame */
        if (f >= 4) { sparkTime[i] = 0; SPR_setVisibility(sparks[i], HIDDEN); continue; }
        SPR_setFrame(sparks[i], f);
        SPR_setPosition(sparks[i], sparkX[i] - cameraX - 16, sparkY[i] - 16);
        sparkTime[i]++;
    }
}

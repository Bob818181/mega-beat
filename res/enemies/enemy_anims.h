/* generato da tools/build_sprites.py da enemy.json: non modificare */
/* includere dopo animation.h (AnimDef) */
#ifndef ENEMY_ANIMS_H
#define ENEMY_ANIMS_H

#define ENEMY_FRAME_W 96
#define ENEMY_FRAME_H 104

#define ENEMY_ANIM_IDLE 0
#define ENEMY_ANIM_WALK 1
#define ENEMY_ANIM_PUNCH 2
#define ENEMY_ANIM_HURT 3
#define ENEMY_ANIM_KO 4
#define ENEMY_NUM_ANIMS 5

static const u8 enemy_dur_idle[] = { 60 };
static const u8 enemy_dur_walk[] = { 60 };
static const u8 enemy_dur_punch[] = { 30 };
static const u8 enemy_dur_hurt[] = { 16 };
static const u8 enemy_dur_ko[] = { 60 };

static const AnimDef enemy_anims[ENEMY_NUM_ANIMS] = {
    { 1, ANIM_LOOP, enemy_dur_idle },
    { 1, ANIM_LOOP, enemy_dur_walk },
    { 1, 0, enemy_dur_punch },
    { 1, 0, enemy_dur_hurt },
    { 1, 0, enemy_dur_ko },
};

#endif

/* generato da tools/build_sprites.py da hero.json: non modificare */
/* includere dopo animation.h (AnimDef) */
#ifndef HERO_ANIMS_H
#define HERO_ANIMS_H

#define HERO_FRAME_W 96
#define HERO_FRAME_H 104

#define HERO_ANIM_IDLE 0
#define HERO_ANIM_WALK 1
#define HERO_ANIM_PUNCH1 2
#define HERO_ANIM_PUNCH2 3
#define HERO_ANIM_KICK 4
#define HERO_ANIM_JUMP 5
#define HERO_ANIM_JUMPKICK 6
#define HERO_ANIM_HURT 7
#define HERO_ANIM_KO 8
#define HERO_NUM_ANIMS 9

static const u8 hero_dur_idle[] = { 60 };
static const u8 hero_dur_walk[] = { 7, 7, 7, 7, 7, 7 };
static const u8 hero_dur_punch1[] = { 14 };
static const u8 hero_dur_punch2[] = { 16 };
static const u8 hero_dur_kick[] = { 20 };
static const u8 hero_dur_jump[] = { 60 };
static const u8 hero_dur_jumpkick[] = { 60 };
static const u8 hero_dur_hurt[] = { 18 };
static const u8 hero_dur_ko[] = { 60 };

static const AnimDef hero_anims[HERO_NUM_ANIMS] = {
    { 1, ANIM_LOOP, hero_dur_idle },
    { 6, ANIM_LOOP, hero_dur_walk },
    { 1, 0, hero_dur_punch1 },
    { 1, 0, hero_dur_punch2 },
    { 1, 0, hero_dur_kick },
    { 1, ANIM_LOOP, hero_dur_jump },
    { 1, ANIM_LOOP, hero_dur_jumpkick },
    { 1, 0, hero_dur_hurt },
    { 1, 0, hero_dur_ko },
};

#endif

#include "enemy.h"
#include "player.h"
#include "combat.h"
#include "animation.h"
#include "camera.h"
#include "level.h"
#include "resources.h"
#include "player/hero_anims.h"   /* PROVVISORIO: il nemico usa il corpo del protagonista ricolorato */

#define ENEMY_HP        40
#define WALK_VX         14
#define WALK_VY         9
#define ATTACK_DIST     40       /* distanza orizzontale dal protagonista per attaccare */
#define HURT_TIME       16
#define DOWN_TIME       50
#define RISE_TIME       16
#define DEAD_TIME       70
#define GRAVITY         6

__attribute__((used)) Entity enemies[MAX_ENEMIES];
static Entity* lastHit;

/* palette provvisoria: stessi indici del protagonista, materiali ricolorati
 * (pelle chiara, gilet arancione, pantaloni blu scuro, berretto nero) */
static const u16 enemyPal[16] = {
    0x000,
    RGB3_3_3_TO_VDPCOLOR(1, 0, 0), RGB3_3_3_TO_VDPCOLOR(1, 1, 1), RGB3_3_3_TO_VDPCOLOR(4, 2, 2),
    RGB3_3_3_TO_VDPCOLOR(5, 3, 2), RGB3_3_3_TO_VDPCOLOR(6, 4, 3), RGB3_3_3_TO_VDPCOLOR(7, 5, 4),
    RGB3_3_3_TO_VDPCOLOR(4, 1, 0), RGB3_3_3_TO_VDPCOLOR(6, 2, 0), RGB3_3_3_TO_VDPCOLOR(7, 4, 0),
    RGB3_3_3_TO_VDPCOLOR(7, 7, 1), RGB3_3_3_TO_VDPCOLOR(0, 0, 1), RGB3_3_3_TO_VDPCOLOR(1, 1, 2),
    RGB3_3_3_TO_VDPCOLOR(1, 2, 3), RGB3_3_3_TO_VDPCOLOR(2, 3, 4), RGB3_3_3_TO_VDPCOLOR(6, 6, 6),
};

static void setState(Entity* e, u8 s, u8 anim)
{
    e->state = s;
    e->stateTime = 0;
    anim_set(e, anim, TRUE);
    if (s != ES_ATTACK) e->attack = ATK_NONE;
}

void enemy_initAll(void)
{
    memset(enemies, 0, sizeof(enemies));
    lastHit = NULL;
    PAL_setColors(48, enemyPal, 16, DMA);
    for (u16 i = 0; i < MAX_ENEMIES; i++) {
        Entity* e = &enemies[i];
        e->kind = ENT_ENEMY;
        e->attack = ATK_NONE;
        e->spr = SPR_addSprite(&spr_hero, -128, -128, TILE_ATTR(PAL3, FALSE, FALSE, FALSE));
        e->shadow = SPR_addSprite(&spr_shadow, -128, -128, TILE_ATTR(PAL2, FALSE, FALSE, FALSE));
        SPR_setDepth(e->shadow, SPR_MAX_DEPTH);
        SPR_setVisibility(e->spr, HIDDEN);
        SPR_setVisibility(e->shadow, HIDDEN);
    }
}

bool enemy_spawn(s16 x, s16 y)
{
    for (u16 i = 0; i < MAX_ENEMIES; i++) {
        Entity* e = &enemies[i];
        if (e->active) continue;
        e->active = 1;
        e->x = FP(x); e->y = FP(y); e->z = 0;
        e->vx = e->vy = e->vz = 0;
        e->hp = e->maxHp = ENEMY_HP;
        e->facing = (x > FP_INT(player.x)) ? -1 : 1;
        e->invul = 0; e->combo = 0;
        e->timer = 20 + (random() & 31);
        setState(e, ES_IDLE, HERO_ANIM_IDLE);
        SPR_setVisibility(e->spr, VISIBLE);
        SPR_setVisibility(e->shadow, VISIBLE);
        return TRUE;
    }
    return FALSE;
}

u16 enemy_countAlive(void)
{
    u16 n = 0;
    for (u16 i = 0; i < MAX_ENEMIES; i++) if (enemies[i].active) n++;
    return n;
}

Entity* enemy_lastHit(void) { return lastHit; }

void enemy_hit(Entity* e, u8 attack, s8 dir)
{
    const AttackDef* d = &attacks[attack];
    lastHit = e;
    e->hp -= d->damage;
    e->facing = -dir;
    e->combo++;
    combat_addScore(d->damage * 10);
    /* atterrato da un colpo forte, dal terzo colpo di fila o se la salute e' finita */
    if (d->knockdown || e->combo >= 4 || e->hp <= 0 || e->z > 0) {
        e->vx = dir * 30;
        e->vz = 60;
        e->vy = 0;
        e->combo = 0;
        e->invul = 255;                  /* non colpibile finche' non si rialza */
        setState(e, ES_KNOCKDOWN, HERO_ANIM_KO);
    } else {
        e->vx = dir * 10;                /* piccola spinta all'indietro */
        e->vy = 0;
        setState(e, ES_HURT, HERO_ANIM_HURT);
    }
}

/* punto di attacco: accanto al protagonista, dal lato in cui si trova gia' il nemico */
static void approach(Entity* e)
{
    s16 px = FP_INT(player.x), py = FP_INT(player.y);
    s16 ex = FP_INT(e->x), ey = FP_INT(e->y);
    s16 side = (ex < px) ? -1 : 1;
    /* se dal suo lato non c'e' spazio sullo schermo, gira dall'altra parte */
    if (side < 0 && px - ATTACK_DIST < cameraX + 24) side = 1;
    if (side > 0 && px + ATTACK_DIST > cameraX + SCREEN_W - 24) side = -1;
    s16 tx = px + side * ATTACK_DIST, ty = py;
    /* due nemici non si mettono nello stesso punto */
    if (e == &enemies[1] && enemies[0].active) ty += (py < FLOOR_Y_MAX - 20) ? 12 : -12;
    s16 dx = tx - ex, dy = ty - ey;
    e->vx = (dx > 3) ? WALK_VX : (dx < -3) ? -WALK_VX : 0;
    e->vy = (dy > 2) ? WALK_VY : (dy < -2) ? -WALK_VY : 0;
    e->facing = (px > ex) ? 1 : -1;
    if (!e->vx && !e->vy) {
        e->timer = 8 + (random() & 15);
        setState(e, ES_IDLE, HERO_ANIM_IDLE);
    } else if (e->anim != HERO_ANIM_WALK) anim_set(e, HERO_ANIM_WALK, TRUE);
}

static bool inAttackRange(Entity* e)
{
    s16 dx = FP_INT(player.x) - FP_INT(e->x), dy = FP_INT(player.y) - FP_INT(e->y);
    if (dx < 0) dx = -dx;
    if (dy < 0) dy = -dy;
    return dx <= ATTACK_DIST + 10 && dy <= 6 && player.state != PS_KO;
}

static void updateOne(Entity* e)
{
    bool animDone = anim_update(e, hero_anims);
    e->stateTime++;
    if (e->invul && e->invul != 255) e->invul--;

    switch (e->state) {
        case ES_IDLE:
            e->vx = e->vy = 0;
            if (--e->timer <= 0) {
                if (inAttackRange(e)) {
                    e->facing = (FP_INT(player.x) > FP_INT(e->x)) ? 1 : -1;
                    setState(e, ES_ATTACK, HERO_ANIM_PUNCH1);
                    combat_startAttack(e, ATK_ENEMY_PUNCH);
                } else setState(e, ES_APPROACH, HERO_ANIM_WALK);
            }
            break;
        case ES_APPROACH:
            approach(e);
            break;
        case ES_ATTACK:
            e->vx = e->vy = 0;
            if (e->stateTime >= 30) { e->timer = 30 + (random() & 31); setState(e, ES_IDLE, HERO_ANIM_IDLE); }
            break;
        case ES_HURT:
            e->vx -= (e->vx > 0) ? 1 : (e->vx < 0) ? -1 : 0;
            if (e->stateTime >= HURT_TIME) {
                e->combo = 0;
                e->timer = 10;
                setState(e, ES_IDLE, HERO_ANIM_IDLE);
            }
            break;
        case ES_KNOCKDOWN:
            e->z += e->vz;
            e->vz -= GRAVITY;
            if (e->z <= 0) {
                e->z = 0; e->vz = 0; e->vx = 0;
                if (e->hp <= 0) { setState(e, ES_DEAD, HERO_ANIM_KO); combat_addScore(500); }
                else setState(e, ES_DOWN, HERO_ANIM_KO);
            }
            break;
        case ES_DOWN:
            if (e->stateTime >= DOWN_TIME) setState(e, ES_RISE, HERO_ANIM_IDLE);
            break;
        case ES_RISE:
            if (e->stateTime >= RISE_TIME) {
                if (inAttackRange(e)) {
                    /* attacco al risveglio: resta invulnerabile fino al colpo, chi gli sta addosso rischia */
                    e->facing = (FP_INT(player.x) > FP_INT(e->x)) ? 1 : -1;
                    e->invul = attacks[ATK_ENEMY_PUNCH].start + 1;
                    setState(e, ES_ATTACK, HERO_ANIM_PUNCH1);
                    combat_startAttack(e, ATK_ENEMY_PUNCH);
                } else {
                    e->invul = 20;       /* breve invulnerabilita' dopo essersi rialzato */
                    e->timer = 10;
                    setState(e, ES_IDLE, HERO_ANIM_IDLE);
                }
            }
            break;
        case ES_DEAD:
            if (e->stateTime >= DEAD_TIME) {
                e->active = 0;
                if (lastHit == e) lastHit = NULL;
                SPR_setVisibility(e->spr, HIDDEN);
                SPR_setVisibility(e->shadow, HIDDEN);
                return;
            }
            break;
    }
    (void)animDone;

    e->x += e->vx;
    e->y += e->vy;
    if (e->y < FP(FLOOR_Y_MIN)) e->y = FP(FLOOR_Y_MIN);
    if (e->y > FP(FLOOR_Y_MAX)) e->y = FP(FLOOR_Y_MAX);
    /* durante il volo non escono dallo schermo */
    if (e->state == ES_KNOCKDOWN) {
        if (e->x < FP(cameraX + 16)) e->x = FP(cameraX + 16);
        if (e->x > FP(cameraX + SCREEN_W - 16)) e->x = FP(cameraX + SCREEN_W - 16);
    }
}

void enemy_updateAll(void)
{
    for (u16 i = 0; i < MAX_ENEMIES; i++)
        if (enemies[i].active) updateOne(&enemies[i]);
}

void enemy_drawAll(void)
{
    for (u16 i = 0; i < MAX_ENEMIES; i++) {
        Entity* e = &enemies[i];
        if (!e->active) continue;
        s16 sx = FP_INT(e->x) - cameraX, sy = FP_INT(e->y);
        /* a terra e sconfitto: piu' basso (provvisorio finche' non c'e' il fotogramma sdraiato) */
        SPR_setPosition(e->spr, sx - HERO_FRAME_W / 2, sy - FP_INT(e->z) - (HERO_FRAME_H - 1));
        SPR_setHFlip(e->spr, e->facing < 0);
        SPR_setDepth(e->spr, -sy);
        anim_apply(e);
        bool blink = (e->state == ES_DEAD && (e->stateTime & 4)) || (e->state == ES_RISE && (e->stateTime & 2));
        SPR_setVisibility(e->spr, blink ? HIDDEN : VISIBLE);
        SPR_setPosition(e->shadow, sx - 16, sy - 4);
    }
}

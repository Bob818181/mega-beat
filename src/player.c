#include "player.h"
#include "input.h"
#include "animation.h"
#include "camera.h"
#include "level.h"
#include "audio.h"
#include "resources.h"
#include "combat.h"
#include "player/hero_anims.h"

/* velocita' in virgola fissa (16 = 1 pixel per frame) */
#define WALK_VX       24        /* 1,5 px/frame */
#define WALK_VY       14        /* profondita' piu' lenta: sensazione di prospettiva */
#define JUMP_VZ       96        /* spinta verticale del salto */
#define JUMP_VX       28
#define GRAVITY       6
#define COMBO_WINDOW  6         /* dal frame 6 del primo pugno si puo' concatenare il secondo */
#define HURT_TIME     18
#define INVUL_TIME    60
#define SCREEN_MARGIN 20

__attribute__((used)) Entity player;
static u8 comboQueued;          /* B premuto durante il primo pugno */
static u8 airAttack;            /* calcio volante gia' usato in questo salto */

static void setState(u8 s, u8 anim)
{
    player.state = s;
    player.stateTime = 0;
    player.attack = ATK_NONE;
    anim_set(&player, anim, TRUE);
}

static void attack(u8 s, u8 anim, u8 atk)
{
    player.vx = player.vy = 0;
    comboQueued = 0;
    setState(s, anim);
    combat_startAttack(&player, atk);
    audio_playSwing();
}

void player_init(s16 x, s16 y)
{
    memset(&player, 0, sizeof(player));
    player.kind = ENT_PLAYER;
    player.x = FP(x);
    player.y = FP(y);
    player.facing = 1;
    player.maxHp = player.hp = 100;
    player.attack = ATK_NONE;
    player.active = 1;
    player.spr = SPR_addSprite(&spr_hero, 0, 0, TILE_ATTR(PAL2, FALSE, FALSE, FALSE));
    player.shadow = SPR_addSprite(&spr_shadow, 0, 0, TILE_ATTR(PAL2, FALSE, FALSE, FALSE));
    SPR_setDepth(player.shadow, SPR_MAX_DEPTH);
    PAL_setPalette(PAL2, spr_hero.palette->data, DMA);
    setState(PS_IDLE, HERO_ANIM_IDLE);
}

void player_hurt(s16 damage, s8 fromDir)
{
    if (player.invul || player.state == PS_KO) return;
    player.hp -= damage;
    player.facing = -fromDir;
    player.vx = player.vy = 0;
    player.invul = INVUL_TIME;
    if (player.hp <= 0) {
        player.hp = 0;
        player.vx = fromDir * 24;           /* sbalzato all'indietro */
        player.vz = 56;
        setState(PS_KO, HERO_ANIM_KO);
    } else {
        player.z = 0; player.vz = 0;
        setState(PS_HURT, HERO_ANIM_HURT);
    }
}

/* croce direzionale -> velocita' (8 direzioni) */
static bool readMove(void)
{
    u16 h = pad1.held;
    player.vx = (h & BUTTON_RIGHT) ? WALK_VX : (h & BUTTON_LEFT) ? -WALK_VX : 0;
    player.vy = (h & BUTTON_DOWN) ? WALK_VY : (h & BUTTON_UP) ? -WALK_VY : 0;
    if (player.vx > 0) player.facing = 1;
    if (player.vx < 0) player.facing = -1;
    return player.vx || player.vy;
}

static void groundControl(void)
{
    u16 p = pad1.pressed;
    if (p & BUTTON_C) {
        readMove();
        player.vz = JUMP_VZ;
        player.vx = player.vx ? (player.vx > 0 ? JUMP_VX : -JUMP_VX) : 0;
        player.vy = 0;
        airAttack = 0;
        setState(PS_JUMP, HERO_ANIM_JUMP);
        audio_playJump();
        return;
    }
    if (p & BUTTON_B) { attack(PS_PUNCH1, HERO_ANIM_PUNCH1, ATK_PUNCH1); return; }
    if (p & BUTTON_A) { attack(PS_KICK, HERO_ANIM_KICK, ATK_KICK); return; }
    if (readMove()) { if (player.state != PS_WALK) setState(PS_WALK, HERO_ANIM_WALK); }
    else if (player.state != PS_IDLE) setState(PS_IDLE, HERO_ANIM_IDLE);
}

void player_update(void)
{
    bool animDone = anim_update(&player, hero_anims);
    player.stateTime++;
    if (player.invul) player.invul--;

    switch (player.state) {
        case PS_IDLE:
        case PS_WALK:
            groundControl();
            break;
        /* combo: B (pugno) -> B (secondo pugno) -> B (calcio che atterra). Il tasto si puo' premere
         * in anticipo dal frame COMBO_WINDOW; la combo prosegue solo se il colpo precedente e' andato a segno. */
        case PS_PUNCH1:
        case PS_PUNCH2:
            if ((pad1.pressed & BUTTON_B) && player.stateTime >= COMBO_WINDOW) comboQueued = 1;
            if (animDone) {
                u8 hit = player.hitDone;
                if (comboQueued && hit && player.state == PS_PUNCH1) attack(PS_PUNCH2, HERO_ANIM_PUNCH2, ATK_PUNCH2);
                else if (comboQueued && hit) attack(PS_KICK, HERO_ANIM_KICK, ATK_KICK);
                else if (comboQueued) attack(PS_PUNCH1, HERO_ANIM_PUNCH1, ATK_PUNCH1);
                else setState(PS_IDLE, HERO_ANIM_IDLE);
            }
            break;
        case PS_KICK:
            if (animDone) setState(PS_IDLE, HERO_ANIM_IDLE);
            break;
        case PS_JUMP:
            if (!airAttack && (pad1.pressed & (BUTTON_A | BUTTON_B))) {
                airAttack = 1;
                anim_set(&player, HERO_ANIM_JUMPKICK, TRUE);
                combat_startAttack(&player, ATK_JUMPKICK);
                player.stateTime = 0;
                audio_playSwing();
            }
            player.z += player.vz;
            player.vz -= GRAVITY;
            if (player.z <= 0) {
                player.z = 0; player.vz = 0; player.vx = 0;
                setState(PS_IDLE, HERO_ANIM_IDLE);
            }
            break;
        case PS_HURT:
            if (player.stateTime >= HURT_TIME) setState(PS_IDLE, HERO_ANIM_IDLE);
            break;
        case PS_KO:
            if (player.z > 0 || player.vz > 0) {
                player.z += player.vz;
                player.vz -= GRAVITY;
                if (player.z <= 0) { player.z = 0; player.vz = 0; player.vx = 0; }
            }
            break;
    }

    /* movimento e limiti: pavimento in profondita', bordi dello schermo in orizzontale */
    player.x += player.vx;
    player.y += player.vy;
    if (player.y < FP(FLOOR_Y_MIN)) player.y = FP(FLOOR_Y_MIN);
    if (player.y > FP(FLOOR_Y_MAX)) player.y = FP(FLOOR_Y_MAX);
    if (player.x < FP(cameraX + SCREEN_MARGIN)) player.x = FP(cameraX + SCREEN_MARGIN);
    if (player.x > FP(cameraX + SCREEN_W - SCREEN_MARGIN)) player.x = FP(cameraX + SCREEN_W - SCREEN_MARGIN);
}

void player_respawn(void)
{
    player.hp = player.maxHp;
    player.z = 0; player.vx = player.vy = player.vz = 0;
    player.invul = 120;
    setState(PS_IDLE, HERO_ANIM_IDLE);
}

void player_draw(void)
{
    s16 sx = FP_INT(player.x) - cameraX;
    s16 sy = FP_INT(player.y);
    SPR_setPosition(player.spr, sx - HERO_FRAME_W / 2, sy - FP_INT(player.z) - (HERO_FRAME_H - 1));
    SPR_setHFlip(player.spr, player.facing < 0);
    SPR_setDepth(player.spr, -sy);
    anim_apply(&player);
    /* lampeggio durante l'invulnerabilita' */
    SPR_setVisibility(player.spr, (player.invul & 2) ? HIDDEN : VISIBLE);
    SPR_setPosition(player.shadow, sx - 16, sy - 4);
}

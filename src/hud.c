#include "hud.h"
#include "player.h"
#include "combat.h"

/* Tile dell'HUD con i colori della palette del protagonista (PAL2):
 * 1 = contorno scuro, 10 = arancio, 15 = bianco, 3 = rosso scuro, 11 = grigio scuro */
#define C_OUT  0x1
#define C_FULL 0xA
#define C_HI   0xF
#define C_LOST 0x3
#define C_EMPT 0xB

#define ROW(a, b, c, d, e, f, g, h) (((u32)(a) << 28) | ((u32)(b) << 24) | ((u32)(c) << 20) | ((u32)(d) << 16) | \
                                    ((u32)(e) << 12) | ((u32)(f) << 8) | ((u32)(g) << 4) | (u32)(h))
#define BAR_TILE(fill, top) { ROW(0,0,0,0,0,0,0,0), ROW(C_OUT,C_OUT,C_OUT,C_OUT,C_OUT,C_OUT,C_OUT,C_OUT), \
    ROW(top,top,top,top,top,top,top,top), ROW(fill,fill,fill,fill,fill,fill,fill,fill), \
    ROW(fill,fill,fill,fill,fill,fill,fill,fill), ROW(fill,fill,fill,fill,fill,fill,fill,fill), \
    ROW(C_OUT,C_OUT,C_OUT,C_OUT,C_OUT,C_OUT,C_OUT,C_OUT), ROW(0,0,0,0,0,0,0,0) }

enum { T_FULL = 0, T_EMPTY, T_LOST, T_NUM };
static const u32 barTiles[T_NUM][8] = {
    BAR_TILE(C_FULL, C_HI),
    BAR_TILE(C_EMPT, C_EMPT),
    BAR_TILE(C_LOST, C_LOST),
};

#define BAR_CELLS   12          /* 12 tile = 96 px */
#define HERO_BAR_X  1
#define ENEMY_BAR_X 26

static u16 tileBase;
static s16 shownHp = -1, shownEnemyHp = -1;
static u32 shownScore = 0xFFFFFFFF;
static u8 shownLives = 0xFF;
static const Entity* shownEnemy;

static void drawStatic(void)
{
    VDP_clearPlane(WINDOW, TRUE);
    VDP_drawText("MALIK", HERO_BAR_X, 0);
    VDP_drawText("PUNTI", 16, 0);
    shownHp = shownEnemyHp = -1;
    shownScore = 0xFFFFFFFF;
    shownLives = 0xFF;
    shownEnemy = NULL;
}

void hud_init(u16 firstTile)
{
    tileBase = firstTile;
    VDP_loadTileData((const u32*)barTiles, tileBase, T_NUM, DMA);
    VDP_setWindowVPos(FALSE, HUD_ROWS);
    VDP_setTextPlane(WINDOW);
    VDP_setTextPalette(PAL2);
    VDP_setTextPriority(TRUE);
    drawStatic();
}

/* barra: celle piene, poi celle "perse" (rosso scuro) per il danno appena subito, poi vuote */
static void drawBar(u16 x, u16 y, s16 hp, s16 maxHp)
{
    u16 full = (hp > 0) ? (u16)(((u32)hp * BAR_CELLS + maxHp - 1) / maxHp) : 0;
    for (u16 i = 0; i < BAR_CELLS; i++) {
        u16 t = (i < full) ? T_FULL : T_EMPTY;
        VDP_setTileMapXY(WINDOW, TILE_ATTR_FULL(PAL2, TRUE, FALSE, FALSE, tileBase + t), x + i, y);
    }
}

void hud_update(u8 lives, const Entity* enemy)
{
    char buf[12];
    if (player.hp != shownHp) { shownHp = player.hp; drawBar(HERO_BAR_X, 1, player.hp, player.maxHp); }
    if (lives != shownLives) {
        shownLives = lives;
        buf[0] = 'x'; uintToStr(lives, buf + 1, 1);
        VDP_drawText(buf, HERO_BAR_X + 7, 0);
    }
    if (score != shownScore) {
        shownScore = score;
        uintToStr(score, buf, 7);
        VDP_drawText(buf, 16, 1);
    }
    if (enemy != shownEnemy || (enemy && enemy->hp != shownEnemyHp)) {
        if (enemy) {
            if (enemy != shownEnemy) VDP_drawText("BRUNO", ENEMY_BAR_X, 0);
            drawBar(ENEMY_BAR_X, 1, enemy->hp, enemy->maxHp);
            shownEnemyHp = enemy->hp;
        } else {
            VDP_clearTextArea(ENEMY_BAR_X, 0, BAR_CELLS, 2);
            shownEnemyHp = -1;
        }
        shownEnemy = enemy;
    }
}

void hud_message(const char* line1, const char* line2)
{
    VDP_setWindowVPos(FALSE, 28);
    VDP_clearPlane(WINDOW, TRUE);
    VDP_drawText(line1, 20 - strlen(line1) / 2, 12);
    if (line2) VDP_drawText(line2, 20 - strlen(line2) / 2, 14);
}

void hud_clearMessage(void)
{
    VDP_setWindowVPos(FALSE, HUD_ROWS);
    drawStatic();
}

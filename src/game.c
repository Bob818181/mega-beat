#include "game.h"
#include "input.h"
#include "audio.h"
#include "camera.h"
#include "level.h"
#include "player.h"
#include "enemy.h"
#include "combat.h"
#include "hud.h"

#define START_LIVES   3
#define KO_WAIT       100       /* frame a terra prima della vita successiva */

/* incontri: quando la telecamera arriva a camX entrano 'count' nemici; la telecamera si blocca
 * finche' non sono stati sconfitti tutti */
typedef struct { s16 camX; u8 count; } Encounter;
static const Encounter encounters[] = {
    {   0, 1 },
    { 420, 1 },
    { 900, 2 },
};
#define NUM_ENCOUNTERS (sizeof(encounters) / sizeof(encounters[0]))

__attribute__((used)) volatile u32 gameFrame;
__attribute__((used)) volatile u16 gameBootOk;
__attribute__((used)) volatile u8 gameLives;
__attribute__((used)) volatile u8 gameResult;     /* 0 in corso, 1 vittoria, 2 game over */
__attribute__((used)) volatile u8 debugNoEnemies; /* scritto dai test automatici: niente nemici */

static GameState state;
static u8 encounterIdx, encounterActive, spawnLeft, spawnDelay;
static u16 resultTimer;

static void startPlay(void)
{
    state = GS_PLAY;
    gameLives = START_LIVES;
    gameResult = 0;
    encounterIdx = encounterActive = spawnLeft = spawnDelay = 0;
    camera_init(level_width());
    player_init(80, 180);
    enemy_initAll();
    combat_init();
    hud_clearMessage();
}

void game_init(void)
{
    gameFrame = 0;
    level_init();
    if (level_tileEnd() + 3 > TILE_SPRITE_INDEX) SYS_die("VRAM: fondale + HUD invadono l'area degli sprite");
    hud_init(level_tileEnd());
    startPlay();
    gameBootOk = 0xB007;
}

/* gestione degli incontri: blocco della telecamera e ingresso dei nemici dai bordi */
static void encountersUpdate(void)
{
    if (debugNoEnemies) { camera_lock(level_width()); return; }
    if (!encounterActive && encounterIdx < NUM_ENCOUNTERS && cameraX >= encounters[encounterIdx].camX) {
        encounterActive = 1;
        spawnLeft = encounters[encounterIdx].count;
        spawnDelay = 30;
        camera_lock(cameraX);
    }
    if (!encounterActive) return;
    if (spawnLeft && --spawnDelay == 0) {
        /* entra dal lato opposto a quello verso cui guarda il protagonista, o da destra all'inizio */
        bool fromRight = (spawnLeft & 1) || cameraX < 40;
        s16 x = fromRight ? cameraX + SCREEN_W + 24 : cameraX - 24;
        s16 y = FLOOR_Y_MIN + 16 + (random() % (FLOOR_Y_MAX - FLOOR_Y_MIN - 32));
        if (enemy_spawn(x, y)) spawnLeft--;
        spawnDelay = 50;
    }
    if (!spawnLeft && enemy_countAlive() == 0) {
        encounterActive = 0;
        encounterIdx++;
        camera_lock(level_width());
        if (encounterIdx >= NUM_ENCOUNTERS) { gameResult = 1; resultTimer = 0; }
    }
}

/* colpi: attacco del protagonista contro ogni nemico e di ogni nemico contro il protagonista */
static void resolveHits(void)
{
    for (u16 i = 0; i < MAX_ENEMIES; i++) {
        Entity* e = &enemies[i];
        if (!e->active) continue;
        if (combat_tryHit(&player, e)) enemy_hit(e, player.attack, player.facing);
        if (combat_tryHit(e, &player)) player_hurt(attacks[e->attack].damage, e->facing);
    }
}

static void playUpdate(void)
{
    if (hitstop) { hitstop--; return; }     /* fermo immagine: la logica si ferma, il disegno no */
    player_update();
    enemy_updateAll();
    resolveHits();
    camera_follow(FP_INT(player.x));
    encountersUpdate();

    if (player.state == PS_KO && player.z == 0 && player.stateTime >= KO_WAIT && !gameResult) {
        if (gameLives > 1) { gameLives--; player_respawn(); }
        else { gameLives = 0; gameResult = 2; resultTimer = 0; }
    }
}

void game_update(void)
{
    gameFrame++;
    input_update();
    if (state == GS_PLAY) {
        if (!gameResult) playUpdate();
        else {
            /* fine partita: messaggio, poi START (o 6 secondi) per ricominciare */
            if (resultTimer == 60) hud_message(gameResult == 1 ? "STRADA LIBERA!" : "GAME OVER", "PREMI START");
            if (++resultTimer > 60 && ((pad1.pressed & BUTTON_START) || resultTimer > 420)) {
                SPR_reset();
                startPlay();
            }
        }
        level_update();
        player_draw();
        enemy_drawAll();
        combat_effectsUpdate();
        hud_update(gameLives, enemy_lastHit());
    }
    audio_update();
    SPR_update();
}

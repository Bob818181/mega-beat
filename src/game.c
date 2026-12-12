#include "game.h"
#include "input.h"
#include "audio.h"
#include "camera.h"
#include "level.h"
#include "player.h"

__attribute__((used)) volatile u32 gameFrame;
__attribute__((used)) volatile u16 gameBootOk;

static GameState state;

static void startPlay(void)
{
    state = GS_PLAY;
    level_init();
    camera_init(level_width());
    player_init(80, 180);
}

void game_init(void)
{
    gameFrame = 0;
    startPlay();
    gameBootOk = 0xB007;
}

void game_update(void)
{
    gameFrame++;
    input_update();
    if (state == GS_PLAY) {
        player_update();
        camera_follow(FP_INT(player.x));
        level_update();
        player_draw();
    }
    audio_update();
    SPR_update();
}

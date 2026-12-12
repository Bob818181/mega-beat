#include "player.h"

Entity player;

void player_init(s16 x, s16 y)
{
    memset(&player, 0, sizeof(player));
    player.kind = ENT_PLAYER;
    player.x = FP(x);
    player.y = FP(y);
    player.facing = 1;
    player.state = PS_IDLE;
}

void player_update(void)
{
    /* fase 3: macchina a stati del protagonista */
}

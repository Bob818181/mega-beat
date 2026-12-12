#include "enemy.h"

Entity enemies[MAX_ENEMIES];

void enemy_initAll(void)
{
    memset(enemies, 0, sizeof(enemies));
}

void enemy_updateAll(void)
{
    /* fase 4: macchina a stati dei nemici */
}

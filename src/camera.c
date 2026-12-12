#include "camera.h"

#define CAMERA_SPEED   3      /* pixel per frame al massimo */
#define FOLLOW_OFFSET  140    /* posizione del protagonista sullo schermo oltre la quale si scorre */

s16 cameraX;
static s16 levelW, lockX;

void camera_init(s16 levelWidth)
{
    cameraX = 0;
    levelW = levelWidth;
    lockX = levelWidth - SCREEN_W;
}

void camera_lock(s16 maxX)
{
    lockX = (maxX > levelW - SCREEN_W) ? levelW - SCREEN_W : maxX;
}

void camera_follow(s16 targetX)
{
    s16 want = targetX - FOLLOW_OFFSET;
    if (want > cameraX) cameraX += (want - cameraX > CAMERA_SPEED) ? CAMERA_SPEED : want - cameraX;
    if (cameraX > lockX) cameraX = lockX;
    if (cameraX < 0) cameraX = 0;
}

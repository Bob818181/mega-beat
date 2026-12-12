#include "collision.h"

/* Converte un Box relativo in coordinate assolute (pixel) tenendo conto del verso. */
static void absBox(const Entity* e, const HitBox* b, s16* x0, s16* x1, s16* z0, s16* z1)
{
    s16 ex = FP_INT(e->x), ez = FP_INT(e->z);
    if (e->facing >= 0) { *x0 = ex + b->dx; *x1 = *x0 + b->w; }
    else                { *x1 = ex - b->dx; *x0 = *x1 - b->w; }
    *z0 = ez + b->dz;
    *z1 = *z0 + b->h;
}

bool collision_boxes(const Entity* ea, const HitBox* a, const Entity* eb, const HitBox* b)
{
    s16 dy = FP_INT(ea->y) - FP_INT(eb->y);
    if (dy > DEPTH_TOLERANCE || dy < -DEPTH_TOLERANCE) return FALSE;
    s16 ax0, ax1, az0, az1, bx0, bx1, bz0, bz1;
    absBox(ea, a, &ax0, &ax1, &az0, &az1);
    absBox(eb, b, &bx0, &bx1, &bz0, &bz1);
    return ax0 < bx1 && bx0 < ax1 && az0 < bz1 && bz0 < az1;
}

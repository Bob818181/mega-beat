#include "animation.h"

void anim_set(Entity* e, u8 anim, bool restart)
{
    if (e->anim == anim && !restart) return;
    e->anim = anim;
    e->frame = 0;
    e->frameTime = 0;
}

bool anim_update(Entity* e, const AnimDef* defs)
{
    const AnimDef* d = &defs[e->anim];
    if (++e->frameTime < d->durations[e->frame]) return FALSE;
    e->frameTime = 0;
    if (e->frame + 1 < d->numFrames) { e->frame++; return FALSE; }
    if (d->flags & ANIM_LOOP) { e->frame = 0; return FALSE; }
    return TRUE;
}

void anim_apply(Entity* e)
{
    if (e->spr) SPR_setAnimAndFrame(e->spr, e->anim, e->frame);
}

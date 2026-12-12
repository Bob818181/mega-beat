/* MEGA BEAT - audio: effetti sul PSG, musica su YM2612 (driver XGM2, dalla fase 5) */
#ifndef AUDIO_H
#define AUDIO_H

#include "defs.h"

void audio_init(void);
void audio_update(void);        /* una volta per frame: fa evolvere gli effetti in corso */
void audio_playTestBeep(void);
void audio_playSwing(void);       /* colpo a vuoto */
void audio_playJump(void);
void audio_playHit(bool heavy);   /* impatto: rumore bianco sul canale 3 del PSG */
void audio_playKO(void);

#endif

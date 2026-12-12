#include "audio.h"

static u8 beepTime;
static s16 slide;               /* variazione di frequenza per frame (effetti "swoosh") */
static u16 freq;

void audio_init(void)
{
    PSG_reset();
    beepTime = 0;
}

static void play(u16 f, s16 sl, u8 time, u8 vol);

void audio_playTestBeep(void)
{
    play(880, 0, 6, PSG_ENVELOPE_MAX);
}

static void play(u16 f, s16 sl, u8 time, u8 vol)
{
    freq = f; slide = sl; beepTime = time;
    PSG_setFrequency(0, f);
    PSG_setEnvelope(0, vol);
}

void audio_playSwing(void) { play(1400, -90, 5, 4); }
void audio_playJump(void)  { play(300, 40, 7, 6); }

void audio_update(void)
{
    if (!beepTime) return;
    if (--beepTime == 0) { PSG_setEnvelope(0, PSG_ENVELOPE_MIN); slide = 0; return; }
    if (slide) { freq += slide; PSG_setFrequency(0, freq); }
}

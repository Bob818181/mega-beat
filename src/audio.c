#include "audio.h"

static u8 beepTime;
static s16 slide;               /* variazione di frequenza per frame (effetti "swoosh") */
static u16 freq;
static u8 noiseTime, noiseVol;

void audio_init(void)
{
    PSG_reset();
    for (u16 ch = 0; ch < 4; ch++) PSG_setEnvelope(ch, PSG_ENVELOPE_MIN);
    beepTime = 0;
    noiseTime = 0;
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

void audio_playHit(bool heavy)
{
    PSG_setNoise(PSG_NOISE_TYPE_WHITE, heavy ? PSG_NOISE_FREQ_CLOCK8 : PSG_NOISE_FREQ_CLOCK4);
    noiseVol = heavy ? 0 : 2;
    noiseTime = heavy ? 14 : 9;
    PSG_setEnvelope(3, noiseVol);
}

void audio_playKO(void) { play(500, -12, 30, 2); }

void audio_update(void)
{
    if (noiseTime) {
        noiseTime--;
        if ((noiseTime & 1) == 0 && noiseVol < 15) noiseVol += 2;   /* decadimento */
        PSG_setEnvelope(3, noiseTime ? (noiseVol > 15 ? 15 : noiseVol) : PSG_ENVELOPE_MIN);
    }
    if (!beepTime) return;
    if (--beepTime == 0) { PSG_setEnvelope(0, PSG_ENVELOPE_MIN); slide = 0; return; }
    if (slide) { freq += slide; PSG_setFrequency(0, freq); }
}

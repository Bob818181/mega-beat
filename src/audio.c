#include "audio.h"

static u8 beepTime;

void audio_init(void)
{
    PSG_reset();
    beepTime = 0;
}

void audio_playTestBeep(void)
{
    PSG_setFrequency(0, 880);
    PSG_setEnvelope(0, PSG_ENVELOPE_MAX);
    beepTime = 6;
}

void audio_update(void)
{
    if (beepTime && --beepTime == 0) PSG_setEnvelope(0, PSG_ENVELOPE_MIN);
}

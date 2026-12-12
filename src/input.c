#include "input.h"

PadState pad1;

void input_init(void)
{
    JOY_init();
    pad1.held = pad1.pressed = pad1.released = 0;
}

void input_update(void)
{
    u16 now = JOY_readJoypad(JOY_1);
    pad1.pressed = now & ~pad1.held;
    pad1.released = pad1.held & ~now;
    pad1.held = now;
}

/* MEGA BEAT - input del joypad (separato dalla logica di gioco) */
#ifndef INPUT_H
#define INPUT_H

#include "defs.h"

typedef struct {
    u16 held;       /* tasti premuti in questo frame */
    u16 pressed;    /* tasti appena premuti */
    u16 released;   /* tasti appena rilasciati */
} PadState;

extern PadState pad1;

void input_init(void);
void input_update(void);   /* una volta per frame, prima della logica */

#endif

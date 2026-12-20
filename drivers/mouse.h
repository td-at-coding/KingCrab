#ifndef MOUSE_H
#define MOUSE_H

#include "../cpu/types.h"

void init_mouse();

extern volatile int mouse_x;
extern volatile int mouse_y;

extern volatile u8 mouse_buttons;

#endif
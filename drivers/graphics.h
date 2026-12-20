#ifndef GRAPHICS_H
#define GRAPHICS_H

#include "../cpu/types.h"

#define SCREEN_WIDTH  320
#define SCREEN_HEIGHT 200

void putpixel(int x, int y, u8 color);
void clear_graphics(u8 color);

#endif
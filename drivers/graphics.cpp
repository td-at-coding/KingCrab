#include "graphics.h"

#define VGA_MEMORY 0xA0000

static volatile u8* framebuffer =
    (volatile u8*)VGA_MEMORY;

void putpixel(int x, int y, u8 color)
{
    if (x < 0 || x >= SCREEN_WIDTH ||
        y < 0 || y >= SCREEN_HEIGHT)
        return;

    framebuffer[y * SCREEN_WIDTH + x] = color;
}

void clear_graphics(u8 color)
{
    for (int i = 0; i < SCREEN_WIDTH * SCREEN_HEIGHT; i++)
        framebuffer[i] = color;
}
#pragma once
#include <stdint.h>

class Framebuffer {
public:
    volatile uint8_t* buffer;

    uint32_t width;
    uint32_t height;
    uint32_t pitch;
    uint8_t bpp;

    void initialize(
        uint64_t address,
        uint32_t fb_pitch,
        uint32_t fb_width,
        uint32_t fb_height,
        uint8_t fb_bpp
    ) {
        buffer = (volatile uint8_t*)address;

        pitch = fb_pitch;
        width = fb_width;
        height = fb_height;
        bpp = fb_bpp;
    }

    void put_pixel(
        uint32_t x, uint32_t y,
        uint8_t r, uint8_t g, uint8_t b
    ) {
        if (x >= width || y >= height)
            return;

        if (bpp != 24 && bpp != 32)
            return;

        uint32_t offset =
            y * pitch + x * (bpp / 8);

        buffer[offset]     = b;
        buffer[offset + 1] = g;
        buffer[offset + 2] = r;

        if (bpp == 32)
            buffer[offset + 3] = 0;
    }

    void clear(uint8_t r, uint8_t g, uint8_t b) {
        for (uint32_t y = 0; y < height; y++) {
            for (uint32_t x = 0; x < width; x++) {
                put_pixel(x, y, r, g, b);
            }
        }
    }
};
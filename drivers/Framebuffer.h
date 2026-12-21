#ifndef FRAMEBUFFER_H
#define FRAMEBUFFER_H

#include <stdint.h>

class Framebuffer {
public:
    uint8_t* buffer;
    uint16_t width;
    uint16_t height;
    uint16_t pitch;
    uint8_t bpp;

    void initialize(uint64_t address) {
        volatile uint8_t* info =
            (volatile uint8_t*)address;

        pitch  = *(volatile uint16_t*)(info + 16);
        width  = *(volatile uint16_t*)(info + 18);
        height = *(volatile uint16_t*)(info + 20);
        bpp    = *(volatile uint8_t*)(info + 25);

        // uint32_t address =
        //     *(volatile uint32_t*)(info + 40);

        buffer = (uint8_t*)address;
    }

    void put_pixel(uint32_t x, uint32_t y,
                   uint8_t r, uint8_t g, uint8_t b) {
        if (x >= width || y >= height)
            return;

        uint32_t offset = y * pitch + x * (bpp / 8);

        // Typical VBE BGR byte ordering.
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

#endif
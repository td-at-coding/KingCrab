#include "../cpu/isr.h"
#include "../drivers/screen.h"
#include "kernel.h"
#include "../libc++/string.h"
#include "../libc++/mem.h"
// #include "../drivers/mouse.h"
// #include "../drivers/graphics.h"
#include "../drivers/Framebuffer.h"

Framebuffer framebuffer;

extern "C" void main() {
    isr_install();
    irq_install();


    framebuffer.initialize();

    framebuffer.clear(0, 0, 0);

    for (int y = 50; y < 100; y++)
    {
        for (int x = 50; x < 100; x++)
        {
            framebuffer.put_pixel(x, y, 255, 0, 0);
        }
    }
    // Red pixel
    framebuffer.put_pixel(100, 100, 255, 0, 0);

    // Green pixel
    framebuffer.put_pixel(101, 100, 0, 255, 0);

    // Blue pixel
    framebuffer.put_pixel(102, 100, 0, 0, 255);

    while (true) {
        asm volatile("hlt");
    }

    // kprint("Type something, it will go through the kernel\n"
    //     "Type END to halt the CPU\n> ");
}

void user_input(char *input) {
    if (strcmp(input, "END") == 0) {
        kprint("Stopping the CPU. Bye!\n");
        asm volatile("hlt");
    } else if (strcmp(input, "PAGE") == 0) {
        /* Lesson 22: Code to test kmalloc, the rest is unchanged */
        char* page = new char[1000];
        kprint("Page content: ");
        memory_copy((const u8*)"Hello world!\n", (u8*)page, 13);
        kprint(page);
        char page_str[16] = "";
        hex_to_ascii((int)page, page_str);
        kprint("Page1: ");
        kprint(page_str);
        kprint("\n");
        delete[] page;
    }
    kprint("You said: ");
    kprint(input);
    kprint("\n> ");
}
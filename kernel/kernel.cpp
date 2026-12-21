#include "../cpu/isr.h"
#include "../drivers/screen.h"
#include "kernel.h"
#include "../libc++/string.h"
#include "../libc++/mem.h"
// #include "../drivers/mouse.h"
// #include "../drivers/graphics.h"
#include "../drivers/Framebuffer.h"

struct MultibootInfo {
    uint32_t flags;

    uint32_t mem_lower;
    uint32_t mem_upper;

    uint32_t boot_device;
    uint32_t cmdline;

    uint32_t mods_count;
    uint32_t mods_addr;

    uint32_t syms[4];

    uint32_t mmap_length;
    uint32_t mmap_addr;

    uint32_t drives_length;
    uint32_t drives_addr;

    uint32_t config_table;
    uint32_t boot_loader_name;
    uint32_t apm_table;

    uint32_t vbe_control_info;
    uint32_t vbe_mode_info;

    uint16_t vbe_mode;
    uint16_t vbe_interface_seg;
    uint16_t vbe_interface_off;
    uint16_t vbe_interface_len;

    // Framebuffer information (offset 88)
    uint64_t framebuffer_addr;
    uint32_t framebuffer_pitch;
    uint32_t framebuffer_width;
    uint32_t framebuffer_height;
    uint8_t framebuffer_bpp;
    uint8_t framebuffer_type;
};

Framebuffer framebuffer;

extern "C" void main(uint32_t magic, MultibootInfo* info) {
    kprint("Kernel entered!\n");
    isr_install();
    kprint("isr installed sucessfully!\n");
    //irq_install();
    // asm volatile("cli");
    kprint("irq installed sucessfully!\n");
    if (magic != 0x2BADB002)
        return;
    kprint("magic number found sucessfully!\n");

    if (!(info->flags & (1 << 12)))
        return;
    kprint("info flags are working found sucessfully!\n");

    if (info->framebuffer_type != 1) {
        kprint("Framebuffer is not RGB\n");
        return;
    }
    

    kprint("Hello, world!");
    framebuffer.initialize(
        info->framebuffer_addr,
        info->framebuffer_pitch,
        info->framebuffer_width,
        info->framebuffer_height,
        info->framebuffer_bpp
    );


    framebuffer.clear(0, 0, 0);

    // Draw a red rectangle
    for (int y = 50; y < 150; y++) {
        for (int x = 50; x < 150; x++) {
            framebuffer.put_pixel(
                x, y, 255, 0, 0
            );
        }
    }

    // Green pixel
    framebuffer.put_pixel(200, 200, 0, 255, 0);

    // Blue pixel
    framebuffer.put_pixel(201, 200, 0, 0, 255);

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
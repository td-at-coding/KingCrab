#include "../cpu/isr.h"
#include "../drivers/screen.h"
#include "kernel.h"
#include "../libc++/string.h"
#include "../libc++/mem.h"

void main() {
    isr_install();
    irq_install();

    kprint("Type something, it will go through the kernel\n"
        "Type END to halt the CPU\n> ");
}

void user_input(char *input) {
    if (strcmp(input, "END") == 0) {
        kprint("Stopping the CPU. Bye!\n");
        asm volatile("hlt");
    } else if (strcmp(input, "PAGE") == 0) {
        /* Lesson 22: Code to test kmalloc, the rest is unchanged */
        u32 phys_addr;
        // char* page = (char*)kmalloc(sizeof(char) * 1000);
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
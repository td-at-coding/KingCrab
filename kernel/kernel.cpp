#include "../cpu/isr.h"
#include "../cpu/timer.h"
#include "../drivers/keyboard.h"
#include "../drivers/screen.h"

void main() {
    asm volatile("cli");
    
    isr_install();
    clear_screen();

    init_timer(10);
    init_keyboard();

    asm volatile("sti");

    while (1) {
        asm volatile("hlt");
    }
}
#include "mouse.h"
#include "../cpu/ports.h"
#include "../cpu/isr.h"
#include "../libc++/function.h"
// #include "graphics.h"

#define MOUSE_IRQ IRQ12

volatile int mouse_x = 40;
volatile int mouse_y = 12;

volatile u8 mouse_buttons = 0;

static u8 mouse_packet[3];
static u8 packet_index = 0;

// Wait until the controller can accept a command
static void mouse_wait_write()
{
    int timeout = 100000;

    while (timeout--)
    {
        if (!(port_byte_in(0x64) & 2))
            return;
    }
}

// Wait until the controller has data available
static void mouse_wait_read()
{
    int timeout = 100000;

    while (timeout--)
    {
        if (port_byte_in(0x64) & 1)
            return;
    }
}

// Send command to the mouse
static void mouse_write(u8 data)
{
    mouse_wait_write();

    // Tell the controller that the next byte goes to the mouse
    port_byte_out(0x64, 0xD4);

    mouse_wait_write();
    port_byte_out(0x60, data);
}

// Read mouse response
static u8 mouse_read()
{
    mouse_wait_read();
    return port_byte_in(0x60);
}

static void update_mouse_cursor()
{
    u16 position = mouse_y * 80 + mouse_x;

    port_byte_out(0x3D4, 0x0F);
    port_byte_out(0x3D5, (u8)(position & 0xFF));

    port_byte_out(0x3D4, 0x0E);
    port_byte_out(0x3D5, (u8)(position >> 8));
}

// Mouse interrupt callback
static void mouse_callback(registers_t regs)
{
    u8 data = port_byte_in(0x60);

    // First byte must have bit 3 set
    if (packet_index == 0 && !(data & 0x08))
        return;

    mouse_packet[packet_index++] = data;

    if (packet_index == 3)
    {
        packet_index = 0;

        u8 flags = mouse_packet[0];

        // Ignore movement overflow
        if (flags & 0xC0)
            return;

        int dx = (int)(signed char)mouse_packet[1];
        int dy = (int)(signed char)mouse_packet[2];

        mouse_x += dx;
        mouse_y -= dy;

        // Clamp coordinates
        if (mouse_x < 0) mouse_x = 0;
        if (mouse_y < 0) mouse_y = 0;

        // if (mouse_x > 79) mouse_x = 79;
        // if (mouse_y > 24) mouse_y = 24;

        mouse_buttons = flags & 0x07;

        update_mouse_cursor();
        // putpixel(mouse_x, mouse_y, 4);
    }

    UNUSED(regs);
}



void init_mouse()
{
    // Enable the auxiliary PS/2 device
    mouse_wait_write();
    port_byte_out(0x64, 0xA8);

    // Read controller configuration byte
    mouse_wait_write();
    port_byte_out(0x64, 0x20);

    u8 status = mouse_read();

    // Enable mouse interrupts and mouse clock
    status |= 0x02;
    status &= ~0x20;

    mouse_wait_write();
    port_byte_out(0x64, 0x60);

    mouse_wait_write();
    port_byte_out(0x60, status);

    // Register mouse interrupt
    register_interrupt_handler(MOUSE_IRQ, mouse_callback);

    // Enable mouse data reporting
    mouse_write(0xF4);

    // Read ACK
    mouse_read();
}
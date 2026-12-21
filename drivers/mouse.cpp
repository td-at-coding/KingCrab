
#include "mouse.h"
#include "../cpu/ports.h"
#include "../cpu/isr.h"
#include "../libc++/function.h"
#include "screen.h"

#define MOUSE_IRQ 44  // IRQ12 after PIC remapping

volatile int mouse_x = 40;
volatile int mouse_y = 12;
volatile u8 mouse_buttons = 0;

static u8 mouse_packet[3];
static u8 packet_index = 0;

// Wait until the PS/2 controller can accept a command.
static bool mouse_wait_write()
{
    for (int i = 0; i < 1000000; i++)
    {
        if (!(port_byte_in(0x64) & 0x02))
            return true;
    }

    return false;
}

// Wait until the PS/2 controller has data available.
static bool mouse_wait_read()
{
    for (int i = 0; i < 1000000; i++)
    {
        if (port_byte_in(0x64) & 0x01)
            return true;
    }

    return false;
}

// Read one byte from the controller output buffer.
static bool mouse_read(u8* data)
{
    if (!mouse_wait_read())
        return false;

    *data = port_byte_in(0x60);
    return true;
}

// Send a command to the PS/2 mouse.
static bool mouse_write(u8 data)
{
    if (!mouse_wait_write())
        return false;

    // Route the next byte to the auxiliary device.
    port_byte_out(0x64, 0xD4);

    if (!mouse_wait_write())
        return false;

    port_byte_out(0x60, data);

    return true;
}

// Send a controller command and read its response.
static bool mouse_controller_command(u8 command, u8* response)
{
    if (!mouse_wait_write())
        return false;

    port_byte_out(0x64, command);

    return mouse_read(response);
}

// Update the legacy VGA text cursor.
static void update_mouse_cursor()
{
    u16 position = mouse_y * 80 + mouse_x;

    port_byte_out(0x3D4, 0x0F);
    port_byte_out(0x3D5, (u8)(position & 0xFF));

    port_byte_out(0x3D4, 0x0E);
    port_byte_out(0x3D5, (u8)(position >> 8));
}

// Mouse interrupt callback.
static void mouse_callback(registers_t regs)
{
    u8 data = port_byte_in(0x60);

    // The first byte of a standard mouse packet has bit 3 set.
    if (packet_index == 0 && !(data & 0x08))
        return;

    mouse_packet[packet_index++] = data;

    if (packet_index == 3)
    {
        packet_index = 0;

        u8 flags = mouse_packet[0];

        // Ignore overflow packets.
        if (flags & 0xC0)
            return;

        int dx = (int)(signed char)mouse_packet[1];
        int dy = (int)(signed char)mouse_packet[2];

        mouse_x += dx;
        mouse_y -= dy;

        // Clamp to VGA text coordinates.
        if (mouse_x < 0) mouse_x = 0;
        if (mouse_y < 0) mouse_y = 0;

        if (mouse_x > 79) mouse_x = 79;
        if (mouse_y > 24) mouse_y = 24;

        mouse_buttons = flags & 0x07;

        update_mouse_cursor();
    }

    UNUSED(regs);
}

// Initialize the PS/2 mouse.
void init_mouse()
{
    u8 status;

    // 1. Enable the auxiliary PS/2 port.
    if (!mouse_wait_write())
    {
        kprint("Mouse: controller timeout (enable)\n");
        return;
    }

    port_byte_out(0x64, 0xA8);

    // 2. Read the controller configuration byte.
    if (!mouse_controller_command(0x20, &status))
    {
        kprint("Mouse: config read timeout\n");
        return;
    }

    // Enable IRQ12 and enable the auxiliary clock.
    status |= 0x02;
    status &= ~0x20;

    // 3. Write the updated configuration byte.
    if (!mouse_wait_write())
    {
        kprint("Mouse: config write timeout\n");
        return;
    }

    port_byte_out(0x64, 0x60);

    if (!mouse_wait_write())
    {
        kprint("Mouse: config data timeout\n");
        return;
    }

    port_byte_out(0x60, status);

    // 4. Register the mouse interrupt handler.
    register_interrupt_handler(MOUSE_IRQ, mouse_callback);

    // 5. Enable mouse data reporting.
    if (!mouse_write(0xF4))
    {
        kprint("Mouse: command write timeout\n");
        return;
    }

    // 6. Check the mouse acknowledgment.
    u8 response;

    if (!mouse_read(&response))
    {
        kprint("Mouse: ACK timeout\n");
        return;
    }

    if (response != 0xFA)
    {
        kprint("Mouse: invalid ACK\n");
        return;
    }

    kprint("Mouse initialized successfully!\n");
}

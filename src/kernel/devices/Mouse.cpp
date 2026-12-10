#include <devices/Mouse.h>

#include <arch/i386/CPU.h>
#include <arch/i386/PIC.h>
#include <common.h>
#include <devices/PS2Device.h>
#include <IO.h>

static Mouse *s_the;

Mouse::Mouse() {

    if (s_the) {
        CRASH("Should only be one Mouse...\n");
    } else {
        s_the = this;
    }

    reset_mouse_packet();

    if (check_for_mouse()) {
        initialize_mouse();
    }

    PIC::clear_interrupt_mask(PIC_MOUSE);

    INFO("Mouse initialized!\n");
}

Mouse::~Mouse() {
}

Mouse &Mouse::the() {
    if (!s_the) {
        CRASH("Mouse not instantiated!\n");
    }

    return *s_the;
}

void Mouse::assert_mouse_first_byte() {
    const unsigned char bit_check = mouse_packet[0] & 0x08;
    if (!bit_check) {
        CRASH("Unexpected First Mouse Byte! %x\n", mouse_packet[0]);
    }
}

void Mouse::reset_mouse_packet() {
    mouse_current_byte_index = 0;
    mouse_packet[0]          = 0;
    mouse_packet[1]          = 0;
    mouse_packet[2]          = 0;
}

void Mouse::handle_mouse_packet() {
    const unsigned char flags = mouse_packet[0];
    const unsigned char x     = mouse_packet[1];
    const unsigned char y     = mouse_packet[2];

    (void)flags;
    (void)x;
    (void)y;

    // kprintf("Mouse Packet Received! (1) - %x (2) - %x (3) - %x\n", flags, x, y);

    reset_mouse_packet();
}

void Mouse::handle_interrupt() {
    for (;;) {

        const unsigned char status        = IO::inb(PS2_STATUS_PORT);
        const bool          can_read      = status & PS2_BYTE_READY;
        const bool          is_mouse_data = status & MOUSE__IS_MOUSE_DATA_BIT;

        if (!can_read || !is_mouse_data) {
            return;
        }

        unsigned char data                     = IO::inb(PS2_DATA_PORT);
        mouse_packet[mouse_current_byte_index] = data;
        switch (mouse_current_byte_index) {
            case 0:
                assert_mouse_first_byte();
                mouse_current_byte_index++;
                break;
            case 1:
                mouse_current_byte_index++;
                break;
            case 2:
                handle_mouse_packet();
                break;
            default:
                CRASH("[[ ERRROR ]] Unexpected Mouse Byte Index! %x\n", mouse_current_byte_index);
                break;
        }
    }
}

bool Mouse::check_for_mouse() {

    write(PS2_STATUS_PORT, MOUSE_WRITE_DATA);
    write(PS2_DATA_PORT, MOUSE_REQ_SINGLE_PACKET);

    unsigned char maybe_ack = read();
    if (maybe_ack == PS2_ACK) {
        INFO("Mouse detected!\n");

        // Discard mouse data packet
        read();
        read();
        read();

        return true;

    } else {
        INFO("No Mouse detected!\n");
        return false;
    }
}

void Mouse::update_compaq_status() {
    // Get the status byte
    write(PS2_STATUS_PORT, MOUSE_GET_COMPAQ_STATUS_BYTE);
    unsigned char status = read();

    // Enable IRQ12
    status |= BIT_IRQ_12;

    // Disable Mouse Clock
    // status &= ~BIT_MOUSE_CLOCK;

    // Set the status byte
    write(PS2_STATUS_PORT, MOUSE_SET_COMPAQ_STATUS_BYTE);
    write(PS2_DATA_PORT, status);
}

void Mouse::initialize_mouse() {

    update_compaq_status();

    write(PS2_STATUS_PORT, MOUSE_WRITE_DATA);
    write(PS2_DATA_PORT, MOUSE_CMD_SET_DEFAULTS);
    ack();

    write(PS2_STATUS_PORT, MOUSE_WRITE_DATA);
    write(PS2_DATA_PORT, MOUSE_CMD_ENABLE_PACKET_STREAMING);
    ack();

    write(PS2_STATUS_PORT, MOUSE_WRITE_DATA);
    write(PS2_DATA_PORT, MOUSE_CMD_GET_MOUSEID);
    ack();

    unsigned char id = read();
    (void)id;
    INFO("Mouse ID: %x\n", id);
}

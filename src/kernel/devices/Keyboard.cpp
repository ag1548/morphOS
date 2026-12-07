#include <devices/Keyboard.h>

#include <arch/i386/PIC.h>
#include <common.h>
#include <devices/Keymap.h>
#include <devices/Mouse.h>
#include <IO.h>
#include <Shell.h>

static Keyboard *s_the;

Keyboard::Keyboard() {

    if (s_the) {
        CRASH("Should only be one Keyboard...\n");
    }

    Keymap::init();

    s_the = this;

    PIC::clear_interrupt_mask(PIC_KEYBOARD);

    INFO("Keyboard initialized!\n");
}

Keyboard::~Keyboard() {
}

Keyboard &Keyboard::the() {

    if (!s_the) {
        CRASH("Keyboard not instantiated!\n");
    }

    return *s_the;
}

/*

Scan Code Set
=============
0x43 -> Scan code set 1 <- Nope, I'm using this one apparently...
0x41 -> Scan code set 2 <- Getting scan code set shows 2, but key presses correspond to set 1?
0x3F -> Scan code set 3

*/
void Keyboard::get_current_scan_code_set() {

    write(PS2_DATA_PORT, KEYBOARD__GET_SET_SCAN_CODE_SET);
    ack();

    write(PS2_DATA_PORT, KEYBOARD__GET_CURRENT_SCAN_CODE_SET);
    ack();

    const unsigned char scan_code_set = read();
    kprintf("[[ KEYBOARD ]]: Using scan code set 0x%x\n", static_cast<unsigned>(scan_code_set));
}

void Keyboard::set_current_scan_code_set(unsigned int set) {

    write(PS2_DATA_PORT, KEYBOARD__GET_SET_SCAN_CODE_SET);
    ack();

    switch (set) {
        case 1:
            write(PS2_DATA_PORT, KEYBOARD__SET_CURRENT_SCAN_CODE_SET_1);
            break;
        case 2:
            write(PS2_DATA_PORT, KEYBOARD__SET_CURRENT_SCAN_CODE_SET_2);
            break;
        case 3:
            write(PS2_DATA_PORT, KEYBOARD__SET_CURRENT_SCAN_CODE_SET_3);
            break;
        default:
            CRASH("Invalid keyboard scan code!\n");
    }
    ack();
}

void Keyboard::ensure_scan_code_set_2() {
    set_current_scan_code_set(2);
}

void Keyboard::handle_interrupt() {
    for (;;) {

        const unsigned char status           = IO::inb(PS2_STATUS_PORT);
        const bool          can_read         = status & PS2_BYTE_READY;
        const bool          is_keyboard_data = (status & MOUSE__IS_MOUSE_DATA_BIT) == KEYBOARD__IS_NOT_MOUSE_DATA_BIT;

        if (!can_read || !is_keyboard_data) {
            return;
        }

        unsigned char data = IO::inb(PS2_DATA_PORT);
        (void)data;
        // kprintf("Keyboard Byte Received! %x\n", data);

        const bool left_shift_pressed  = data == 0x2A;
        const bool left_shift_released = data == 0xAA;
        if (left_shift_pressed) {
            m_left_shift_pressed = true;
            return;
        } else if (left_shift_released) {
            m_left_shift_pressed = false;
            return;
        }
        const bool right_shift_pressed  = data == 0x36;
        const bool right_shift_released = data == 0xB6;
        if (right_shift_pressed) {
            m_right_shift_pressed = true;
            return;
        } else if (right_shift_released) {
            m_right_shift_pressed = false;
            return;
        }

        const bool backspace_key_pressed = data == 0x0e;
        if (backspace_key_pressed) {
            Shell::backspace();
            return;
        }

        const bool space_key_pressed = data == 0x39;
        const bool enter_key_pressed = data == 0x1c;
        const bool range1            = data >= 0x10 && data <= 0x19;
        const bool range2            = data >= 0x1e && data <= 0x26;
        const bool range3            = data >= 0x2c && data <= 0x32;
        const bool is_in_range       = range1 || range2 || range3 || enter_key_pressed || space_key_pressed;
        if (!is_in_range) {
            return;
        }

        if (m_left_shift_pressed || m_right_shift_pressed) {
            Shell::putchar(Keymap::shift_map[data]);
        } else {
            Shell::putchar(Keymap::map[data]);
        }
    }
}

#pragma once

#include <devices/PS2Device.h>

#define KEYBOARD__IS_NOT_MOUSE_DATA_BIT       0x00
#define KEYBOARD__GET_SET_SCAN_CODE_SET       0xF0
#define KEYBOARD__GET_CURRENT_SCAN_CODE_SET   0x00
#define KEYBOARD__SET_CURRENT_SCAN_CODE_SET_1 0x01
#define KEYBOARD__SET_CURRENT_SCAN_CODE_SET_2 0x02
#define KEYBOARD__SET_CURRENT_SCAN_CODE_SET_3 0x03

class Keyboard : public PS2Device {

public:
    static Keyboard &the();

    Keyboard();
    ~Keyboard();

    void get_current_scan_code_set();
    void set_current_scan_code_set(unsigned int);
    void ensure_scan_code_set_2();

    void handle_interrupt();

    bool is_shift_pressed() { return m_left_shift_pressed || m_right_shift_pressed; }

private:
    void handle_keyboard_data(unsigned char);

    bool m_left_shift_pressed  = {false};
    bool m_right_shift_pressed = {false};
};

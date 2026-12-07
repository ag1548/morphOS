#pragma once

#include <devices/PS2Device.h>

#define KEYBOARD__IS_NOT_MOUSE_DATA_BIT     0x00
#define KEYBOARD__GET_SET_SCAN_CODE_SET     0xF0
#define KEYBOARD__GET_CURRENT_SCAN_CODE_SET 0x00

class Keyboard : public PS2Device {

public:
    static Keyboard &the();

    Keyboard();
    ~Keyboard();

    void get_current_scan_code_set();
    void handle_interrupt();

private:
};

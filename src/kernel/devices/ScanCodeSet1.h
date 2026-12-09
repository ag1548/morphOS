#pragma once

/*

Nitpick: Not entirely sure how to limit `released_scan_code` to non-print-screen and non-pause, but whatever for now ¯\_(ツ)_/¯
         Small puzzle for later :)

*/
constexpr unsigned char RELEASE_SCAN_CODE = 0x80;
constexpr unsigned char released_scan_code(unsigned char scan_code) {
    return static_cast<unsigned char>(RELEASE_SCAN_CODE | scan_code);
}

namespace SCAN_CODE_SET_1 {

/*

`released = pressed | 0x80`

*/

enum : unsigned char {
    ESCAPE        = 0x01,
    ONE_1         = 0x02,
    TWO_2         = 0x03,
    THREE_3       = 0x04,
    FOUR_4        = 0x05,
    FIVE_5        = 0x06,
    SIX_6         = 0x07,
    SEVEN_7       = 0x08,
    EIGHT_8       = 0x09,
    NINE_9        = 0x0A,
    ZERO_0        = 0x0B,
    MINUS         = 0x0C,
    EQUALS        = 0x0D,
    BACKSPACE     = 0x0E,
    TAB           = 0x0F,
    Q             = 0x10,
    W             = 0x11,
    E             = 0x12,
    R             = 0x13,
    T             = 0x14,
    Y             = 0x15,
    U             = 0x16,
    I             = 0x17,
    O             = 0x18,
    P             = 0x19,
    OPEN_BRACKET  = 0x1A,
    CLOSE_BRACKET = 0x1B,
    ENTER         = 0x1C,
    LEFT_CONTROL  = 0x1D,
    A             = 0x1E,
    S             = 0x1F,
    D             = 0x20,
    F             = 0x21,
    G             = 0x22,
    H             = 0x23,
    J             = 0x24,
    K             = 0x25,
    L             = 0x26,
    SEMICOLON     = 0x27,
    SINGLE_QUOTE  = 0x28,
    BACK_TICK     = 0x29,
    LEFT_SHIFT    = 0x2A,
    BACKSLASH     = 0x2B,
    Z             = 0x2C,
    X             = 0x2D,
    C             = 0x2E,
    V             = 0x2F,
    B             = 0x30,
    N             = 0x31,
    M             = 0x32,
    COMMA         = 0x33,
    PERIOD        = 0x34,
    FORWARDSLASH  = 0x35,
    RIGHT_SHIFT   = 0x36,
    KEYPAD_STAR   = 0x37,
    LEFT_ALT      = 0x38,
    SPACE         = 0x39,
    CAPSLOCK      = 0x3A,
    F1            = 0x3B,
    F2            = 0x3C,
    F3            = 0x3D,
    F4            = 0x3E,
    F5            = 0x3F,
    F6            = 0x40,
    F7            = 0x41,
    F8            = 0x42,
    F9            = 0x43,
    F10           = 0x44,
    NUMBERLOCK    = 0x45,
    SCROLLLOCK    = 0x46,
    KEYPAD_7      = 0x47,
    KEYPAD_8      = 0x48,
    KEYPAD_9      = 0x49,
    KEYPAD_MINUS  = 0x4A,
    KEYPAD_4      = 0x4B,
    KEYPAD_5      = 0x4C,
    KEYPAD_6      = 0x4D,
    KEYPAD_PLUS   = 0x4E,
    KEYPAD_1      = 0x4F,
    KEYPAD_2      = 0x50,
    KEYPAD_3      = 0x51,
    KEYPAD_0      = 0x52,
    KEYPAD_PERIOD = 0x53,
    F11           = 0x57,
    F12           = 0x58,
};

namespace _0xEO {

/*

These entries have an 0xE0 prefix.

`released = pressed | 0x80` only for the non-0xE0 value

*/
enum : unsigned char {
    MULTIMEDIA_PREVIOUS_TRACK = 0x10,
    MULTIMEDIA_NEXT_TRACK     = 0x19,
    KEYPAD_ENTER              = 0x1C,
    RIGHT_CONTROL             = 0x1D,
    MULTIMEDIA_MUTE           = 0x20,
    MULTIMEDIA_CALCULATOR     = 0x21,
    MULTIMEDIA_PLAY           = 0x22,
    MULTIMEDIA_STOP           = 0x24,
    MULTIMEDIA_VOLUME_DOWN    = 0x2E,
    MULTIMEDIA_VOLUME_UP      = 0x30,
    MULTIMEDIA_WWW_HOME       = 0x32,
    KEYPAD_FORWARDSLASH       = 0x35,
    RIGHT_ALT_OR_ALTGR        = 0x38,
    HOME                      = 0x47,
    CURSOR_UP                 = 0x48,
    PAGE_UP                   = 0x49,
    CURSOR_LEFT               = 0x4B,
    CURSOR_RIGHT              = 0x4D,
    END                       = 0x4F,
    CURSOR_DOWN               = 0x50,
    PAGE_DOWN                 = 0x51,
    INSERT                    = 0x52,
    DELETE                    = 0x53,
    LEFT_GUI                  = 0x5B,
    RIGHT_GUI                 = 0x5C,
    APPS                      = 0x5D,
    ACPI_POWER                = 0x5E,
    ACPI_SLEEP                = 0x5F,
    ACPI_WAKE                 = 0x63,
    MULTIMEDIA_WWW_SEARCH     = 0x65,
    MULTIMEDIA_WWW_FAVORITES  = 0x66,
    MULTIMEDIA_WWW_REFRESH    = 0x67,
    MULTIMEDIA_WWW_STOP       = 0x68,
    MULTIMEDIA_WWW_FORWARD    = 0x69,
    MULTIMEDIA_WWW_BACK       = 0x6A,
    MULTIMEDIA_MY_COMPUTER    = 0x6B,
    MULTIMEDIA_EMAIL          = 0x6C,
    MULTIMEDIA_MEDIA_SELECT   = 0x6D,
};

} // namespace _0xEO

/*

A separate interrupt is triggered as a sequence for each of these.

*/
enum : unsigned char {
    PRINT_SCREEN_PRESSED_1 = 0xE0,
    PRINT_SCREEN_PRESSED_2 = 0x2A,
    PRINT_SCREEN_PRESSED_3 = 0xE0,
    PRINT_SCREEN_PRESSED_4 = 0x37,
};
enum : unsigned char {
    PRINT_SCREEN_RELEASED_1 = 0xE0,
    PRINT_SCREEN_RELEASED_2 = 0xB7,
    PRINT_SCREEN_RELEASED_3 = 0xE0,
    PRINT_SCREEN_RELEASED_4 = 0xAA,
};
/*

A separate interrupt is triggered as a sequence for each of these.
Doesn't require a corresponding "release" ("pause pressed" behaves as if "released" immediately).

*/
enum : unsigned char {
    PAUSE_PRESSED_1 = 0xE1,
    PAUSE_PRESSED_2 = 0x1D,
    PAUSE_PRESSED_3 = 0x45,
    PAUSE_PRESSED_4 = 0xE1,
    PAUSE_PRESSED_5 = 0x9D,
    PAUSE_PRESSED_6 = 0xC5,
};

} // namespace SCAN_CODE_SET_1

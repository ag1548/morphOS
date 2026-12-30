#include <Shell.h>

#include <Apps.h>
#include <cat.h>
#include <common.h>
#include <Console.h>
#include <devices/Keyboard.h>
#include <devices/Keymap.h>

#define WELCOME_STR "                                _    ___  ___     \\/ \n"    \
                    "\\ /      ._ _ _  ___  _ _  ___ | |_ | . |/ __>  (\\/) \n"   \
                    "(oo)ooo  | ' ' |/ . \\| '_>| . \\| . || | |\\__ \\   )(  \n" \
                    " ||||||  |_|_|_|\\___/|_|  |  _/|_|_|\\___'<___/  (/\\) \n"  \
                    "                          |_|                    \n"         \
                    "====================================================\n"

#define PROMPT           "biochemist@eclosion $ "

#define CHAR_BUFFER_SIZE 1024

namespace Shell {

static unsigned int  num_chars_used;
static unsigned char byte_buffer[CHAR_BUFFER_SIZE]; // FIXME: Replace with AG::ByteBuffer? Or AG::String?

static void init_byte_buffer() {
    for (unsigned int i = 0; i < CHAR_BUFFER_SIZE; i++) {
        byte_buffer[i] = 0;
    }
    num_chars_used = 0;
}

static void reset() {
    for (unsigned int i = 0; i < num_chars_used; i++) {
        byte_buffer[i] = 0;
    }
    num_chars_used = 0;
}

static bool can_backspace() {
    return num_chars_used;
}

static bool can_putchar() {
    return num_chars_used < (CHAR_BUFFER_SIZE - 1);
}

static void print_opening_prompt() {
    Console::printf(WELCOME_STR "\n" PROMPT);
    Console::update_text_cursor();
}

static void print_prompt() {
    Console::printf(PROMPT);
}

void handle_backspace() {
    if (can_backspace()) {
        byte_buffer[num_chars_used] = 0;
        num_chars_used--;
        Console::backspace();
        Console::update_text_cursor();
    }
}

static void start_new_line() {
    Console::putchar('\n');
    Console::update_text_cursor();
}

static void putchar(unsigned char c) {
    Console::putchar(static_cast<int>(c));
    Console::update_text_cursor();
}

static bool buffer_contains_command() {
    return byte_buffer[0];
}
static void echo_command() {
    Console::printf("%s\n", byte_buffer);
}
void handle_enter() {

    start_new_line();

    if (buffer_contains_command()) {
        echo_command();
        // String default_app(CAT::name());
        // Apps::the().get_app(default_app)();
        Apps::the().get_app(0)();
    }

    reset();

    print_prompt();
    Console::update_text_cursor();
}

void handle_char(unsigned char data) {
    if (data == '\n') {
        CRASH("Function 'handle_car' received \\n");
    }
    if (can_putchar()) {
        const unsigned char c       = Keyboard::the().is_shift_pressed() ? Keymap::shift_map[data] : Keymap::map[data];
        byte_buffer[num_chars_used] = c;
        putchar(c);
        num_chars_used++;
    }
}

[[maybe_unused]] static void show_text_cursor_full_block() {
    Console::show_text_cursor(0, 15);
}

[[maybe_unused]] static void show_text_cursor_underline() {
    Console::show_text_cursor(14, 15);
}

void init() {
    new Apps;
    init_byte_buffer();
    reset();
    Console::move_text_cursor(0, 0);
    show_text_cursor_full_block();
    print_opening_prompt();
}

} // namespace Shell

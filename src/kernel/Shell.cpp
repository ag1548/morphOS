#include <Shell.h>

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

#define PROMPT "biochemist@eclosion $ "

namespace Shell {

static unsigned int num_chars_used;

static void reset() {
    num_chars_used = 0;
}

static bool can_backspace() {
    return num_chars_used;
}

static void print_opening_prompt() {
    Console::printf(WELCOME_STR "\n");
    Console::printf(PROMPT);
    Console::update_text_cursor();
}

void handle_backspace() {
    if (can_backspace()) {
        num_chars_used--;
        Console::backspace();
        Console::update_text_cursor();
    }
}

static void start_new_line() {

    // Console::debug_out_putchar('\n');
    Console::putchar('\n');

    // Console::debug_out("biochemist@eclosion $ ");
    Console::printf("biochemist@eclosion $ ");

    Console::update_text_cursor();
}

void putchar(unsigned char c) {

    if (c == '\n') {
        start_new_line();
        return;
    }

    // Console::debug_out_putchar(static_cast<int>(c));
    Console::putchar(static_cast<int>(c));

    Console::update_text_cursor();
}

void handle_enter() {
    reset();
    putchar('\n');
    Console::update_text_cursor();
}

void handle_char(unsigned char data) {
    num_chars_used++;
    if (Keyboard::the().is_shift_pressed()) {
        putchar(Keymap::shift_map[data]);
    } else {
        putchar(Keymap::map[data]);
    }
}

[[maybe_unused]] static void show_text_cursor_full_block() {
    Console::show_text_cursor(0, 15);
}

[[maybe_unused]] static void show_text_cursor_underline() {
    Console::show_text_cursor(14, 15);
}

void init() {
    reset();
    Console::move_text_cursor(0, 0);
    show_text_cursor_full_block();
    print_opening_prompt();
}

} // namespace Shell

#include <Shell.h>

#include <common.h>
#include <Console.h>

#define WELCOME_STR "                                _    ___  ___     \\/ \n"    \
                    "\\ /      ._ _ _  ___  _ _  ___ | |_ | . |/ __>  (\\/) \n"   \
                    "(oo)ooo  | ' ' |/ . \\| '_>| . \\| . || | |\\__ \\   )(  \n" \
                    " ||||||  |_|_|_|\\___/|_|  |  _/|_|_|\\___'<___/  (/\\) \n"  \
                    "                          |_|                    \n"         \
                    "====================================================\n"

namespace Shell {

void backspace() {
    Console::backspace();
    Console::update_text_cursor();
}

void start_new_line() {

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

void init() {

    kprintf(WELCOME_STR "\n");
    kprintf("biochemist@eclosion $ ");

    Console::move_text_cursor(7, 22);
    Console::show_text_cursor(0, 15); // Full Block
    // Console::show_text_cursor(14, 15); // Underline
}

} // namespace Shell

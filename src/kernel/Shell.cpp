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

void init() {

    kprintf(WELCOME_STR "\n");
    kprintf("biochemist@eclosion $ ");

    Console::move_text_cursor(7, 22);
    Console::show_text_cursor(0, 15); // Full Block
    // Console::show_text_cursor(14, 15); // Underline
}

} // namespace Shell

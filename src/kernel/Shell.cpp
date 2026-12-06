#include <Shell.h>

#include <common.h>
#include <Console.h>

namespace Shell {

void init() {

    kprintf("biochemist@eclosion $ ");

    Console::move_text_cursor(7, 22);
    Console::show_text_cursor(0, 15); // Full Block
    // Console::show_text_cursor(14, 15); // Underline
}

} // namespace Shell

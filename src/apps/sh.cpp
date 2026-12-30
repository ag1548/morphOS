#include <sh.h>

#include <AG/String.h>
#include <Console.h>

/*

POSIX compatible command shell

*/

namespace SH {

char app_name[3] = "sh";

String name() {
    return String(app_name);
}

int main() {

    // FIXME: TODO
    Console::printf("sh: POSIX compatible command shell");
    Console::update_text_cursor();

    return 0;
}

} // namespace SH

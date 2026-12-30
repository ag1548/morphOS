#include <su.h>

#include <AG/String.h>
#include <Console.h>

/*

Utility to change user ID

*/

namespace SU {

char app_name[3] = "su";

String name() {
    return String(app_name);
}

int main() {

    // FIXME: TODO
    Console::printf("su: Utility to change user ID");
    Console::update_text_cursor();

    return 0;
}

} // namespace SU

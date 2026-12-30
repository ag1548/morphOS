#include <kill.h>

#include <AG/String.h>
#include <Console.h>

/*

Utility to send signals to processes

*/

namespace KILL {

char app_name[5] = "kill";

String name() {
    return String(app_name);
}

int main() {

    // FIXME: TODO
    Console::printf("kill: Utility to send signals to processes");
    Console::update_text_cursor();

    return 0;
}

} // namespace KILL

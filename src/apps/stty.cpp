#include <stty.h>

#include <AG/String.h>
#include <Console.h>

/*

Utility to change and print terminal line settings

*/

namespace STTY {

char app_name[5] = "stty";

String name() {
    return String(app_name);
}

int main() {

    // FIXME: TODO
    Console::printf("stty: Utility to change and print terminal line settings");
    Console::update_text_cursor();

    return 0;
}

} // namespace STTY

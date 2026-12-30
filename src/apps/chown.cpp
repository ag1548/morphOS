#include <chown.h>

#include <AG/String.h>
#include <Console.h>

/*

Utility to change file owner and group

*/

namespace CHOWN {

char app_name[6] = "chown";

String name() {
    return String(app_name);
}

int main() {

    // FIXME: TODO
    Console::printf("chown: Utility to change file owner and group");
    Console::update_text_cursor();

    return 0;
}

} // namespace CHOWN

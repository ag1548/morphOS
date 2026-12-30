#include <login.h>

#include <AG/String.h>
#include <Console.h>

/*

Utility to begin a session on the system

*/

namespace LOGIN {

char app_name[6] = "login";

String name() {
    return String(app_name);
}

int main() {

    // FIXME: TODO
    Console::printf("login: Utility to begin a session on the system");
    Console::update_text_cursor();

    return 0;
}

} // namespace LOGIN

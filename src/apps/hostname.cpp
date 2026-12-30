#include <hostname.h>

#include <AG/String.h>
#include <Console.h>

/*

Utility to show or set the system's host name

*/

namespace HOSTNAME {

char app_name[9] = "hostname";

String name() {
    return String(app_name);
}

int main() {

    // FIXME: TODO
    Console::printf("hostname: Utility to show or set the system's host name");
    Console::update_text_cursor();

    return 0;
}

} // namespace HOSTNAME

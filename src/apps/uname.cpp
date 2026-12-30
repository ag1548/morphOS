#include <uname.h>

#include <AG/String.h>
#include <Console.h>

/*

Utility to print system information

*/

namespace UNAME {

char app_name[6] = "uname";

String name() {
    return String(app_name);
}

int main() {

    // FIXME: TODO
    Console::printf("uname: Utility to print system information");
    Console::update_text_cursor();

    return 0;
}

} // namespace UNAME

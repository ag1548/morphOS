#include <false.h>

#include <AG/String.h>
#include <Console.h>

/*

Utility to do nothing, unsuccessfully

*/

namespace FALSE {

char app_name[6] = "false";

String name() {
    return String(app_name);
}

int main() {

    // FIXME: TODO
    Console::printf("false: Utility to do nothing, unsuccessfully");
    Console::update_text_cursor();

    return 0;
}

} // namespace FALSE

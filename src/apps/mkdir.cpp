#include <mkdir.h>

#include <AG/String.h>
#include <Console.h>

/*

Utility to make directories

*/

namespace MKDIR {

char app_name[6] = "mkdir";

String name() {
    return String(app_name);
}

int main() {

    // FIXME: TODO
    Console::printf("mkdir: Utility to make directories");
    Console::update_text_cursor();

    return 0;
}

} // namespace MKDIR

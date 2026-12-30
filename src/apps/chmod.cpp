#include <chmod.h>

#include <AG/String.h>
#include <Console.h>

/*

Utility to change file access permissions

*/

namespace CHMOD {

char app_name[6] = "chmod";

String name() {
    return String(app_name);
}

int main() {

    // FIXME: TODO
    Console::printf("chmod: Utility to change file access permissions");
    Console::update_text_cursor();

    return 0;
}

} // namespace CHMOD

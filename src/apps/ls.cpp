#include <ls.h>

#include <AG/String.h>
#include <Console.h>

/*

Utility to list directory contents

*/

namespace LS {

char app_name[3] = "ls";

String name() {
    return String(app_name);
}

int main() {

    // FIXME: TODO
    Console::printf("ls: Utility to list directory contents");
    Console::update_text_cursor();

    return 0;
}

} // namespace LS

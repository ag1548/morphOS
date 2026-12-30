#include <cp.h>

#include <AG/String.h>
#include <Console.h>

/*

Utility to copy files and directories

*/

namespace CP {

char app_name[3] = "cp";

String name() {
    return String(app_name);
}

int main() {

    // FIXME: TODO
    Console::printf("cp: Utility to copy files and directories");
    Console::update_text_cursor();

    return 0;
}

} // namespace CP

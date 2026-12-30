#include <rm.h>

#include <AG/String.h>
#include <Console.h>

/*

Utility to remove files or directories

*/

namespace RM {

char app_name[3] = "rm";

String name() {
    return String(app_name);
}

int main() {

    // FIXME: TODO
    Console::printf("rm: Utility to remove files or directories");
    Console::update_text_cursor();

    return 0;
}

} // namespace RM

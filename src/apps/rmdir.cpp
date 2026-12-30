#include <rmdir.h>

#include <AG/String.h>
#include <Console.h>

/*

Utility to remove empty directories

*/

namespace RMDIR {

char app_name[6] = "rmdir";

String name() {
    return String(app_name);
}

int main() {

    // FIXME: TODO
    Console::printf("rmdir: Utility to remove empty directories");
    Console::update_text_cursor();

    return 0;
}

} // namespace RMDIR

#include <mknod.h>

#include <AG/String.h>
#include <Console.h>

/*

Utility to make block or character special files

*/

namespace MKNOD {

char app_name[6] = "mknod";

String name() {
    return String(app_name);
}

int main() {

    // FIXME: TODO
    Console::printf("mknod: Utility to make block or character special files");
    Console::update_text_cursor();

    return 0;
}

} // namespace MKNOD

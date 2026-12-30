#include <umount.h>

#include <AG/String.h>
#include <Console.h>

/*

Utility to unmount file systems

*/

namespace UMOUNT {

char app_name[7] = "umount";

String name() {
    return String(app_name);
}

int main() {

    // FIXME: TODO
    Console::printf("umount: Utility to unmount file systems");
    Console::update_text_cursor();

    return 0;
}

} // namespace UMOUNT

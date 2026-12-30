#include <mount.h>

#include <AG/String.h>
#include <Console.h>

/*

Utility to mount a filesystem

*/

namespace MOUNT {

char app_name[6] = "mount";

String name() {
    return String(app_name);
}

int main() {

    // FIXME: TODO
    Console::printf("mount: Utility to mount a filesystem");
    Console::update_text_cursor();

    return 0;
}

} // namespace MOUNT

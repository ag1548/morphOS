#include <sync.h>

#include <AG/String.h>
#include <Console.h>

/*

Utility to flush filesystem buffers

*/

namespace SYNC {

char app_name[5] = "sync";

String name() {
    return String(app_name);
}

int main() {

    // FIXME: TODO
    Console::printf("sync: Utility to flush filesystem buffers");
    Console::update_text_cursor();

    return 0;
}

} // namespace SYNC

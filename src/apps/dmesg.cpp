#include <dmesg.h>

#include <AG/String.h>
#include <Console.h>

/*

Utility to print or control the kernel message buffer

*/

namespace DMESG {

char app_name[6] = "dmesg";

String name() {
    return String(app_name);
}

int main() {

    // FIXME: TODO
    Console::printf("dmesg: Utility to print or control the kernel message buffer");
    Console::update_text_cursor();

    return 0;
}

} // namespace DMESG

#include <dmesg.h>

#include <Console.h>

/*

Utility to print or control the kernel message buffer

*/

namespace DMESG {

int main() {

    // FIXME: TODO
    Console::printf("dmesg: Utility to print or control the kernel message buffer");
    Console::update_text_cursor();

    return 0;
}

} // namespace DMESG

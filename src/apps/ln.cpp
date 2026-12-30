#include <ln.h>

#include <AG/String.h>
#include <Console.h>

/*

Utility to make links between files

*/

namespace LN {

char app_name[3] = "ln";

String name() {
    return String(app_name);
}

int main() {

    // FIXME: TODO
    Console::printf("ln: Utility to make links between files");
    Console::update_text_cursor();

    return 0;
}

} // namespace LN

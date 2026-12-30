#include <mv.h>

#include <AG/String.h>
#include <Console.h>

/*

Utility to move/rename files

*/

namespace MV {

char app_name[3] = "mv";

String name() {
    return String(app_name);
}

int main() {

    // FIXME: TODO
    Console::printf("mv: Utility to move/rename files");
    Console::update_text_cursor();

    return 0;
}

} // namespace MV

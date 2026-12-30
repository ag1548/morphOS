#include <dd.h>

#include <AG/String.h>
#include <Console.h>

/*

Utility to convert and copy a file

*/

namespace DD {

char app_name[3] = "dd";

String name() {
    return String(app_name);
}

int main() {

    // FIXME: TODO
    Console::printf("dd: Utility to convert and copy a file");
    Console::update_text_cursor();

    return 0;
}

} // namespace DD

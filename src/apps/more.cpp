#include <more.h>

#include <AG/String.h>
#include <Console.h>

/*

Utility to page through text

*/

namespace MORE {

char app_name[5] = "more";

String name() {
    return String(app_name);
}

int main() {

    // FIXME: TODO
    Console::printf("more: Utility to page through text");
    Console::update_text_cursor();

    return 0;
}

} // namespace MORE

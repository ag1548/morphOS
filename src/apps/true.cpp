#include <true.h>

#include <AG/String.h>
#include <Console.h>

/*

Utility to do nothing, successfully

*/

namespace TRUE {

char app_name[5] = "true";

String name() {
    return String(app_name);
}

int main() {

    // FIXME: TODO
    Console::printf("true: Utility to do nothing, successfully");
    Console::update_text_cursor();

    return 0;
}

} // namespace TRUE

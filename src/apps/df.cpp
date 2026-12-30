#include <df.h>

#include <AG/String.h>
#include <Console.h>

/*

Utility to report filesystem disk space usage

*/

namespace DF {

char app_name[3] = "df";

String name() {
    return String(app_name);
}

int main() {

    // FIXME: TODO
    Console::printf("df: Utility to report filesystem disk space usage");
    Console::update_text_cursor();

    return 0;
}

} // namespace DF

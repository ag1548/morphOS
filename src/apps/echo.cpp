#include <echo.h>

#include <AG/String.h>
#include <Console.h>

/*

Utility to display a line of text

*/

namespace ECHO {

char app_name[5] = "echo";

String name() {
    return String(app_name);
}

int main() {

    // FIXME: TODO
    Console::printf("echo: Utility to display a line of text");
    Console::update_text_cursor();

    return 0;
}

} // namespace ECHO

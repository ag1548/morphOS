#include <pwd.h>

#include <AG/String.h>
#include <Console.h>

/*

Utility to print name of current working directory

*/

namespace PWD {

char app_name[4] = "pwd";

String name() {
    return String(app_name);
}

int main() {

    // FIXME: TODO
    Console::printf("pwd: Utility to print name of current working directory");
    Console::update_text_cursor();

    return 0;
}

} // namespace PWD

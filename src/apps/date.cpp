#include <date.h>

#include <AG/String.h>
#include <Console.h>

/*

Utility to print or set the system data and time

*/

namespace DATE {

char app_name[5] = "date";

String name() {
    return String(app_name);
}

int main() {

    // FIXME: TODO
    Console::printf("date: Utility to print or set the system data and time");
    Console::update_text_cursor();

    return 0;
}

} // namespace DATE

#include <ps.h>

#include <AG/String.h>
#include <Console.h>

/*

Utility to report process status

*/

namespace PS {

char app_name[3] = "ps";

String name() {
    return String(app_name);
}

int main() {

    // FIXME: TODO
    Console::printf("ps: Utility to report process status");
    Console::update_text_cursor();

    return 0;
}

} // namespace PS

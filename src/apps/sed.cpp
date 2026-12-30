#include <sed.h>

#include <AG/String.h>
#include <Console.h>

/*

The `sed' stream editor

*/

namespace SED {

char app_name[4] = "sed";

String name() {
    return String(app_name);
}

int main() {

    // FIXME: TODO
    Console::printf("sed: The `sed' stream editor");
    Console::update_text_cursor();

    return 0;
}

} // namespace SED

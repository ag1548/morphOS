#include <cat.h>

#include <AG/String.h>
#include <Console.h>

/*

Utility to concatenate files to standard output

*/

namespace CAT {

char app_name[4] = "cat";

String name() {
    return String(app_name);
}

int main() {

    // FIXME: TODO
    Console::printf("cat: Utility to concatenate files to standard output");
    Console::update_text_cursor();

    return 0;
}

} // namespace CAT

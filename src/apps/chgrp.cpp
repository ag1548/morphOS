#include <chgrp.h>

#include <AG/String.h>
#include <Console.h>

/*

Utility to change file group ownership

*/

namespace CHGRP {

char app_name[6] = "chgrp";

String name() {
    return String(app_name);
}

int main() {

    // FIXME: TODO
    Console::printf("chgrp: Utility to change file group ownership");
    Console::update_text_cursor();

    return 0;
}

} // namespace CHGRP

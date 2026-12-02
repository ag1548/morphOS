#include <linker_defines.h>

#include <common.h>

extern "C" int __cxa_atexit(void (*)(void *), void *, void *) {
    CRASH("You shouldn't be here...\n");
    return 0;
}

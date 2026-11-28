#include <linker_defines.h>

#include <arch/i386/CPU.h>
#include <common.h>

extern "C" int __cxa_atexit(void (*)(void *), void *, void *) {
    kprintf("[[ ERROR ]] You shouldn't be here...\n");
    CPU::hang();
    return 0;
}

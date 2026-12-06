#include <arch/i386/CPU.h>
#include <arch/i386/GDT.h>
#include <arch/i386/IDT.h>
#include <arch/i386/multiboot.h>
#include <arch/i386/PIC.h>
#include <arch/i386/PIT.h>
#include <arch/i386/SSE.h>
#include <devices/Keyboard.h>
#include <devices/Mouse.h>
#include <heap/kmalloc.h>
#include <memory/FrameAllocator.h>
#include <memory/virtual/MemoryManager.h>
#include <Shell.h>

#define WELCOME_STR "                                _    ___  ___     \\/ \n"    \
                    "\\ /      ._ _ _  ___  _ _  ___ | |_ | . |/ __>  (\\/) \n"   \
                    "(oo)ooo  | ' ' |/ . \\| '_>| . \\| . || | |\\__ \\   )(  \n" \
                    " ||||||  |_|_|_|\\___/|_|  |  _/|_|_|\\___'<___/  (/\\) \n"  \
                    "                          |_|                    \n"         \
                    "====================================================\n"

extern "C" void cmain() {

    Console::init();

    Multiboot::init();

    kprintf(WELCOME_STR "\n");

    SSE::init();

    PIC::init();
    GDT::init();
    IDT::init();
    PIT::init();

    KMALLOC::init();
    FrameAllocator::init();
    MemoryManager::init();

    Keyboard::init();
    Mouse::init();

    CPU::set_interrupt_flag();

    Shell::init();

    CPU::idle_loop();
}

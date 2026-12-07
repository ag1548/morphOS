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

extern "C" void cmain() {

    Console::init();

    Multiboot::init();

    SSE::init();

    PIC::init();
    GDT::init();
    IDT::init();
    PIT::init();

    KMALLOC::init();
    FrameAllocator::init();
    MemoryManager::init();

    Mouse::init();

    new Keyboard;
    // Keyboard::the().get_current_scan_code_set();

    CPU::set_interrupt_flag();

    Shell::init();

    CPU::idle_loop();
}

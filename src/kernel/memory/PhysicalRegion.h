#pragma once

#include <arch/i386/CPU.h>
#include <common.h>
#include <memory/FrameAllocator.h>
#include <memory/PhysicalAddress.h>

class PhysicalRegion {

public:
    // FIXME: Temporary for `PhysicalRegion physical_regions[2];`!
    //        (1) Construct the regions statically, or
    //        (2) Generate the physical regions dynamically by parsing memory maps
    //            NOTE: You know where the kernel begins and ends (`kernel_mem_start`, `kernel_mem_end`).
    //                  Remove that area from consideration for the allocator.
    PhysicalRegion()
        : start(0)
        , end(0) {}

    PhysicalRegion(PhysicalAddress start, PhysicalAddress end)
        : start(start)
        , end(end) {}

    PhysicalAddress get_start_address() { return start; }
    PhysicalAddress get_end_address() { return end; }

private:
    void assert_page_alignment() {
        unsigned long long range     = (unsigned long long)end.get() - (unsigned long long)start.get();
        unsigned long long remainder = range % PAGE_SIZE;
        if (remainder) {
            kprintf("Physical region not page aligned!\n");
            kprintf("    start - 0x%x\n", start);
            kprintf("    end   - 0x%x\n", end);
            kprintf("    r     - 0x%x\n", remainder);
            CPU::hang();
        }
    }

    PhysicalAddress start;
    PhysicalAddress end;
};

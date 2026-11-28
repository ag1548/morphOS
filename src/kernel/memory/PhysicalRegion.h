#pragma once

#include <AG/DynamicBitmap.h>
#include <arch/i386/CPU.h>
#include <common.h>
#include <memory/FrameAllocator.h>
#include <memory/PhysicalAddress.h>

/////////////////////////////////////////////////
// FIXME: Copy/Move Assignment/Constructors!!! //
/////////////////////////////////////////////////

class PhysicalRegion {

public:
    // FIXME: Temporary for `PhysicalRegion physical_regions[2];`!
    //        (1) Construct the regions statically, or
    //        (2) Generate the physical regions dynamically by parsing memory maps
    //            NOTE: You know where the kernel begins and ends (`kernel_mem_start`, `kernel_mem_end`).
    //                  Remove that area from consideration for the allocator.
    PhysicalRegion()
        : start(0)
        , end(0) {
        assert_page_alignment();
    }

    PhysicalRegion(PhysicalAddress start, PhysicalAddress end)
        : start(start)
        , end(end) {
        assert_page_alignment();
        resize();
    }

    PhysicalRegion &operator=(PhysicalRegion &&other) {
        if (this != &other) {
            start  = other.start;
            end    = other.end;
            bitmap = other.bitmap;
        }
        return *this;
    }

    PhysicalAddress get_start_address() const { return start; }
    PhysicalAddress get_end_address() const { return end; }

private:
    void assert_page_alignment() const {
        const unsigned long long range     = (unsigned long long)end.get() - (unsigned long long)start.get();
        const unsigned long long remainder = range % PAGE_SIZE;
        if (remainder) {
            kprintf("Physical region not page aligned!\n");
            kprintf("    start - 0x%x\n", start);
            kprintf("    end   - 0x%x\n", end);
            kprintf("    r     - 0x%x\n", remainder);
            CPU::hang();
        }
    }

    void resize() {
        const unsigned long long range       = (unsigned long long)end.get() - (unsigned long long)start.get();
        const unsigned long long bits_needed = range / PAGE_SIZE / BITS_PER_UNSIGNED_CHAR;
        bitmap.resize(bits_needed);
    }

    PhysicalAddress start;
    PhysicalAddress end;
    DynamicBitmap   bitmap;
};

#pragma once

#include <AG/DynamicBitmap.h>
#include <arch/i386/CPU.h>
#include <common.h>
#include <memory/common.h>
#include <memory/FrameAllocator.h>
#include <memory/PhysicalAddress.h>

/*
Generate the physical regions dynamically by parsing memory maps
    NOTE: You know where the kernel begins and ends (`kernel_mem_start`, `kernel_mem_end`).
          Remove that area from consideration for the allocator.
    FIXME: Copy/Move Assignment/Constructors!!!
*/

#define PHYSICAL_REGION_NAME_LENGTH 32

class PhysicalRegion {

public:
    PhysicalRegion()
        : start(0ULL)
        , end(0ULL) {}

    void init(unsigned long long start_, unsigned long long end_, const char *new_name) {

        start.set(start_);
        end.set(end_);

        set_name(new_name);

        assert_page_alignment();
    }

    PhysicalAddress get_start_address() const { return start; }
    PhysicalAddress get_end_address() const { return end; }
    const char     *get_name() const { return name; }

    // template<int N>
    // Page allocate_page(Bitmap<N>& bitmap) {
    //     return some page
    // }

private:
    void assert_page_alignment() const {
        const unsigned long long range     = (unsigned long long)end.get() - (unsigned long long)start.get();
        const unsigned long long remainder = range % PAGE_SIZE;
        if (remainder) {
            CRASH("Physical region not page aligned!\n"
                  "    start     - 0x%08x%08x\n"
                  "    end       - 0x%08x%08x\n"
                  "    range     - 0x%08x%08x\n"
                  "    remainder - 0x%08x%08x\n",
                  (unsigned int)((start.get() >> 32) & 0xFFFFFFFF),
                  (unsigned int)(start.get() & 0xFFFFFFFF),
                  (unsigned int)((end.get() >> 32) & 0xFFFFFFFF),
                  (unsigned int)(end.get() & 0xFFFFFFFF),
                  (unsigned int)((range >> 32) & 0xFFFFFFFF),
                  (unsigned int)(range & 0xFFFFFFFF),
                  (unsigned int)((remainder >> 32) & 0xFFFFFFFF),
                  (unsigned int)(remainder & 0xFFFFFFFF));
        }
    }

    void set_name(const char *new_name) {
        for (int i = 0; i < PHYSICAL_REGION_NAME_LENGTH; i++) {
            name[i] = new_name[i];
        }
    }

    // NOTE: Can be used after dynamic construction implementation is in place
    // void resize() {
    //     const unsigned long long range       = (unsigned long long)end.get() - (unsigned long long)start.get();
    //     const unsigned long long bits_needed = range / PAGE_SIZE / BITS_PER_UNSIGNED_CHAR;
    //     bitmap.resize(bits_needed);
    // }

    PhysicalAddress start;
    PhysicalAddress end;

    char name[PHYSICAL_REGION_NAME_LENGTH] = {0};
};

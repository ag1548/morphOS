#pragma once

#include <arch/i386/CPU.h>
#include <common.h>
#include <LibC/string.h>
#include <memory/common.h>
#include <memory/PhysicalAddress.h>
#include <memory/virtual/common.h>
#include <memory/virtual/PageDirectory.h>
#include <sys/types.h>

#define PAGE_PRESENT 1ull

/*

The Page Directory Pointer Table lives hardcoded at address `virtual_memory_data_structures` defined in `boot.S`.

Page Directory 1 lives hardcoded at address `virtual_memory_data_structures` + PAGE_SIZE * 1
Page Directory 2 lives hardcoded at address `virtual_memory_data_structures` + PAGE_SIZE * 2
Page Directory 3 lives hardcoded at address `virtual_memory_data_structures` + PAGE_SIZE * 3
Page Directory 4 lives hardcoded at address `virtual_memory_data_structures` + PAGE_SIZE * 4

Having all 4 page directories just avoids having to make them later...

*/
class PageDirectoryPointerTable {

public:
    void reset() {
        // for (unsigned int i = 0; i < 4; i++) {
        //     pd_ptrs[i] = 0;
        // }
        memset(static_cast<void *>(pd_ptrs), 0, PAGE_SIZE);
    }

    void init(const unsigned int vmds) {

        reset();

        unsigned long long pd_addr = 0ull;

        // Page Directory 1
        //   - Create it "over there"
        PageDirectory &pd0 = create_page_directory_at_addr(PhysicalAddress(vmds + PAGE_SIZE * 1));
        pd0.reset();
        //   - Set the pdpt value to "over there"
        pd_addr = reinterpret_cast<unsigned int>(&pd0);
        set_pd_addr(0, pd_addr);
        set_pd_present(0);

        // Page Directory 2
        PageDirectory &pd1 = create_page_directory_at_addr(PhysicalAddress(vmds + PAGE_SIZE * 2));
        pd1.reset();
        pd_addr = reinterpret_cast<unsigned int>(&pd1);
        set_pd_addr(1, pd_addr);
        set_pd_not_present(1);

        // Page Directory 3
        PageDirectory &pd2 = create_page_directory_at_addr(PhysicalAddress(vmds + PAGE_SIZE * 3));
        pd2.reset();
        pd_addr = reinterpret_cast<unsigned int>(&pd2);
        set_pd_addr(2, pd_addr);
        set_pd_not_present(2);

        // Page Directory 4
        PageDirectory &pd3 = create_page_directory_at_addr(PhysicalAddress(vmds + PAGE_SIZE * 4));
        pd3.reset();
        pd_addr = reinterpret_cast<unsigned int>(&pd3);
        set_pd_addr(3, pd_addr);
        set_pd_not_present(3);
    }

    PageDirectory &operator[](const size_t idx) {
        return get_pd(idx);
    }

    /*

    NOTE: The Page Directories are always present, they are hard-coded...

    */
    PageDirectory &get_pd(const unsigned int idx) const {

        if (idx >= NUM_TOTAL_PAGE_DIRECTORIES) {
            CRASH("There are only 4 page directories... requested [%x]?\n", idx);
        }

        // FIXME: Remove this later...?
        if (!pd_ptrs[idx]) {
            CRASH("PDPT::get_pd(idx) called with pd_ptrs[idx]-value of 0!\n");
        }

        return *reinterpret_cast<PageDirectory *>(pd_ptrs[idx] & 0xFFFFF000);
    }

    void set_pd_addr(const unsigned int idx, const unsigned long long addr) {
        INFO("    PDPT::set_pd_addr[%x]        = 0x%08x%08x\n", idx, (unsigned int)(addr >> 32), (unsigned int)(addr & 0xFFFFFFFF));
        pd_ptrs[idx] = addr;
    }

    void set_pd_present(const unsigned int idx) {
        INFO("    PDPT::set_pd_present[%x]     = 0x%08x%08x -> ", idx, (unsigned int)(pd_ptrs[idx] >> 32), (unsigned int)(pd_ptrs[idx] & 0xFFFFFFFF));
        pd_ptrs[idx] |= PAGE_PRESENT;
        INFO_NO_HEADER("0x%08x%08x\n", (unsigned int)(pd_ptrs[idx] >> 32), (unsigned int)(pd_ptrs[idx] & 0xFFFFFFFF));
    }

    void set_pd_not_present(const unsigned int idx) {
        INFO("    PDPT::set_pd_not_present[%x] = 0x%08x%08x -> ", idx, (unsigned int)(pd_ptrs[idx] >> 32), (unsigned int)(pd_ptrs[idx] & 0xFFFFFFFF));
        pd_ptrs[idx] &= ~(PAGE_PRESENT);
        INFO_NO_HEADER("0x%08x%08x\n", (unsigned int)(pd_ptrs[idx] >> 32), (unsigned int)(pd_ptrs[idx] & 0xFFFFFFFF));
    }

private:
    PageDirectory &create_page_directory_at_addr(PhysicalAddress addr) {
        return *reinterpret_cast<PageDirectory *>(addr.get());
    }

    unsigned long long pd_ptrs[4] = {0, 0, 0, 0};
};

static_assert(sizeof(PageDirectoryPointerTable) == (8 * 4));

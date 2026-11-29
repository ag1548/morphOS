#include <memory/virtual/MemoryManager.h>

#include <arch/i386/ControlRegisters.h>
#include <common.h>
#include <memory/FrameAllocator.h>
#include <memory/PhysicalAddress.h>
#include <memory/virtual/PageDirectoryPointerTable.h>
#include <string.h>

#define NUM_TOTAL_PAGE_DIRECTORIES 4
#define NUM_INITIAL_PAGE_TABLES    8

namespace MemoryManager {

extern "C" {
PageDirectoryPointerTable *virtual_memory_data_structures_ptr;
}
PageDirectoryPointerTable &pdpt() {
    return *virtual_memory_data_structures_ptr;
}

PageDirectory &create_page_directory_at_addr(PhysicalAddress addr) {
    return *reinterpret_cast<PageDirectory *>(addr.get());
}

void move_pdpt_into_cr3() {

    const unsigned int vmds = reinterpret_cast<unsigned int>(virtual_memory_data_structures_ptr);

    INFO("Assigning %x to cr3...", vmds);
    asm volatile("mov %0, %%cr3"
                 :
                 : "r"(vmds)
                 : "memory");
    kprintf("DONE!\n", vmds);
}

/*

The Page Directory Pointer Table lives hardcoded at address `virtual_memory_data_structures` defined in `boot.S`.

Page Directory 1 lives hardcoded at address `virtual_memory_data_structures` + PAGE_SIZE * 1
Page Directory 2 lives hardcoded at address `virtual_memory_data_structures` + PAGE_SIZE * 2
Page Directory 3 lives hardcoded at address `virtual_memory_data_structures` + PAGE_SIZE * 3
Page Directory 4 lives hardcoded at address `virtual_memory_data_structures` + PAGE_SIZE * 4

Having all 4 page directories just avoids having to make them later...

*/
void construct_page_directory_pointer_table_and_page_directories() {

    const unsigned int vmds = reinterpret_cast<unsigned int>(virtual_memory_data_structures_ptr);
    INFO("Creating VM Data Structures at addr: %x ...", vmds);

    // Page Directory Pointer Table
    pdpt().reset();

    unsigned long long pd_addr = 0;

    // Page Directory 1
    PageDirectory &pd0 = create_page_directory_at_addr(PhysicalAddress(vmds + PAGE_SIZE * 1));
    pd_addr            = reinterpret_cast<unsigned int>(&pd0);
    pdpt().set_pd_addr(0, pd_addr);
    pdpt().set_pd_present(0);

    // Page Directory 2
    PageDirectory &pd1 = create_page_directory_at_addr(PhysicalAddress(vmds + PAGE_SIZE * 2));
    pd_addr            = reinterpret_cast<unsigned int>(&pd1);
    pdpt().set_pd_addr(1, pd_addr);
    pdpt().set_pd_not_present(1);

    // Page Directory 3
    PageDirectory &pd2 = create_page_directory_at_addr(PhysicalAddress(vmds + PAGE_SIZE * 3));
    pd_addr            = reinterpret_cast<unsigned int>(&pd2);
    pdpt().set_pd_addr(2, pd_addr);
    pdpt().set_pd_not_present(2);

    // Page Directory 4
    PageDirectory &pd3 = create_page_directory_at_addr(PhysicalAddress(vmds + PAGE_SIZE * 4));
    pd_addr            = reinterpret_cast<unsigned int>(&pd3);
    pdpt().set_pd_addr(3, pd_addr);
    pdpt().set_pd_not_present(3);

    kprintf("DONE!\n");
}

// PageTable& get_low_page_table(unsigned int i) {
//     // TODO
// }

void construct_page_tables_required_for_identity_mapping() {

    const unsigned int vmds = reinterpret_cast<unsigned int>(virtual_memory_data_structures_ptr);
    PhysicalAddress    first_page_table_base_address(vmds + PAGE_SIZE + (PAGE_SIZE * NUM_TOTAL_PAGE_DIRECTORIES));

    for (unsigned int i = 0; i < NUM_INITIAL_PAGE_TABLES; i++) {
        PhysicalAddress starting_address(first_page_table_base_address.get() + (i * PAGE_SIZE));
        memset(reinterpret_cast<void *>(starting_address.get()), 0, PAGE_SIZE);
    }
}

void create_virtual_memory_data_structures() {
    construct_page_directory_pointer_table_and_page_directories();
    construct_page_tables_required_for_identity_mapping();
}

/*

Since we have sections of RAM that are above the 0x1_00_00_00_00 boundary.

*/
// clang-format off
void turn_on_physical_address_extension() {
    INFO("Turning on PAE...");
    asm volatile("mov %%cr4,                   %%eax\n\t"
                 "or  $" STRINGIFY(PAE_BIT) ", %%eax\n\t"
                 "mov %%eax,                   %%cr4\n\t"
                :
                :
                : "eax", "cc", "memory");
    kprintf("DONE!\n");
}
// clang-format on

/*

_Must_ be loaded before this point... See Intel manual Vol 3, Section 11.8

    - IDT
    - GDT
    - At least one Page Directory and one Page Table
    - <A few others...>

*/
// clang-format off
void turn_on_paging() {
    INFO("Turning on PAE...");
    // See Intel manual Vol 3, 11.9.1 - which requires a far jump immediately after the `mov into cr0`
    asm volatile("mov %%cr0,                 %%eax\n\t"
                 "or $" STRINGIFY(PG_BIT) ", %%eax\n\t" // Paging Enable
                 "or $" STRINGIFY(PE_BIT) ", %%eax\n\t" // Protection Enable
                 "mov %%eax,                 %%cr0\n\t"
                 "ljmp $0x08, $1f\n\t" // The Code segment descriptor is 8 bytes (0x08) from the GDT pointer; and can only be changed by a `ljmp` (not a mov)
                 "1:\n\t"
                     :
                     :
                     : "eax", "memory");

    kprintf("DONE!\n");
}
// clang-format on

void init() {

    create_virtual_memory_data_structures();

    turn_on_physical_address_extension();
    move_pdpt_into_cr3();

    // // Make null dereferences crash.
    // map_protected(VirtualAddress(0), PAGE_SIZE);

    // // The bottom 8 MB (except for the null page) are identity mapped & supervisor only.
    // // Every process shares these mappings.
    // create_identity_mapping(kernel_page_directory(), VirtualAddress(PAGE_SIZE), (8 * MB) - PAGE_SIZE);

    // // Disable execution from 0MB through 1MB (BIOS data, legacy things, ...)
    // for (size_t i = 0; i < (1 * MB); ++i)
    //     ensure_pte(kernel_page_directory(), VirtualAddress(i)).set_execute_disabled(true);

    // // Disable execution from 2MB through 8MB (kmalloc, kmalloc_eternal, slabs, page tables, ...)
    // for (size_t i = 1; i < 4; ++i)
    //     kernel_page_directory().table().directory(0)[i].set_execute_disabled(true);

    turn_on_paging();

    // Get a page fault to trigger
    // Handle page faults :^)

    INFO("Memory Manager initialized!\n");
}

} // namespace MemoryManager

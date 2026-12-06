#include <memory/virtual/MemoryManager.h>

#include <arch/i386/ControlRegisters.h>
#include <common.h>
#include <memory/common.h>
#include <memory/FrameAllocator.h>
#include <memory/PhysicalAddress.h>
#include <memory/virtual/common.h>
#include <memory/virtual/PageDirectoryPointerTable.h>
#include <memory/virtual/VirtualAddress.h>
#include <string.h>

namespace MemoryManager {

extern "C" {
PageDirectoryPointerTable *virtual_memory_data_structures_ptr;
}
PageDirectoryPointerTable &pdpt() {
    return *virtual_memory_data_structures_ptr;
}

void construct_page_directory_pointer_table_and_page_directories() {

    const unsigned int vmds = reinterpret_cast<unsigned int>(virtual_memory_data_structures_ptr);
    INFO("Creating VM Data Structures at addr: %x ...\n", vmds);

    // Page Directory Pointer Table (Page Directories are init'ed inside...)
    pdpt().init(vmds);

    INFO("DONE!\n");
}

void construct_page_tables_and_identity_map_initial_pages() {

    static_assert(NUM_INITIAL_PAGE_TABLES == 8);

    const unsigned int vmds = reinterpret_cast<unsigned int>(virtual_memory_data_structures_ptr);
    PhysicalAddress    first_page_table_base_addr(vmds + PAGE_SIZE + (PAGE_SIZE * NUM_TOTAL_PAGE_DIRECTORIES));

    // Point Page Directory 0's initial Entries to initial page tables
    PageDirectory &pd0 = pdpt()[0];
    for (unsigned int current_entry = 0; current_entry < NUM_INITIAL_PAGE_TABLES; current_entry++) {
        PageDirectoryEntry &pde                        = pd0[current_entry];
        const unsigned int  addr_of_current_page_table = first_page_table_base_addr.get() + (current_entry * PAGE_SIZE);
        pde.set_page_table_base_addr(addr_of_current_page_table);
        pde.set_present(true);
        pde.set_user_allowed(false);
        pde.set_writable(true);
    }

    // Reset those initial page tables
    for (unsigned int current_entry = 0; current_entry < NUM_INITIAL_PAGE_TABLES; current_entry++) {
        const PageDirectoryEntry &pde = pd0[current_entry];
        PageTable                &pt  = pde.get_present_page_table();
        pt.reset();
    }

    // Null out the first PageTableEntry of the first PageTable to make dereferencing NULL ptrs crash
    {
        const PageDirectoryEntry &pde          = pd0[0];
        PageTable                &pt           = pde.get_present_page_table();
        PageTableEntry           &the_null_pte = pt[0];
        the_null_pte.set_physical_page_base_addr(0);
        the_null_pte.set_present(false);
        the_null_pte.set_user_allowed(false);
        the_null_pte.set_writable(false);
    }

    // Now, identity map the first 16 MB (skipping the null page table entry)
    // Offset starts at byte 4096, and every virtual address is mapped to a physical address in RAM in increments of 4096 bytes (the page size)...
    constexpr unsigned int total_page_table_entries = NUM_ENTRIES_PER_PAGE_TABLE * NUM_INITIAL_PAGE_TABLES;
    for (unsigned int current_entry = 1, offset = PAGE_SIZE;
         current_entry < total_page_table_entries;
         current_entry++, offset += PAGE_SIZE) {

        PageTableEntry &pte = *reinterpret_cast<PageTableEntry *>(first_page_table_base_addr.get() + (current_entry * sizeof(PageTableEntry)));
        pte.set_physical_page_base_addr(offset);
        pte.set_present(true);
        pte.set_user_allowed(false);
        pte.set_writable(true);
    }
}

// TODO
// void disable_execution_for_first_megabyte() {
//     // Disable execution from 0MB through 1MB (BIOS data, legacy things, ...)
//     for (size_t i = 0; i < (1 * MB); ++i)
//         ensure_pte(kernel_page_directory(), VirtualAddress(i)).set_execute_disabled(true);
// }

// TODO
// void disable_execution_for_non_kernel_image_memory() {
//     // Disable execution from 8MB through 16MB (kmalloc, ...)
//     for (size_t i = 1; i < 4; ++i)
//         kernel_page_directory().table().directory(0)[i].set_execute_disabled(true);
// }

void create_virtual_memory_data_structures() {
    construct_page_directory_pointer_table_and_page_directories();
    construct_page_tables_and_identity_map_initial_pages();
}

void move_pdpt_into_cr3() {

    const unsigned int vmds = reinterpret_cast<unsigned int>(virtual_memory_data_structures_ptr);

    INFO("Assigning %x to cr3...", vmds);
    asm volatile("mov %0, %%cr3"
                 :
                 : "r"(vmds)
                 : "memory");
    INFO_NO_HEADER("DONE!\n", vmds);
}

/*

Since we have sections of RAM that are above the 0x1_00_00_00_00 boundary.

*/
void turn_on_physical_address_extension() {

    INFO("Turning on PAE...");

    // clang-format off
    asm volatile("mov %%cr4,                   %%eax\n\t"
                 "or  $" STRINGIFY(PAE_BIT) ", %%eax\n\t"
                 "mov %%eax,                   %%cr4\n\t"
                :
                :
                : "eax", "cc", "memory");
    // clang-format on

    INFO_NO_HEADER("DONE!\n");
}

/*

After this function runs, every linear address will be translated via the CPU's paging system into a physical one!
In order to access those physical addresses, the page directory/table entries "must be present" at the time of access.
Otherwise, page fault.
This is how virtual memory is "backed" by physical memory.

TODO: "If you want to set pages as read-only for both userspace and supervisor, replace 0x80000001 above with 0x80010001, which also sets the WP bit. "
      Look into what using the WP-bit implies.

*/
void turn_on_paging() {

    INFO("Turning on paging...");

    // See Intel manual Vol 3, 11.9.1 - which requires a far jump immediately after the `mov into cr0`
    // clang-format off
    asm volatile("mov %%cr0,                 %%eax\n\t"
                 "or $" STRINGIFY(PG_BIT) ", %%eax\n\t" // Paging Enable
                 "or $" STRINGIFY(PE_BIT) ", %%eax\n\t" // Protection Enable
                 "mov %%eax,                 %%cr0\n\t"
                 "ljmp $0x08, $1f\n\t" // The Code segment descriptor is 8 bytes (0x08) from the GDT pointer; and can only be changed by a `ljmp` (not a mov)
                 "1:\n\t"
                     :
                     :
                     : "eax", "memory");
    // clang-format on

    INFO_NO_HEADER("DONE!\n");
}

void flush_tlb(VirtualAddress vaddr) {
    asm volatile("invlpg %0"
                 :
                 : "m"(*(char *)vaddr.get())
                 : "memory");
}

void init() {

    create_virtual_memory_data_structures();

    move_pdpt_into_cr3();
    turn_on_physical_address_extension();
    turn_on_paging();

    INFO("Memory Manager initialized!\n");
}

} // namespace MemoryManager

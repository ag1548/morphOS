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

void move_pdpt_into_cr3() {

    const unsigned int vmds = reinterpret_cast<unsigned int>(virtual_memory_data_structures_ptr);

    INFO("Assigning %x to cr3...", vmds);
    asm volatile("mov %0, %%cr3"
                 :
                 : "r"(vmds)
                 : "memory");
    kprintf("DONE!\n", vmds);
}

void construct_page_directory_pointer_table_and_page_directories() {

    const unsigned int vmds = reinterpret_cast<unsigned int>(virtual_memory_data_structures_ptr);
    INFO("Creating VM Data Structures at addr: %x ...", vmds);

    // Page Directory Pointer Table (Page Directories are init'ed inside...)
    pdpt().init(vmds);

    INFO("DONE!\n");
}

void construct_page_tables_required_for_identity_mapping() {

    static_assert(NUM_INITIAL_PAGE_TABLES == 8);

    const unsigned int vmds = reinterpret_cast<unsigned int>(virtual_memory_data_structures_ptr);
    PhysicalAddress    first_page_table_base_address(vmds + PAGE_SIZE + (PAGE_SIZE * NUM_TOTAL_PAGE_DIRECTORIES));

    // Point initial Page Directory Entries to first few page tables
    PageDirectory &pd = pdpt().get_pd(0);
    for (unsigned int current_entry = 0; current_entry < NUM_INITIAL_PAGE_TABLES; current_entry++) {
        PageDirectoryEntry &pde = pd.get_entry(current_entry);
        pde.set_page_table_base(first_page_table_base_address.get() + (current_entry * PAGE_SIZE));
        pde.set_present(true);
        pde.set_user_allowed(false);
        pde.set_writable(true);
    }

    // Reset the page tables
    for (unsigned int i = 0; i < NUM_INITIAL_PAGE_TABLES; i++) {
        PageTable &pt = *reinterpret_cast<PageTable *>(first_page_table_base_address.get() + (i * PAGE_SIZE));
        pt.reset();
    }

    // Make dereferencing NULL crash
    PageTableEntry &null_pte = *reinterpret_cast<PageTableEntry *>(first_page_table_base_address.get());
    null_pte.set_physical_page_base(0);
    null_pte.set_present(false);
    null_pte.set_user_allowed(false);
    null_pte.set_writable(false);

    // Identity map the first 16 MB
    constexpr unsigned int total_page_table_entries = NUM_ENTRIES_PER_PAGE_TABLE * NUM_INITIAL_PAGE_TABLES;
    for (unsigned int current_entry = 1, offset = PAGE_SIZE;
         current_entry < total_page_table_entries;
         current_entry++, offset += PAGE_SIZE) {

        PageTableEntry &pte = *reinterpret_cast<PageTableEntry *>(first_page_table_base_address.get() + (current_entry * sizeof(PageTableEntry)));
        pte.set_physical_page_base(offset);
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

NOTE: Interrupts are not enabled when init'ing, so it's fine? But be wary if you enable interrupts after enabling paging but before defining your Interrupt Descriptor Table!

_Must_ be loaded before this point... See Intel manual Vol 3, Section 11.8

    - IDT
    - GDT
    - At least one Page Directory and one Page Table
    - <A few others...>

*/
// clang-format off
void turn_on_paging() {
    INFO("Turning on paging...");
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

/*

Defines a section for Virtual Memory, including:

    1 page directory pointer table
    4 page directories
    8 page tables for identity mapping bottom 16 MB

*/

#define PAGE_SIZE            4096
#define TOTAL_PAGES_REQUIRED 13

    .section .vm_structs, "aw", @nobits
    .align PAGE_SIZE

    .global virtual_memory_data_structures
virtual_memory_data_structures:

    .skip PAGE_SIZE * TOTAL_PAGES_REQUIRED

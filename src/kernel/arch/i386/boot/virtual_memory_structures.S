/*

Defines a section for Virtual Memory, including:

    1 page directory pointer table
    4 page directories
    8 page tables for identity mapping bottom 16 MB

*/

#define TOTAL_PAGES_REQUIRED 13

    .section .vm_structs, "aw", @nobits
    .align 4096

    .global virtual_memory_data_structures
virtual_memory_data_structures:

    .skip 4096 * TOTAL_PAGES_REQUIRED

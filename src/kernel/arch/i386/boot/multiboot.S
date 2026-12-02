#include <arch/i386/multiboot.h>

#define MULTIBOOT_HEADER_FLAGS MULTIBOOT_PAGE_ALIGN | MULTIBOOT_MEMORY_INFO

        .section .multiboot
        .align 4

        .long   MULTIBOOT_HEADER_MAGIC
        .long   MULTIBOOT_HEADER_FLAGS
        .long   -(MULTIBOOT_HEADER_MAGIC + MULTIBOOT_HEADER_FLAGS)

        .long   0 /* header_addr */
        .long   0 /* load_addr */
        .long   0 /* load_end_addr */
        .long   0 /* bss_end_addr */
        .long   0 /* entry_addr */

        /* These values arent' currently used, because no "| MULTIBOOT_VIDEO_MODE" in MULTIBOOT_HEADER_FLAGS above */
        .long 0    /* mode_type */
        .long 1024 /* width */
        .long 768  /* height */
        .long 32   /* depth */


#include <arch/i386/multiboot.h>

#include <common.h>
#include <Console.h>
#include <memory/FrameAllocator.h>

#define CHECK_FLAG(flags, bit) ((flags) & (1 << (bit)))

extern "C" {
unsigned int multiboot_magic;
}
bool assert_multiboot_magic_number() {
    if (multiboot_magic != MULTIBOOT_BOOTLOADER_MAGIC) {
        printf("Invalid magic number: 0x%x\n", multiboot_magic);
        return false;
    }

    return true;
}

extern "C" {
multiboot_info_t *multiboot_info_ptr;
}
void print_multiboot_info() {

    multiboot_info_t *&mbi = multiboot_info_ptr;

    if (!CHECK_FLAG(mbi->flags, 9)) {
        CRASH("No FLAGS!\n");
    }

    INFO("boot_loader_name = \"%s\"\n", mbi->boot_loader_name);
    INFO("flags = 0x%x\n", (unsigned)mbi->flags);

    /*
    flags = 0x24f
            0b00000000_00000000_00000010_01001111
                                                ^ (0) `mem_*` fields are valid
                                               ^ (1) `boot_device` field is valid
                                              ^ (2) `cmdline` field is valid
                                             ^ (3) `mods` fields indicate what modules were loaded and where they are
                                          ^ (6) `mmap_*` fields are valid
                                      ^ (9) `boot_loader_name` field is valid
    */

    if (CHECK_FLAG(mbi->flags, 0)) {
        INFO("mem_lower = %uKB, mem_upper = %uKB\n", (unsigned)mbi->mem_lower, (unsigned)mbi->mem_upper);
    }

    /* Is boot_device valid? */
    if (CHECK_FLAG(mbi->flags, 1)) {
        INFO("boot_device = 0x%x\n", (unsigned)mbi->boot_device);
    }

    /* Is the command line passed? */
    if (CHECK_FLAG(mbi->flags, 2)) {
        INFO("cmdline = %s\n", (char *)mbi->cmdline);
    }

    /* Are mods_* valid? */
    if (CHECK_FLAG(mbi->flags, 3)) {

        multiboot_module_t *mod;
        (void)mod;
        int i;

        INFO("mods_count = %d, mods_addr = 0x%x\n", (int)mbi->mods_count, (int)mbi->mods_addr);
        for (i = 0, mod = (multiboot_module_t *)mbi->mods_addr; i < (int)mbi->mods_count; i++, mod++) {
            INFO(" mod_start = 0x%x, mod_end = 0x%x, cmdline = %s\n", (unsigned)mod->mod_start, (unsigned)mod->mod_end, (char *)mod->cmdline);
        }
    }

    /* Bits 4 and 5 are mutually exclusive! */
    if (CHECK_FLAG(mbi->flags, 4) && CHECK_FLAG(mbi->flags, 5)) {
        INFO("Both bits 4 and 5 are set.\n");
        return;
    }

    /* Is the section header table of ELF valid? */
    if (CHECK_FLAG(mbi->flags, 5)) {

        multiboot_elf_section_header_table_t *multiboot_elf_sec = &(mbi->u.elf_sec);
        (void)multiboot_elf_sec;

        INFO("multiboot_elf_sec: "
             "num = %u, "
             "size = 0x%x, "
             "addr = 0x%x, "
             "shndx = 0x%x"
             "\n",
             (unsigned)multiboot_elf_sec->num,
             (unsigned)multiboot_elf_sec->size,
             (unsigned)multiboot_elf_sec->addr,
             (unsigned)multiboot_elf_sec->shndx);
    }

    /* Are mmap_* valid? */
    if (CHECK_FLAG(mbi->flags, 6)) {
        FrameAllocator::print_memory_map();
    }
}

namespace Multiboot {

void init() {

    if (!assert_multiboot_magic_number()) {
        return;
    }

    print_multiboot_info();
}

} // namespace Multiboot

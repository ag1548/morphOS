#include <memory/FrameAllocator.h>

#include <AG/Bitmap.h>
#include <arch/i386/multiboot.h>
#include <common.h>
#include <memory/PhysicalRegion.h>

extern multiboot_info_t *multiboot_info_ptr;
extern "C" {
char kernel_mem_start;
char kernel_mem_end;
}
unsigned int kernel_mem_start_address() {
    return reinterpret_cast<unsigned int>(&kernel_mem_start);
}
unsigned int kernel_mem_end_address() {
    return reinterpret_cast<unsigned int>(&kernel_mem_end);
}

#define USERSPACE_PHYSICAL_REGION_START          ((unsigned long long)(16 * MB))
#define USERSPACE_PHYSICAL_REGION_END            0x0bfee0000ULL
#define USERSPACE_PHYSICAL_REGION_CHARS_NEEDED   ((3 * GB) / PAGE_SIZE / BITS_PER_UNSIGNED_CHAR)

// #define KERNELSPACE_PHYSICAL_REGION_START        0x0aabbccddULL // Not page aligned
// #define KERNELSPACE_PHYSICAL_REGION_START        0x0aabbc000ULL // Not in available RAM range
#define KERNELSPACE_PHYSICAL_REGION_START        0x100000000ULL
#define KERNELSPACE_PHYSICAL_REGION_END          0x140000000ULL
#define KERNELSPACE_PHYSICAL_REGION_CHARS_NEEDED ((1 * GB) / PAGE_SIZE / BITS_PER_UNSIGNED_CHAR)

namespace FrameAllocator {

PhysicalRegion                                 userspace_physical_region;
Bitmap<USERSPACE_PHYSICAL_REGION_CHARS_NEEDED> userspace_physical_region_bitmap;

PhysicalRegion                                   kernelspace_physical_region;
Bitmap<KERNELSPACE_PHYSICAL_REGION_CHARS_NEEDED> kernelspace_physical_region_bitmap;

void print_memory_map() {

    INFO("Kernel mem start: 0x%08x\n", kernel_mem_start_address());
    INFO("Kernel mem end  : 0x%08x\n", kernel_mem_end_address());
    INFO("length          : 0x%08x\n", kernel_mem_end_address() - kernel_mem_start_address());
    INFO("length          : %d\n", kernel_mem_end_address() - kernel_mem_start_address());

    multiboot_info_t      *&mbi = multiboot_info_ptr;
    multiboot_memory_map_t *mmap;

    INFO("mmap_addr = 0x%x, ", (unsigned)mbi->mmap_addr);
    INFO_NO_HEADER("mmap_length = 0x%x", (unsigned)mbi->mmap_length);
    INFO_NO_HEADER("\n");

    for (mmap = (multiboot_memory_map_t *)mbi->mmap_addr;
         (unsigned long)mmap < mbi->mmap_addr + mbi->mmap_length;
         mmap = (multiboot_memory_map_t *)((unsigned long)mmap + mmap->size + sizeof(mmap->size))) {

        switch ((unsigned)mmap->type) {
            case MULTIBOOT_MEMORY_RESERVED:
                INFO(" ------------------------------- RESERVED -----------------------------\n");
                continue;
                break;
            case MULTIBOOT_MEMORY_ACPI_RECLAIMABLE:
                INFO(" -------------------------- ACPI RECLAIMABLE --------------------------\n");
                continue;
                break;
            case MULTIBOOT_MEMORY_NVS:
                INFO(" --------------------------------- NVS --------------------------------\n");
                continue;
                break;
            case MULTIBOOT_MEMORY_BADRAM:
                INFO(" ------------------------------ BAD RAM -------------------------------\n");
                continue;
                break;
            default:
                break;
        }

        INFO(" size = 0x%x,", (unsigned)mmap->size);
        INFO_NO_HEADER(" base_addr = 0x%x%08x,", (unsigned)(mmap->addr >> 32), (unsigned)(mmap->addr & 0xffffffff));
        INFO_NO_HEADER(" length = 0x%x%08x,", (unsigned)(mmap->len >> 32), (unsigned)(mmap->len & 0xffffffff));
        INFO_NO_HEADER(" type = 0x%x", (unsigned)mmap->type);
        INFO_NO_HEADER("\n");
    }
}

void align_memory_map_regions_to_page_boundaries() {

    INFO("Aligning memory map regions to page boundaries...\n");

    multiboot_info_t      *&mbi = multiboot_info_ptr;
    multiboot_memory_map_t *mmap;

    for (mmap = (multiboot_memory_map_t *)mbi->mmap_addr;
         (unsigned long)mmap < mbi->mmap_addr + mbi->mmap_length;
         mmap = (multiboot_memory_map_t *)((unsigned long)mmap + mmap->size + sizeof(mmap->size))) {

        switch ((unsigned)mmap->type) {
            case MULTIBOOT_MEMORY_RESERVED:
            case MULTIBOOT_MEMORY_ACPI_RECLAIMABLE:
            case MULTIBOOT_MEMORY_NVS:
            case MULTIBOOT_MEMORY_BADRAM:
                continue;
                break;
            default:
                break;
        }

        // Align memory map page start
        if ((unsigned int)mmap->addr % PAGE_SIZE != 0) {
            INFO("    PAGE_START: mmap->addr start not aligned to page size. Realigning...\n");
            INFO_NO_HEADER("        - %x -> ", (unsigned int)mmap->addr);
            unsigned int extra_bytes  = PAGE_SIZE - (unsigned int)mmap->addr % PAGE_SIZE;
            mmap->addr               += extra_bytes;
            mmap->len                -= extra_bytes;
            INFO("%x\n", (unsigned int)mmap->addr);
            INFO("    DONE!\n");
        }

        // Align memory map page end
        if (mmap->len % PAGE_SIZE != 0) {
            INFO("    PAGE_END: mmap->len not aligned to page size. Realigning...\n");
            INFO("        - %x -> ", (unsigned int)mmap->len);
            mmap->len -= mmap->len % PAGE_SIZE;
            INFO_NO_HEADER("%x\n", (unsigned int)mmap->len);
            INFO("    DONE!\n");
        }
    }

    print_memory_map();
}

void assert_region(PhysicalRegion &region) {

    multiboot_info_t      *&mbi = multiboot_info_ptr;
    multiboot_memory_map_t *mmap;

    bool is_region_in_range = false;
    for (mmap = (multiboot_memory_map_t *)mbi->mmap_addr;
         (unsigned long)mmap < mbi->mmap_addr + mbi->mmap_length;
         mmap = (multiboot_memory_map_t *)((unsigned long)mmap + mmap->size + sizeof(mmap->size))) {

        switch ((unsigned)mmap->type) {
            case MULTIBOOT_MEMORY_RESERVED:
            case MULTIBOOT_MEMORY_ACPI_RECLAIMABLE:
            case MULTIBOOT_MEMORY_NVS:
            case MULTIBOOT_MEMORY_BADRAM:
                continue;
                break;
            default:
                break;
        }

        unsigned long long memory_map_region_start_address = mmap->addr;
        unsigned long long memory_map_region_end_address   = mmap->addr + mmap->len;

        if (region.get_start_address().get() >= memory_map_region_start_address && region.get_end_address().get() <= memory_map_region_end_address) {
            is_region_in_range = true;
            break;
        }
    }

    if (!is_region_in_range) {
        print_memory_map();
        CRASH("%s: Physical region not in range!\n"
              "    region start - 0x%08x%08x\n"
              "    region end   - 0x%08x%08x\n",
              region.get_name(),
              (unsigned int)((region.get_start_address().get() >> 32) & 0xFFFFFFFF),
              (unsigned int)(region.get_start_address().get() & 0xFFFFFFFF),
              (unsigned int)((region.get_end_address().get() >> 32) & 0xFFFFFFFF),
              (unsigned int)(region.get_end_address().get() & 0xFFFFFFFF));
    } else {
        INFO("%s: Physical region range is within allotted memory map\n", region.get_name());
    }
}

void assert_currently_hard_coded_regions_reside_in_memory_map() {
    assert_region(userspace_physical_region);
    assert_region(kernelspace_physical_region);
}

void init() {

    userspace_physical_region.init(USERSPACE_PHYSICAL_REGION_START, USERSPACE_PHYSICAL_REGION_END, "Userspace Region");
    userspace_physical_region_bitmap.reset();
    kernelspace_physical_region.init(KERNELSPACE_PHYSICAL_REGION_START, KERNELSPACE_PHYSICAL_REGION_END, "Kernelspace Region");
    kernelspace_physical_region_bitmap.reset();

    align_memory_map_regions_to_page_boundaries();
    assert_currently_hard_coded_regions_reside_in_memory_map();

    INFO("FrameAllocator initialized!\n");
}

} // namespace FrameAllocator

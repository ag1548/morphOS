#pragma once

#include <common.h>
#include <memory/common.h>
#include <memory/virtual/PageTableEntry.h>
#include <sys/types.h>

#define NUM_ENTRIES_PER_PAGE_TABLE 512

class PageTable {

public:
    void reset() {
        for (int i = 0; i < NUM_ENTRIES_PER_PAGE_TABLE; i++) {
            entries[i].reset();
        }
    }

    PageTableEntry &operator[](const size_t idx) {
        return get_entry(idx);
    }

    PageTableEntry &get_entry(const unsigned int idx) {

        if (idx >= NUM_ENTRIES_PER_PAGE_TABLE) {
            CRASH("Entry for page table idx is higher than 512? Requested '%x'\n", idx);
        }

        return entries[idx];
    }

private:
    PageTableEntry entries[NUM_ENTRIES_PER_PAGE_TABLE];
};

static_assert(sizeof(PageTable) == PAGE_SIZE);

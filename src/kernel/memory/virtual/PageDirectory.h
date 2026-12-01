#pragma once

#include <memory/common.h>
#include <memory/virtual/PageDirectoryEntry.h>
#include <sys/types.h>

#define NUM_ENTRIES_PER_PAGE_DIRECTORY 512

class PageDirectory {

public:
    void reset() {
        for (int i = 0; i < NUM_ENTRIES_PER_PAGE_DIRECTORY; i++) {
            entries[i].reset();
        }
    }

    PageDirectoryEntry &operator[](const size_t idx) {
        return get_entry(idx);
    }

    PageDirectoryEntry &get_entry(const unsigned int idx) {

        if (idx >= NUM_ENTRIES_PER_PAGE_DIRECTORY) {
            CRASH("Entry for page directory idx is higher than 512? Requested '%x'\n", idx);
        }

        return entries[idx];
    }

private:
    PageDirectoryEntry entries[NUM_ENTRIES_PER_PAGE_DIRECTORY];
};

static_assert(sizeof(PageDirectory) == PAGE_SIZE);

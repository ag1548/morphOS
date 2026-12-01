#pragma once

#include <memory/virtual/common.h>
#include <memory/virtual/PageTable.h>

class PageDirectoryEntry {

public:
    void reset() { pt_addr_and_flags = 0ull; }

    PageTable *get_page_table() const {
        if (!is_present()) {
            return nullptr;
        }
        return reinterpret_cast<PageTable *>(static_cast<unsigned int>(pt_addr_and_flags) & ADDRESS_MASK);
    }

    PageTable &get_present_page_table() const {
        if (!is_present()) {
            CRASH("You said you'd be there for me... :'(");
        }
        return *reinterpret_cast<PageTable *>(static_cast<unsigned int>(pt_addr_and_flags) & ADDRESS_MASK);
    }

    void set_page_table_base_addr(const unsigned int addr) {
        pt_addr_and_flags = (addr & ADDRESS_MASK) | (pt_addr_and_flags & FLAGS_MASK);
    }

    enum Flags {
        Present        = 1ull << 0,
        ReadWrite      = 1ull << 1,
        UserSupervisor = 1ull << 2,
    };

    bool is_present() const { return pt_addr_and_flags & Present; }
    void set_present(const bool b) { set_flag(Present, b); }

    bool is_writable() const { return pt_addr_and_flags & ReadWrite; }
    void set_writable(const bool b) { set_flag(ReadWrite, b); }

    bool is_user_allowed() const { return pt_addr_and_flags & UserSupervisor; }
    void set_user_allowed(const bool b) { set_flag(UserSupervisor, b); }

    void set_flag(Flags bit, const bool b) {
        if (b) {
            pt_addr_and_flags |= bit;
        } else {
            pt_addr_and_flags &= ~bit;
        }
    }

private:
    unsigned long long pt_addr_and_flags = {0ull};
};

static_assert(sizeof(PageDirectoryEntry) == 8);
static_assert(sizeof(unsigned long long) == 8);

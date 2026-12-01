#pragma once

#include <memory/virtual/common.h>

class PageTableEntry {

public:
    void reset() { physical_page_address_and_flags = 0ull; }

    void set_physical_page_base_addr(const unsigned int addr) {
        physical_page_address_and_flags = (addr & ADDRESS_MASK) | (physical_page_address_and_flags & FLAGS_MASK);
    }

    enum Flags {
        Present        = 1ull << 0,
        ReadWrite      = 1ull << 1,
        UserSupervisor = 1ull << 2,
    };

    bool is_present() const { return physical_page_address_and_flags & Present; }
    void set_present(const bool b) { set_flag(Present, b); }

    bool is_writable() const { return physical_page_address_and_flags & ReadWrite; }
    void set_writable(const bool b) { set_flag(ReadWrite, b); }

    bool is_user_allowed() const { return physical_page_address_and_flags & UserSupervisor; }
    void set_user_allowed(const bool b) { set_flag(UserSupervisor, b); }

    void set_flag(Flags bit, const bool b) {
        if (b) {
            physical_page_address_and_flags |= bit;
        } else {
            physical_page_address_and_flags &= ~bit;
        }
    }

private:
    unsigned long long physical_page_address_and_flags = {0ull};
};

static_assert(sizeof(PageTableEntry) == 8);
static_assert(sizeof(unsigned long long) == 8);

#pragma once

#include <memory/virtual/common.h>
#include <memory/virtual/PageTable.h>

class PageDirectoryEntry {

public:
    void reset() { value = 0ull; }

    PageTable *get_page_table() const {
        if (!is_present()) {
            return nullptr;
        }
        return reinterpret_cast<PageTable *>(static_cast<unsigned int>(value) & ADDRESS_MASK);
    }

    void set_page_table_base(unsigned int value_) {
        value |= value_ & ADDRESS_MASK;
    }

    enum Flags {
        Present        = 1 << 0,
        ReadWrite      = 1 << 1,
        UserSupervisor = 1 << 2,
    };

    bool is_present() const { return value & Present; }
    void set_present(bool b) { set_bit(Present, b); }

    bool is_writable() const { return value & ReadWrite; }
    void set_writable(bool b) { set_bit(ReadWrite, b); }

    bool is_user_allowed() const { return value & UserSupervisor; }
    void set_user_allowed(bool b) { set_bit(UserSupervisor, b); }

    void set_bit(unsigned long long bit, bool value_) {
        if (value_) {
            value |= bit;
        } else {
            value &= ~bit;
        }
    }

private:
    unsigned long long value = {0ull};
};

static_assert(sizeof(PageDirectoryEntry) == 8);
static_assert(sizeof(unsigned long long) == 8);

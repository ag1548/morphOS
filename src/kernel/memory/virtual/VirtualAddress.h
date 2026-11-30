#pragma once

#include <arch/i386/CPU.h>
#include <common.h>

static_assert(sizeof(unsigned int) == 4);

class VirtualAddress {

public:
    VirtualAddress() = delete;
    explicit VirtualAddress(unsigned int address)
        : address(address) {}

    unsigned int get() const {
        // FIXME: Remove this later...?
        if (!address) {
            CRASH("VirtualAddress get() called with address value of 0!\n");
        }
        return address;
    }
    void set(unsigned int new_address) { address = new_address; }

    unsigned char *as_ptr() { return reinterpret_cast<unsigned char *>(address); }

private:
    unsigned int address = {0};
};

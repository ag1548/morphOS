#pragma once

#include <arch/i386/CPU.h>
#include <common.h>

static_assert(sizeof(unsigned int) == 4);
static_assert(sizeof(unsigned long long) == 8);

class PhysicalAddress {

public:
    PhysicalAddress() = delete;
    explicit PhysicalAddress(unsigned long long address)
        : address(address) {}

    unsigned long long get() const {

        // FIXME: Remove this later...
        if (!address) {
            kprintf("PhysicalAddress get() called with address value of 0!\n");
            CPU::hang();
        }

        return address;
    }
    void set(unsigned long long new_address) { address = new_address; }

    unsigned char *as_ptr() { return reinterpret_cast<unsigned char *>(address); }

private:
    unsigned long long address = {0};
};

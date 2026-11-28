#pragma once

#include <arch/i386/CPU.h>
#include <common.h>
#include <sys/types.h>

/////////////////////////////////////////////////
// FIXME: Copy/Move Assignment/Constructors!!! //
/////////////////////////////////////////////////

class DynamicBitmap {

public:
    DynamicBitmap()
        : length(0)
        , bits(nullptr) {}

    DynamicBitmap(size_t n)
        : length(n)
        , bits(new unsigned char[n]) {
        reset();
    }

    DynamicBitmap &operator=(const DynamicBitmap &other) {
        if (this != &other) {
            length = other.length;
            bits   = other.bits;
        }
        return *this;
    }

    ~DynamicBitmap() {
        destroy();
    }

    unsigned int size() const { return length; }

    void resize(size_t n) {
        // FIXME: Currently destroys all information in bitmap. Copy over existing bitmap.
        destroy();
        bits = new unsigned char[n];
        reset();
    }

    void reset() {
        if (!bits) {
            kprintf("[[ ERROR ]] bits is null?\n");
            CPU::hang();
        }

        for (unsigned int n = 0; n < length; n++) {
            bits[n] = 0;
        }
    }

    void clear_bit_at(unsigned int idx) {
        const unsigned int byte_idx        = idx >> 3;
        const unsigned int bit_idx_in_byte = idx & 0b111;

        assert_byte_index_in_range(byte_idx);

        bits[byte_idx] &= ~(1u << bit_idx_in_byte);
    }

    void set_bit_at(unsigned int idx) {
        const unsigned int byte_idx        = idx >> 3;
        const unsigned int bit_idx_in_byte = idx & 0b111;

        assert_byte_index_in_range(byte_idx);

        bits[byte_idx] |= (1u << bit_idx_in_byte);
    }

    unsigned int bit_at(unsigned int idx) const {
        const unsigned int byte_idx        = idx >> 3;
        const unsigned int bit_idx_in_byte = idx & 0b111;

        assert_byte_index_in_range(byte_idx);

        return (bits[byte_idx] >> bit_idx_in_byte) & 1u;
    }

private:
    void destroy() {
        if (!bits) {
            kprintf("[[ ERROR ]] bits is already null?\n");
            CPU::hang();
        }

        delete[] bits;
        bits = nullptr;
    }

    void assert_byte_index_in_range(const unsigned int byte_idx) const {
        const bool byte_idx_out_of_range = byte_idx >= length;
        if (byte_idx_out_of_range) {
            kprintf("[[ ERROR ]]: bit_at(idx) byte index out of range: requested byte (%x) of [0, (%x))\n", byte_idx, length);
            CPU::hang();
        }
    }

    size_t         length;
    unsigned char *bits;
};

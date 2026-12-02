/*

NOTE: This structure needs to be verified. Mostly the same as the Page Directory Entry (except for bits 7 and 12)?

There are 512 of these per Page Table, and each entry covers a single 4 KiB page.

Page Table Entry
================
                      (36 bits with PAE)
┌───────┬──────────┬──────────────────────────────┬─────┬─┬───┬─┬─┬───┬───┬───┬───┬─┐
│63     │62        │13+32 bits                  12│11  9│8│7  │6│5│ 4 │ 3 │ 2 │ 1 │0│
│ XD/NX │ Reserved │      Physical Address of     │ AVL │G│PAT│D│A│PCD│PWT│U/S│R/W│P│
│       │          │    4 KB-aligned Page Table   │2   0│ │   │ │ │   │   │   │   │ │
└───────┴──────────┴──────────────────────────────┴─────┴─┴───┴─┴─┴───┴───┴───┴───┴─┘

P - "Present"
R/W - Read/Write
U/S - User/Supervisor
  - 0 - Page may only be accessed by super
  - 1 - Page may be accessed by "any allowed"
PWT - "Page Write Through"; Controls Write-Through abilities of the page
  - 0 - write-back
  - 1 - write-through
PCD - "Page Cache Disable" bit
  - 0 - the page will be cached
  - 1 - the page will not be cached
A - "Accessed"
  - Clearing the bit, if needed, needs to be handled by OS
D - "Dirty"
  - Answers the question of "Has the page been written to?"
PAT - "Page Attribute Table" (if PAT is supported); Otherwise, reserved and must be 0.
G - "Global"
  - tells the processor not to invalidate the TLB entry corresponding to the page upon a MOV to CR3 instruction. Bit 7 (PGE) in CR4 must be set to enable global pages.

  // TODO
  ```cpp
    // Turn on CR4.PGE so the CPU will respect the G bit in page tables.
    asm volatile(
        "mov %cr4, %eax\n"
        "orl $0x80, %eax\n"
        "mov %eax, %cr4\n");
  ```

AVL - "Available for use" by OS
XD - "Execute Disable"
  - If the NXE bit (bit 11) is set in the EFER register, then instructions are not allowed to be executed at addresses within the page whenever XD is set. If EFER.NXE bit is 0, then the XD bit is reserved and should be set to 0.

  // TODO
  ```cpp
    // Turn on IA32_EFER.NXE
    asm volatile(
        "movl $0xc0000080, %ecx\n"
        "rdmsr\n"
        "orl $0x800, %eax\n"
        "wrmsr\n");
  ```
*/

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

#pragma once

#include <common.h>

namespace FrameAllocator {

class someClass {
public:
    someClass() {
        kprintf("Constructing new someClass!\n");
    }
};

void init();

} // namespace FrameAllocator

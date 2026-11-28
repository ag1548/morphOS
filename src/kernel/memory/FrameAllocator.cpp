#include <memory/FrameAllocator.h>

#include <common.h>

namespace FrameAllocator {

void init() {

    someClass *ptr = new someClass();
    delete ptr;

    kprintf("FrameAllocator initialized!\n");
}

} // namespace FrameAllocator

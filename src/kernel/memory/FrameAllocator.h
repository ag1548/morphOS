#pragma once

#include <common.h>

#define PAGE_SIZE (4 * KB) // 4096

namespace FrameAllocator {

void print_memory_map();
void init();

} // namespace FrameAllocator

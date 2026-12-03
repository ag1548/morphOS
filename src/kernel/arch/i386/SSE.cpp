#include <arch/i386/SSE.h>

#include <common.h>

namespace SSE {

/*

See Intel manual Vol 3, 15.1.3

NOTE: Currently compiling with `-mno-sse`. If you want SSE, revisit that flag.

*/
void init() {

#ifdef __SSE__

    asm volatile("mov  %%cr0, %%eax\n"
                 "andl $0xfffffffb, %%eax\n"
                 "orl  $0x00000002, %%eax\n"
                 "mov  %%eax, %%cr0\n"
                 :
                 :
                 : "eax");

    asm volatile("mov %%cr4, %%eax\n"
                 "orl $0x00000600, %%eax\n"
                 "mov %%eax, %%cr4\n"
                 :
                 :
                 : "eax");

    INFO("SSE initialized!\n");

#else

    INFO("SSE::init(): Not using SEE\n");

#endif
}

} // namespace SSE

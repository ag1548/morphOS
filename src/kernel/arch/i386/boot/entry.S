#define STACK_ALIGNMENT 16
#define STACK_SIZE      0x8000 /* 32 KB */

        .comm   stack, STACK_SIZE, STACK_ALIGNMENT

        .section .text
        .align 4

        .globl  _start
_start:

        /* At this point: */
        /* - EAX has magic value 0x2BADB002 */
        /* - EBX has physical address of multiboot_info_struct */
        mov     %eax, multiboot_magic
        mov     %ebx, multiboot_info_ptr

        /* Tell C++ where our vm structs are */
        movl    $virtual_memory_data_structures, virtual_memory_data_structures_ptr

        /* Initialize the stack pointer. */
        mov     $(stack + STACK_SIZE), %esp

        /* Reset EFLAGS. */
        push    $0
        popf

        cli
        cld

        call    cmain

        push    $halt_message
        call    printf

        cli

loop:   hlt
        jmp     loop

halt_message:
        .asciz  "Halted. entry.S\n"

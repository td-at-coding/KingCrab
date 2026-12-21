BITS 32

global _start
extern main

section .text

_start:
    cli

    mov esp, stack_top
    xor ebp, ebp

    push ebx        ; Multiboot info pointer
    push eax        ; Multiboot magic

    call main

.hang:
    cli
    hlt
    jmp .hang

section .bss

align 16
stack_bottom:
    resb 16384
stack_top:
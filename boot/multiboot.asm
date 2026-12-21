BITS 32

section .multiboot
align 4

MB_MAGIC    equ 0x1BADB002
MB_FLAGS    equ 0x00000007
MB_CHECKSUM equ -(MB_MAGIC + MB_FLAGS)

dd MB_MAGIC
dd MB_FLAGS
dd MB_CHECKSUM

; Framebuffer request
dd 0          ; Mode type: linear graphics
dd 1024       ; Width
dd 768        ; Height
dd 32         ; Bits per pixel
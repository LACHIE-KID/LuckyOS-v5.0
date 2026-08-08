[BITS 32]

global _start
global inb
global outb

extern kernel_main

MULTIBOOT_PAGE_ALIGN   equ 1 << 0
MULTIBOOT_MEMORY_INFO  equ 1 << 1
MULTIBOOT_HEADER_FLAGS equ MULTIBOOT_PAGE_ALIGN | MULTIBOOT_MEMORY_INFO
MULTIBOOT_MAGIC        equ 0x1BADB002
MULTIBOOT_CHECKSUM     equ -(MULTIBOOT_MAGIC + MULTIBOOT_HEADER_FLAGS)

SECTION .text
    align 4
    dd MULTIBOOT_MAGIC
    dd MULTIBOOT_HEADER_FLAGS
    dd MULTIBOOT_CHECKSUM

_start:
    mov esp, stack_top
    push ebx
    call kernel_main

    cli
.hang:
    hlt
    jmp .hang

inb:
    mov dx, [esp + 4]
    in al, dx
    ret

outb:
    mov dx, [esp + 4]
    mov al, [esp + 8]
    out dx, al
    ret

SECTION .bss
align 16
stack_bottom:
    resb 16384
stack_top:
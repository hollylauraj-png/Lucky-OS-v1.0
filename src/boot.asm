; --- Lucky OS v1.0 Bootloader ---
bits 32                         ; We are going full 32-bit!
section .text
        align 4
        dd 0x1BADB002           ; Multiboot magic number
        dd 0x00                 ; Flags
        dd - (0x1BADB002 + 0x00) ; Checksum

global start
extern k_main                   ; This will link to your C code later!

start:
        cli                     ; Stop interrupts
        mov esp, stack_space     ; Set up a stack for the CPU
        call k_main             ; JUMP TO THE KERNEL!
        hlt                     ; Halt the CPU if we ever exit

section .bss
resb 8192                       ; 8KB for the stack
stack_space:

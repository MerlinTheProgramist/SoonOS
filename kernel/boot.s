; declare constants for multiboot header
%assign ALIGN 1<<0 ; align loaded modules on page boundaries
%assign MEMINFO 1<<1 ; provide memory map
%assign FLAGS ALIGN | MEMINFO 
%assign MAGIC 0x1BADB002 ; magic number lets bootloader find the header
%assign CHECKSUM -(MAGIC + FLAGS) 


; Declare a multiboot header that marks the program as a kernel. These are magic
; values that are documented in the multiboot standard. The bootloader will
; search for this signature in the first 8 KiB of the kernel file, aligned at a
; 32-bit boundary. The signature is in its own section so the header can be
; forced to be within the first 8 KiB of the kernel file.
section .multiboot
align 4
	dd MAGIC
	dd FLAGS
	dd CHECKSUM

; stack declaration
section .bss
align 16
stack_bottom:
resb 16384 ; 16KiB
stack_top:

section .text
global _start:function (_start.end - _start)
_start:
	; The bootloader has loaded us into 32-bit protected mode on a x86
	; machine. Interrupts are disabled. Paging is disabled. The processor
	; state is as defined in the multiboot standard. The kernel has full
	; control of the CPU. The kernel can only make use of hardware features
	; and any code it provides as part of itself. There's no printf
	; function, unless the kernel provides its own <stdio.h> header and a
	; printf implementation. There are no security restrictions, no
	; safeguards, no debugging mechanisms, only what the kernel provides
	; itself. It has absolute and complete power over the
	; machine.

        mov esp, stack_top 

	extern _init
	call _init

	extern kernel_main
        call kernel_main

	extern _fini
	call _fini

        ; if system is done -> infinite loop
        cli ; clear interrupt enable in flags
.hang:  hlt ; wait for the next interrupt, but we just disabled interrupts so it will wait indefinitely
        jmp .hang ; jump to hlt instruction if it ever escapes halt due to non maskable interrupt
.end:

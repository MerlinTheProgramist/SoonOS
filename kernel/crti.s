;header crt file 
section .init
global _init:function 
_init:
        push ebp
        mov ebp, esp
        ; gcc will put contents of crtbegin.o .init section here

section .fini
global _fini:function
_fini:
        push ebp
        mov ebp, esp
        ; gcc will put contents of crtbegin.o .fini section here

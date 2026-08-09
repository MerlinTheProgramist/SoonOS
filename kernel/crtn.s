;footer crt file
section .init
        ; gcc will put contents of crtend.o .init section here
        pop ebp
        ret
section .fini
        pop ebp
        ret
        ; gcc will put contents of crtend.o .fini section here

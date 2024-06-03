OS = meros.bin

all: build gen_iso

.PHONY: all build iso qemu

boot.o: boot.s
	@# i686-elf-as boot.s -o boot.o -msyntax=intel -mmnemonic=intel
	@yasm -felf32 boot.s -o boot.o

mernel.o: kernel.cpp
	@i686-elf-g++ -c kernel.cpp -o mernel.o -ffreestanding -O2 -Wall -Wextra -fno-exceptions -fno-rtti

build: linker.ld mernel.o boot.o
	@i686-elf-g++ -T linker.ld -o $(OS) -ffreestanding -O2 -nostdlib boot.o mernel.o -lgcc
	@echo "verifing multiboot compatibility:"
	@grub-file --is-x86-multiboot $(OS) && echo "SUCCESS!" || { echo "FAILURE!"; exit 1;}

qemu:
	qemu-system-i386 -kernel $(OS)


iso:
	mkdir -p isodir/boot/grub
	cp $(OS) isodir/boot/$(OS)
	cp grub.cfg isodir/boot/grub/grub.cfg
	grub-mkrescue -o meros.iso isodir

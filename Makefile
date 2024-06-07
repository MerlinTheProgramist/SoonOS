OS = kernel/meros.kernel
CFLAGS=-O2 -Wall -Wextra -fno-exceptions -fno-rtti
SFLAGS=-felf32
CC = i686-elf-g++

all:  build iso

OBJ_DIR=build/objs/
OBJ=$(OBJ_DIR)mernel.o
CRTI_OBJ=$(OBJ_DIR)crti.o
CRTBEGIN_OBJ:=$(shell $(CC) $(CFLAGS) -print-file-name=crtbegin.o)
CRTEND_OBJ:=$(shell $(CC) $(CFLAGS) -print-file-name=crtend.o)
CRTN_OBJ=$(OBJ_DIR)crtn.o
 
OBJ_LINK_LIST:=$(CRTI_OBJ) $(CRTBEGIN_OBJ) $(OBJS) $(CRTEND_OBJ) $(CRTN_OBJ)
INTERNAL_OBJS:=$(CRTI_OBJ) $(OBJS) $(CRTN_OBJ)

# standard library 
STD_SRCS = $(wildcard std_lib/src/*.cpp)
$(OBJ_DIR)std_lib.o: $(STD_SRCS)
	@$(CC) -ffreestanding $(CFLAGS) -c $(OBJ_DIR)std_lib.o $(STD_SRCS)

build $(OS):
	@cd std_lib && $(MAKE) build
	@cp std_lib/objs/* kernel/objs/
	@cd kernel && $(MAKE) build

.PHONY: qemu
qemu: $(OS)
	@qemu-system-i386 -kernel $(OS)

iso: $(OS)
	@mkdir -p isodir/boot/grub
	@cp $(OS) isodir/boot/meros.kernel
	@cp grub.cfg isodir/boot/grub/grub.cfg
	@grub-mkrescue -o meros.iso isodir

qemu-iso: iso
	@qemu-system-i386 -cdrom meros.iso

.PHONY: all build iso qemu qemu-iso
	

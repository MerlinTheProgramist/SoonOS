OS = kernel/soonos.kernel
CFLAGS=-O2 -Wall -Wextra -fno-exceptions -fno-rtti
SFLAGS=-felf32
CC = i686-elf-g++

all:  build iso

CRTI_OBJ=$(OBJ_DIR)crti.o
CRTN_OBJ=$(OBJ_DIR)crtn.o
 
OBJ_LINK_LIST:=$(CRTI_OBJ) $(CRTBEGIN_OBJ) $(OBJS) $(CRTEND_OBJ) $(CRTN_OBJ)
INTERNAL_OBJS:=$(CRTI_OBJ) $(OBJS) $(CRTN_OBJ)

# standard library 
# STD_SRCS = $(wildcard std_lib/src/*.cpp)
# $(OBJ_DIR)std_lib.o: $(STD_SRCS)
	# @$(CC) -ffreestanding $(CFLAGS) -c $(OBJ_DIR)std_lib.o $(STD_SRCS)

$(OS):
	@cd std_lib && $(MAKE) build
	@mkdir libs -p
	@cp std_lib/libstd.a libs/
	@cd kernel && $(MAKE) build

test:
	@cd std_lib && $(MAKE) test
	
qemu: $(OS)
	@qemu-system-i386 -kernel $(OS)

iso: $(OS)
	@mkdir -p isodir/boot/grub
	@cp $(OS) isodir/boot/soonos.kernel
	@cp grub.cfg isodir/boot/grub/grub.cfg
	@grub-mkrescue -o soonos.iso isodir

qemu-iso: iso
	@qemu-system-i386 -cdrom soonos.iso

.PHONY: all build iso qemu qemu-iso test
	

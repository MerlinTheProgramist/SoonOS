CC = i686-elf-g++
CFLAGS=-O2 -Wall -Wextra -fno-exceptions -fno-rtti -ffreestanding 
CPPGLAGS=-I$(INCLUDES)
SFLAGS=-felf32


LIBS:= $(wildcard objs/*.o) -nostdlib -lgcc

CSOURCES = $(wildcard *.cpp) 
COBJS = $(CSOURCES:%.cpp=%.o)

SSOURCES = $(wildcard *.s)
SOBJS = $(SSOURCES:%.s=%.o)

OBJS := $(OBJS) $(COBJS) $(SOBJS) crtbegin.o crtend.o

LINK_LIST=\
crti.o \
crtbegin.o \
kernel.o \
tty.o \
boot.o \
$(LIBS) \
crtend.o \
crtn.o

build: meros.kernel

meros.kernel: $(OBJS) linker.ld
	@$(CC) -T linker.ld -o $@  $(CFLAGS) $(LINK_LIST)
	@echo "verifing multiboot compatibility:"
	@grub-file --is-x86-multiboot meros.kernel && echo "SUCCESS!" || { echo "FAILURE!"; exit 1;}

crtbegin.o crtend.o:
	@OBJ=`$(CC) $(CFLAGS) $(LDFLAGS) -print-file-name=$(@F)` && cp "$$OBJ" $@

	

$(COBJS): %.o : %.cpp
	@$(CC) $(CFLAGS) $(CPPFLAGS) -c $< -o $@
$(SOBJS): %.o : %.s
	@yasm $(SFLAGS) $< -o $@

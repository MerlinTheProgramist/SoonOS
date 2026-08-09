CC = i686-elf-g++
CFLAGS=-O2 -Wall -Wextra -fno-exceptions -fno-rtti -ffreestanding 
CPPGLAGS=-I$(INCLUDES)
SFLAGS=-felf32

INCLUDE = -I../std_lib/

LIBS:= -L../libs $(foreach LIBF, $(notdir $(basename $(wildcard ../libs/*))), $(LIBF:lib%=-l%)) -nostdlib -lgcc

CSOURCES = $(wildcard *.cpp) 
COBJS = $(CSOURCES:%.cpp=objs/%.o)

SSOURCES = $(wildcard *.s)
SOBJS = $(SSOURCES:%.s=objs/%.o)

CRTBEGIN_OBJ:=$(shell $(CC) $(CFLAGS) -print-file-name=crtbegin.o)
CRTEND_OBJ:=$(shell $(CC) $(CFLAGS) -print-file-name=crtend.o)
ORDERED_OBJS = objs/boot.o \
			   objs/crti.o \
			   $(CRTBEGIN_OBJ) \
			   $(OBJS) \
			   $(CRTEND_OBJ) \
			   objs/crtn.o
OBJS := $(filter-out $(ORDERED_OBJS), $(COBJS) $(SOBJS))

build: soonos.kernel

soonos.kernel: $(OBJS) linker.ld
	$(CC) -T linker.ld -o $@ $(INCLUDE) $(CFLAGS) $(ORDERED_OBJS) $(LIBS) 
	@echo "verifing multiboot comtibility:"
	@grub-file --is-x86-multiboot soonos.kernel && echo "SUCCESS!" || { echo "FAILURE!"; exit 1;}

objs/crtbegin.o objs/crtend.o:
	OBJ=`$(CC) $(CFLAGS) $(LDFLAGS) -print-file-name=$(@F)` && cp "$$OBJ" $@

	

$(COBJS): objs/%.o : %.cpp
	$(CC) $(CFLAGS) $(CPPFLAGS) -c $< -o $@
$(SOBJS): objs/%.o : %.s
	yasm $(SFLAGS) $< -o $@

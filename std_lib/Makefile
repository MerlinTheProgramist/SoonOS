CC = i686-elf-g++
CFLAGS=-O2 -Wall -Wextra -fno-exceptions -fno-rtti -ffreestanding

OBJDIR=objs
SRCDIR=src

SOURCES = $(wildcard $(SRCDIR)/*.cpp) 
OBJS = $(SOURCES:$(SRCDIR)/%.cpp=$(OBJDIR)/%.o)

.PHONY: build
build: $(OBJS)

$(OBJS): $(OBJDIR)/%.o : $(SRCDIR)/%.cpp
	@$(CC) $(CFLAGS) -c $< -o $@


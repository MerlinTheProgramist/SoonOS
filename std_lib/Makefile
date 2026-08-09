CC = i686-elf-g++
CFLAGS=-O2 -Wall -Wextra  -ffreestanding -fno-rtti -fno-exceptions
LFLAGS=$(CFLAGS)

OBJ_DIR=objs
SRC_DIR=src

SRC = $(wildcard $(SRC_DIR)/*.cpp wildcard) 
OBJS = $(SRC:$(SRC_DIR)/%.cpp=$(OBJ_DIR)/%.o)

.PHONY: build
build: libstd.a

$(OBJS): $(OBJ_DIR)/%.o : $(SRC_DIR)/%.cpp
	@$(CC) $(LFLAGS) -c $< -o $@

libstd.a: $(OBJS)
	gcc-ar rcs $@ $?

.PNONY: test
test: libstd.a
	$(CC) $(CFLAGS) -o $@ tests/* $^
	./test

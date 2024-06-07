#pragma once
#include <stddef.h>
#include <stdint.h>
#include "vga.h"

extern "C"{

struct Terminal{
  size_t row;
  size_t column;
  uint8_t color;
  uint16_t* buffer;

  public:
  Terminal();
  void put(char c);
  void write(const char* data, size_t size);
  void write_string(const char* str);
  void set_bg(VgaColor bg);
  void set_fg(VgaColor fg);

  private:
  void scroll();
  void put_entry_at(char c, uint8_t color, size_t x, size_t y);

};

static Terminal TERMINAL{};

void printf(const char* fmt, ...);
  
}


#pragma once
#include <stddef.h>
#include <stdint.h>
#include "vga.h"

extern "C"{

enum class Key{
  BACKSPACE,
  TAB,
  RETURN
};

struct Terminal{
  size_t row;
  size_t column;
  uint8_t color;
  uint16_t* buffer;

  uint16_t* ansi_sequence;

  public:
  Terminal();
  void put(char c);
  void write(const char* data, size_t size);
  void write_string(const char* str);
  void set_bg(VgaColor bg);
  void set_fg(VgaColor fg);
  void bell();
  void key_press(Key);

  private:
  inline uint16_t* get_pos() const {return buffer + row*VGA_WIDTH+column;};
  void scroll();
  void put_entry_at(char c, uint8_t color, size_t x, size_t y);
  size_t parse_ansi_code(const char*, size_t);
};

extern Terminal TERMINAL;
  
}


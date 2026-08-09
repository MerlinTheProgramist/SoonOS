#pragma once
#include <stdint.h>
#include <stddef.h>

constexpr size_t VGA_WIDTH{80};
constexpr size_t VGA_HEIGHT{25};
constexpr size_t VGA_ENTRY_SIZE{sizeof(uint16_t)};

enum VgaColor : uint8_t{
  VGA_COLOR_BLACK = 0,
	VGA_COLOR_BLUE = 1,
	VGA_COLOR_GREEN = 2,
	VGA_COLOR_CYAN = 3,
	VGA_COLOR_RED = 4,
	VGA_COLOR_MAGENTA = 5,
	VGA_COLOR_BROWN = 6,
	VGA_COLOR_LIGHT_GREY = 7,
	VGA_COLOR_DARK_GREY = 8,
	VGA_COLOR_LIGHT_BLUE = 9,
	VGA_COLOR_LIGHT_GREEN = 10,
	VGA_COLOR_LIGHT_CYAN = 11,
	VGA_COLOR_LIGHT_RED = 12,
	VGA_COLOR_LIGHT_MAGENTA = 13,
	VGA_COLOR_LIGHT_BROWN = 14,
	VGA_COLOR_WHITE = 15,
};

constexpr inline uint8_t vga_entry_color(VgaColor fg, VgaColor bg){
  return static_cast<uint8_t>(bg)<<4 | static_cast<uint8_t>(fg);
}

constexpr inline uint16_t vga_entry(unsigned char uc, uint8_t color){
  return (uint16_t)color << 8 | (uint16_t) uc;
}

constexpr uint8_t VGA_DEFAULT_COLOR{vga_entry_color(VGA_COLOR_WHITE, VGA_COLOR_BLACK)};
constexpr uint16_t VGA_DEFAULT_ENTRY{vga_entry('\0', VGA_DEFAULT_COLOR)}; 

static inline VgaColor ansi_to_vga(uint8_t a){
  switch(a){
    case 30:
    case 40:
      return VGA_COLOR_BLACK;
    case 31:
    case 41:
      return VGA_COLOR_RED;
    case 32:
    case 42:
      return VGA_COLOR_GREEN;
    case 33:
    case 43:
      return VGA_COLOR_BROWN;
    case 34:
    case 44:
      return VGA_COLOR_BLUE;
    case 35:
    case 45:
      return VGA_COLOR_MAGENTA;
    case 36:
    case 46:
      return VGA_COLOR_CYAN;
    case 37:
    case 47:
      return VGA_COLOR_LIGHT_GREY;
    case 90:
    case 100:
      return VGA_COLOR_DARK_GREY;
    case 91:
    case 101:
      return VGA_COLOR_LIGHT_RED;
    case 92:
    case 102:
      return VGA_COLOR_LIGHT_GREEN;
    case 93:
    case 103:
      return VGA_COLOR_LIGHT_BROWN;
    case 94:
    case 104:
      return VGA_COLOR_LIGHT_BLUE;
    case 95:
    case 105:
      return VGA_COLOR_LIGHT_MAGENTA;
    case 96:
    case 106:
      return VGA_COLOR_LIGHT_CYAN;
    case 97:
    case 107:
      return VGA_COLOR_WHITE;
  }
  return VGA_COLOR_BLACK;
}

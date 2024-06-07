#pragma once
#include <stdint.h>
#include <stddef.h>

static const size_t VGA_WIDTH{80};
static const size_t VGA_HEIGHT{25};

enum VgaColor{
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


static inline uint8_t vga_entry_color(VgaColor fg, VgaColor bg){
  return bg<<4 | fg;
}

static inline uint16_t vga_entry(unsigned char uc, uint8_t color){
  return (uint16_t)color << 8 | (uint16_t) uc;
}


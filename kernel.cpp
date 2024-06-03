#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#if defined(__linux__)
#error "You are not using a cross compiler!"
#endif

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

static inline uint8_t vga_entry_color(VgaColor fg, VgaColor bg){
  return bg<<4 | fg;
}

inline uint16_t vga_entry(unsigned char uc, uint8_t color){
  return (uint16_t)color << 8 | (uint16_t) uc;
}

size_t strlen(const char* str){
  size_t len{0};
  while(str[len]!='\0')
    len++;
  return len;
}

static const size_t VGA_WIDTH{80};
static const size_t VGA_HEIGHT{25};


struct{
size_t row;
size_t column;
uint8_t color;
uint16_t* buffer;

void put(char c){
  put_entry_at(c, this->color, this->column, this->row);
}

void put_entry_at(char c, uint8_t color, size_t x, size_t y){
  const size_t index = y * VGA_WIDTH + x;

  switch(c){
    case '\n':
      column = 0;
      if(++row == VGA_HEIGHT)
        this->row = 0;
      break;
    default:
    this->buffer[index] = vga_entry(c, color);
      if(++column == VGA_WIDTH){
        this->column = 0;
        if(++row == VGA_HEIGHT)
          this->row = 0;
      }
      break;
  }
}
}terminal;

void terminal_initialize(){
  terminal.row = 0;
  terminal.column = 0;
  terminal.color = vga_entry_color(VGA_COLOR_GREEN, VGA_COLOR_BLACK);
  terminal.buffer = (uint16_t*)0xB8000;
  for(size_t y=0;y<VGA_HEIGHT;++y)
    for(size_t x=0;x<VGA_WIDTH;++x){
      const size_t index = y * VGA_WIDTH + x;
      terminal.buffer[index] = vga_entry(' ', terminal.color);
    }  
}

void termina_write(const char* data, size_t size){
  for(size_t i=0;i<size;++i)
    terminal.put(data[i]);
}

void terminal_write_string(const char* str){
  termina_write(str, strlen(str));
}

extern "C"
void kernel_main(){
  // initialize terminal interface
  terminal_initialize();

  terminal_write_string("[MerOS] Welcome to MerOS!!!\n"
                        "after new line!");
}

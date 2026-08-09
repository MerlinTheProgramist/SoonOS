#include <stdint.h>
#include "tty.h"
#include "../std_lib/memory.h"
#include "vga.h"
#include "io.h"

Terminal TERMINAL{};

void Terminal::put(char c){
  put_entry_at(c, this->color, this->column, this->row);
}

void Terminal::set_bg(VgaColor bg){
  TERMINAL.color &= ~0xf0;
  TERMINAL.color |= bg<<4;
}
void Terminal::set_fg(VgaColor fg){
  TERMINAL.color &= ~0xf;
  TERMINAL.color |= fg;
}

void Terminal::scroll(){
  memmove(buffer, buffer+VGA_WIDTH, VGA_ENTRY_SIZE*(VGA_HEIGHT-1)*VGA_WIDTH);
  memset(buffer+(VGA_HEIGHT-1)*VGA_WIDTH, VGA_DEFAULT_ENTRY, VGA_WIDTH);
}

void Terminal::put_entry_at(char c, uint8_t color, size_t x, size_t y){
  const size_t index = y * VGA_WIDTH + x;

  switch(c){
    case '\n':{
      column = 0;
      if(++row == VGA_HEIGHT){
        this->row--;
        scroll();
      }
    }break;
    default:{
      this->buffer[index] = vga_entry(c, color);
      if(++column == VGA_WIDTH){
        this->column = 0;
        if(++row == VGA_HEIGHT){
          this->row--;
          scroll();
        }
      }
    }break;
  }
}


Terminal::Terminal()
  :row{0},column{0}
  ,color{vga_entry_color(VGA_COLOR_GREEN, VGA_COLOR_BLACK)}
  ,buffer{reinterpret_cast<uint16_t*>(0xB8000)}{
  for(size_t y=0;y<VGA_HEIGHT;++y)
    for(size_t x=0;x<VGA_WIDTH;++x){
      const size_t index = y * VGA_WIDTH + x;
      this->buffer[index] = vga_entry(' ', this->color);
    }  
}

size_t Terminal::parse_ansi_code(const char* code, size_t size){
  size_t i=0;
  for(;i<size;++i)
    while(code[i]!='m'){
      size_t len;
      int n = stoi(&(code[i]), &len);
      if((30<=n && n<=37) || (n>=90 && n<=97))
        set_fg(ansi_to_vga(n));
      else if((40<=n && n<=47) || (100<=n && n<=107))
        set_bg(ansi_to_vga(n));
      i+=len;
      while(data[i]!=';' && code[i]!='m') i++;
    }
  return i; 
}


void Terminal::write(const char* data, size_t size){
  for(size_t i=0;i<size;++i){
    switch(data[i]){
      case '\007': // BEL
        bell();
      break;  
      case '\010': // Backspace
        key_press(Key::BACKSPACE);
      break;
      case '\t': // TAB
        key_press(Key::TAB);
      break;
      case '\n': // new line
        key_press(Key::RETURN);
      break;
      case '\v': // vertical TAB
      case '\f': // linefeed
        key_press(Key::RETURN);
        key_press(Key::TAB);
      break;
      case '\r': // carriege return
        this->column = 0;
      break;
      case '\e': // ansi escape
        ansi_sequence = get_pos();
      break; 
    }
    if(data[i] == '\e'){
      i+=parse_ansi_code(&data[i], size-i);
    }
    TERMINAL.put(data[i]);
  }
}

void Terminal::write_string(const char* str){
  write(str, strlen(str));
}


void Terminal::bell(){ 
  //Set the PIT to the desired frequency
	uint32_t div = 1193180 / 1000;
	outb(0x43, 0xb6);
	outb(0x42, (uint8_t) (div) );
	outb(0x42, (uint8_t) (div >> 8));

   //And play the sound using the PC speaker
	uint8_t tmp = inb(0x61);
 	if (tmp != (tmp | 3)) {
		outb(0x61, tmp | 3);
	}

	tmp = inb(0x61) & 0xFC;
	outb(0x61, tmp);
}

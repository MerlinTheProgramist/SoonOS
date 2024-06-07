#include <stddef.h>
#include <stdint.h>
#include "tty.h"
#include "../std_lib/memory.h"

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
  memmove(buffer, buffer+VGA_WIDTH, (VGA_HEIGHT-1)*VGA_WIDTH);
}

void Terminal::put_entry_at(char c, uint8_t color, size_t x, size_t y){
  const size_t index = y * VGA_WIDTH + x;

  switch(c){
    case '\n':
      column = 0;
      if(++row == VGA_HEIGHT){
        this->row--;
        scroll();
      }
      break;
    default:
    this->buffer[index] = vga_entry(c, color);
      if(++column == VGA_WIDTH){
        this->column = 0;
        if(++row == VGA_HEIGHT){
          this->row --;
          scroll();
        }
      }
      break;
  }
}


Terminal::Terminal(){
  this->row = 0;
  this->column = 0;
  this->color = vga_entry_color(VGA_COLOR_GREEN, VGA_COLOR_BLACK);
  this->buffer = (uint16_t*)0xB8000;
  for(size_t y=0;y<VGA_HEIGHT;++y)
    for(size_t x=0;x<VGA_WIDTH;++x){
      const size_t index = y * VGA_WIDTH + x;
      this->buffer[index] = vga_entry(' ', this->color);
    }  
}

void Terminal::write(const char* data, size_t size){
  for(size_t i=0;i<size;++i){
    if(strncmp(&data[i], "\033[", 2)==0){
      i++;
      while(data[i]!='m'){
        i++;
        int n = stoi(&data[i]);
        if((30<=n && n<=37) || (n>=90 && n<=97))
          set_fg(ansi_to_vga(n));
        else if((40<=n && n<=47) || (100<=n && n<=107))
          set_bg(ansi_to_vga(n));
        while(data[++i]!=';' && data[i]!='m') ;
      }
      i++;
        
    }
    TERMINAL.put(data[i]);
  }
}

void Terminal::write_string(const char* str){
  write(str, strlen(str));
}

void printf(const char* fmt, ...){
  
}


#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#include "tty.h"
#include "../std_lib/memory.h"

#if defined(__linux__)
#error "You are not using a cross compiler!"
#endif


const char* ansi_art = 
  #include "legacy_art.ans"
;

extern "C"
void kernel_main(){
  terminal_write_string("[MerOS] Welcome to MerOS!!!\n");
  set_fg(VGA_COLOR_LIGHT_MAGENTA);
  terminal_write_string("after new line!\n");

}

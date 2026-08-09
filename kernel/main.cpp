#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#include "tty.h"
#include "../std_lib/memory.h"
#include "../std_lib/printf.h"
#include "logo.h"

#ifdef __linux__
#error "You are not using a cross compiler!"
#endif

#define kprintf(...) printf("[PiKernel] " __VA_ARGS__)

;

extern "C"
void kernel_main(){
  TERMINAL.set_fg(VGA_COLOR_LIGHT_GREEN);
  printf("%s", logo);
  TERMINAL.set_fg(VGA_COLOR_LIGHT_MAGENTA);
  kprintf("Welcome to SoonOS!!!\n");
  TERMINAL.set_fg(VGA_COLOR_LIGHT_GREEN);
}

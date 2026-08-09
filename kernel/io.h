#pragma once
#include <cstdint>

static inline void outb(uint16_t port, uint8_t val){
  __asm__ volatile ("outb %b0, %w1" : : "a"(val), "Nd"(port) : "memory");
}

static inline uint8_t inb(uint16_t port){
  uint8_t ret;
  __asm__ volatile ("inb %w1, %b0"
                   : "=a"(ret) // 0 (override)
                   : "Nd"(port) // 1 (immediate if port in range 0-255)
                   : "memory");
  return ret;
}

void timer_wait(int ticks){
  static volatile unsigned int timer_ticks = 0;
  unsigned int eticks = timer_ticks + ticks;
  while(timer_ticks < eticks) 
  {
      __asm__ __volatile__ ("sti//hlt//cli");
  }
}

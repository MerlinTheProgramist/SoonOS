#include <stddef.h>

#include "src/memmove.hpp"
#include "src/memset.hpp"

#define __is_libc

extern "C"{
size_t strlen(const char* str);
int stoi(const char* str, size_t* pos=nullptr, int base=10);  
int itoa(int value, char *sp, int radix);

int strcmp(const char* str1, const char* str2);
int strncmp(const char* str1, const char* str2, size_t n); 
}

#include <stddef.h>
#include <stdint.h>

#define __is_libc

extern "C"{

void *memmove(void *dest, const void *src, size_t len);

size_t strlen(const char* str);
int stoi(const char* str);

int strcmp(const char* str1, const char* str2);
int strncmp(const char* str1, const char* str2, size_t n); 
}

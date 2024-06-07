#include <stdbool.h>
#include <stddef.h>
#include "../memory.h"

int strcmp(const char* str1, const char* str2){
  for(;*str1!='\0' && *str1 == *str2; ++str1, ++str2);
  return *((unsigned char*)str1) - *((unsigned char*)str2);
}

int strncmp(const char* str1, const char* str2, size_t n){
  for(;n>1 && *str1 == *str2; ++str1, ++str2, n--);
  return *((unsigned char*)str1) - *((unsigned char*)str2);
}

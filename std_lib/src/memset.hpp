#include <stddef.h>

template<typename T=char>
T* memset(T *dest, T ch, size_t count){
  for(;count > 0; count--){
    dest[count-1] = ch;
  }
  return dest;
}

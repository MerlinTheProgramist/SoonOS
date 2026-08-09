#include <cassert>

#include "../memory.h"

int main(){
  char buffer[100];
  char buffer2[10];

  memset(buffer2, 'a', 10);
  for(int i=0;i<10;++i)
    assert(buffer2[i] == 'a');

  memmove(buffer, buffer2, 10);
  assert(strlen(buffer) == 10);
}

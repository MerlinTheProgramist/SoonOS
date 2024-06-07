#include <stdbool.h>
#include "../memory.h"

int stoi(const char* str){
  int ans{0};
  for(;'0'<=*str && *str<='9'; ++str)
    ans*=10, ans+=*str-'0';
  return ans;
}

#include "../memory.h"
#include "../ctype.h"

bool char_range_check(char x, int base){
  bool check = '0' <= x && x <= ('0' + base-1);
  if(base <= 10)
    return check;

  x = tolower(x);
  return check || ('a' <= x && x <= ('a'+base-11));  
}

int char_to_int(char x, int base){
  if(base <= 10 || ('0' <= x && x <= '9'))
    return x-'0';
  return tolower(x)-'a';
}


int stoi(const char* str, size_t* pos, int base){
  if(pos) *pos = 0;

  int ans{0};
  // if(*str=='-')
  for(;char_range_check(*str, base-1); ++str){
    ans*=base, ans+=*str-'0';
    if(pos) (*pos)++;
  }
  return ans;
}

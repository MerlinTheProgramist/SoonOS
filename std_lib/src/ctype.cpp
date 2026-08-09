#include "../ctype.h"

bool isupper(char c){
  return 'A' <= c && c <= 'Z';
}

char tolower(char c){
  return isupper(c) ? c + ('a'-'A') : c;
}

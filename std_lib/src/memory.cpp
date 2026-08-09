#include "memmove.hpp"
#include "memset.hpp"

template<> char* memmove<char>(char*, const char*, size_t);
template<> char* memset<char>(char*, char, size_t);

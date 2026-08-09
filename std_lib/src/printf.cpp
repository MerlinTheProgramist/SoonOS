#include <stdarg.h>
#include <stddef.h>
#include <limits.h>
#include "../../kernel/tty.h"
#include "../printf.h"
#include "../memory.h"

const int EOF = '\0';

int putchar(int ic){
  char c = (char)ic;
  TERMINAL.write(&c, sizeof(c));
  return ic;
}

static bool print(const char* data, size_t len){
  // const unsigned char* bytes = (const unsigned char*)data;
  TERMINAL.write(data, len);
  // for(size_t i=0;i<len;++i)
  //   if(putchar(bytes[i])==EOF)
  //     return false;
  return true;
}

int printf(const char* format, ...){
  va_list parameters;
  va_start(parameters, format);

  int written = 0;
 
  	while (*format != '\0') {
  		size_t maxrem = INT_MAX - written;
 
  		if (format[0] != '%' || format[1] == '%') {
  			if (format[0] == '%')
  				format++;
  			size_t amount = 1;
  			while (format[amount] && format[amount] != '%')
  				amount++;
  			if (maxrem < amount) {
  				// TODO: Set errno to EOVERFLOW.
  				return -1;
  			}
  			if (!print(format, amount))
  				return -1;
  			format += amount;
  			written += amount;
  			continue;
  		}
 
  		const char* format_begun_at = format++;
 
  		switch(*format){
  	  case 'c':{
  			format++;
  			char c = (char) va_arg(parameters, int /* char promotes to int */);
  			if (!maxrem) {
  				// TODO: Set errno to EOVERFLOW.
  				return -1;
  			}
  			if (!putchar(c))
  				return -1;
  			written++;
  		}break;
  		case 's':{ // format string
  			format++;
  			const char* str = va_arg(parameters, const char*);
  			size_t len = strlen(str);
  			if (maxrem < len) {
  				// TODO: Set errno to EOVERFLOW.
  				return -1;
  			}
  			if (!print(str, len))
  				return -1;
  			written += len;
  		}break;
  		case 'i':{ // format int
        format++;
        const int integer = va_arg(parameters, int);
        char number_str[10+1]; 
        int len = itoa(integer, number_str, 10);
        if(!print(number_str, len))
          return -1;
        written += len;
  		}break;
  		default:
  			format = format_begun_at;
  			size_t len = strlen(format);
  			if (maxrem < len) {
  				// TODO: Set errno to EOVERFLOW.
  				return -1;
  			}
  			if (!print(format, len))
  				return -1;
  			written += len;
  			format += len;
  		}
  	}
 
  	va_end(parameters);
  	return written;
}

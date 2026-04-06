
#include "kw_util.h"

int fill_kw(char *str, char delim, char *kw) {

  while (str[0] && str[0] != delim) {

    *kw = *str;
    
    str++;
    kw++;
    
  }

  return 0;
  
}

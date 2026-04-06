
#include <stdio.h>

#include <stddef.h>

#include <string.h>

#include "str_nocr.h"

void str_nocr(char *dst_str, size_t len, char *src_str, char *ignore) {

  size_t str_idx;

  long int ignore_idx, num_ignore;

  num_ignore = strlen(ignore);
  
  for (str_idx = 0; str_idx < len; str_idx++) {

    for (ignore_idx = 0; ignore_idx < num_ignore; ignore_idx++) {

      if (src_str[str_idx] == ignore[ignore_idx]) {

	dst_str[str_idx] = 0;

	return;

      }
      
    }
    
    dst_str[str_idx] = src_str[str_idx];
    
  }

}

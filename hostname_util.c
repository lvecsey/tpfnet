
#include <stdio.h>
#include <stdlib.h>

#include <stdint.h>

#define _GNU_SOURCE
#include <string.h>

#include "hostname_util.h"

int split_hostname(char *hostname_port, char delim, char **fill_hostname, char **fill_port) {

  char *delim_ptr;

  size_t len;
  
  delim_ptr = strchr(hostname_port, delim);

  if (delim_ptr != NULL) {

    char *str_port;

    len = (delim_ptr - hostname_port);
    
    str_port = malloc(len+1);
    memset(str_port, 0, len+1);
    strncpy(str_port, (delim_ptr + 1), len);

    *fill_port = str_port;

  }

  else {

    len = strlen(hostname_port);
  
  }

  {

    char *hostname;
    
    hostname = malloc(len+1);
    memset(hostname, 0, len+1);
    strncpy(hostname, hostname_port, len);

    *fill_hostname = hostname;

  }    
  
  return 0;
  
}

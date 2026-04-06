#ifndef CONNECTION_H
#define CONNECTION_H

#include <stdint.h>

#include "transactions.h"

enum { CONNECTED, BANNER, TRANSACTIONS };

typedef struct {

  uint64_t state;

  int fd;

  transaction trns;
  
} connection;

#endif

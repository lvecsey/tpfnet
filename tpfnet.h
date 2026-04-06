#ifndef TPFNET_H
#define TPFNET_H

#include <stdint.h>

#include "nodelist_csv.h"

typedef struct {

  uint64_t *node_id;

  char *cache_dir;
  
  node_row *node_rows;
  
} tpfnet;

#endif

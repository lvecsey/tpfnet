#ifndef SENDSET_H
#define SENDSET_H

#include <stdint.h>

typedef struct {

  uint64_t node_id;

  char *cache_dir;
  
  char *subdir, *rel_fn;
  
} sendset;

char *combine_filename(sendset *ss);

#endif

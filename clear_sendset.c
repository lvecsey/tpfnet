
#include <stdio.h>
#include <stdlib.h>

#include "clear_sendset.h"

void clear_sendset(sendset *ss) {

  ss->node_id = 0;
  ss->cache_dir = NULL;

  free(ss->subdir);
  free(ss->rel_fn);

  ss->subdir = NULL;
  ss->rel_fn = NULL;
  
}

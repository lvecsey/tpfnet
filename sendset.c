
#include <stdio.h>
#include <stdlib.h>

#include <string.h>

#include "sendset.h"

char *combine_filename(sendset *ss) {

  char *cache_fn;

  size_t combined_len;

  int retval;
  
  combined_len = strlen(ss->cache_dir) + strlen(ss->subdir) + strlen(ss->rel_fn) + 2;

  cache_fn = malloc(combined_len+1);
  if (cache_fn == NULL) {
    perror("malloc");
    return NULL;
  }

  memset(cache_fn, 0, combined_len+1);

  retval = snprintf(cache_fn, combined_len+1, "%s/%s/%s", ss->cache_dir, ss->subdir, ss->rel_fn);
  if (retval != combined_len) {
    free(cache_fn);
    printf("%s: Error with snprintf. Returned %d.\n", __FUNCTION__, retval);
    return NULL;
  }
  
  return cache_fn;

}

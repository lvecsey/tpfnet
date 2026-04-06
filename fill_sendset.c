
#include <stdio.h>

#include <stdlib.h>

#include <stdint.h>

#include <string.h>

#include "sendset.h"

#include "fill_sendset.h"

sendset fill_sendset(char *cache_dir, char *cmd_substr) {

  sendset ss;

  char nodeid_str[24];

  unsigned long long nodeid_tmp;

  char subdir[16];

  char rel_str[256];
  
  int retval;
    
  ss.cache_dir = cache_dir;

  memset(nodeid_str, 0, sizeof(nodeid_str));

  memset(subdir, 0, sizeof(subdir));
  memset(rel_str, 0, sizeof(rel_str));
  
  retval = sscanf(cmd_substr, "%llu %s %s", &nodeid_tmp, subdir, rel_str);  
  if (retval != 3) {
    ss.subdir = NULL;
    ss.rel_fn = NULL;
    return ss;
  }

  ss.node_id = nodeid_tmp;
  
  {

    size_t len;

    len = strlen(subdir);
    ss.subdir = strndup(subdir, len);
    if (ss.subdir == NULL) {
      perror("strndup");
      ss.rel_fn = NULL;
      return ss;
    }

    len = strlen(rel_str);
    ss.rel_fn = strndup(rel_str, len);
    if (ss.rel_fn == NULL) {
      perror("strndup");
      free(ss.subdir);
      ss.subdir = NULL;
      return ss;
    }

  }
  
  return ss;

}


  

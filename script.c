
#include <stdio.h>

#include <string.h>

#include "tpfnet.h"

#include "script.h"

#include "client.h"

#include "sendset.h"

#include "fill_sendset.h"

#include "hostname_util.h"

#include "kw_util.h"

int single_script(char *script_cmd, void *arg) {

  tpfnet *tn;

  long int cmd_id;

  char cmd_str[40];

  char *remote_hostname, *remote_port;

  int retval;
  
  tn = (tpfnet*) arg;

  memset(cmd_str, 0, sizeof(cmd_str));
  
  retval = fill_kw(script_cmd, ' ', cmd_str);
  if (retval == -1) {
    printf("Problem extracting command string.\n");
    return -1;
  }
    
  cmd_id = cmd_fromstr(cmd_str);

  printf("[SCRIPT] Processing command %s (%ld)\n", cmd_str, cmd_id);
    
  switch (cmd_id) {
  case ASSIGN:

    {

      char *hostname_port;
	
      remote_hostname = NULL;
      remote_port = NULL;

      hostname_port = script_cmd;

      if (NULL == strchr(hostname_port, ' ')) {
	printf("No remote destination specified for ASSIGN command.\n");
	return -1;
      }
	
      while(hostname_port[0] != ' ') {
	hostname_port++;
      }

      hostname_port++;

      printf("[NETWORK] Extracting hostname and port.\n");
	
      if (hostname_port[0] != 0 && hostname_port[0] != '\n') {
	    
	retval = split_hostname(hostname_port, ':', &remote_hostname, &remote_port);
	if (retval == -1) {
	  printf("Use a valid hostname:port.\n");
	  return -1;
	}

      }

      {
	uint64_t node_id;
      
	node_id = find_noderow(tn->node_rows, hostname_port);

	printf("Looked up Node ID %lu\n", node_id);

	printf("[NETWORK] Connecting to %s:%s\n", remote_hostname, remote_port);
	
	retval = connect_tcp(remote_hostname, remote_port, cmd_id, &node_id, NULL);
	if (retval == -1) {
	  printf("[CONNECT] Error with connection transaction to %s.\n", hostname_port);
	  return -1;
	}

      }
	
    }

    break;

  case SEND:
  case EXEC:
      
    {
      
      sendset ss;

      char *cmd_substr;

      cmd_substr = script_cmd;

      while(cmd_substr[0] != ' ') {
	cmd_substr++;
      }

      cmd_substr++;

      printf("[CACHE] Determining complete filename.\n");
	
      ss = fill_sendset(tn->cache_dir, cmd_substr);
      if (ss.subdir == NULL || ss.rel_fn == NULL) {
	printf("[CACHE] Problem with cache directory or relative filename.\n");
	return -1;
      }

      {

	char *hostname_port;

	printf("[LOOKUP] Node ID %lu, retrieving hostname and port.\n", ss.node_id);
	  
	hostname_port = lookup_address(tn->node_rows, ss.node_id);
	if (hostname_port == NULL) {
	  printf("[LOOKUP] Failed to match given Node ID.\n");
	  return -1;
	}

	printf("[LOOKUP] Matched on %s.\n", hostname_port);
	  
	remote_hostname = NULL;
	remote_port = NULL;
	  
	retval = split_hostname(hostname_port, ':', &remote_hostname, &remote_port);
	if (retval == -1) {
	  printf("Use a valid hostname:port.\n");
	  return -1;
	}	

	printf("[NETWORK] Connecting to remote host.\n");
	  
	retval = connect_tcp(remote_hostname, remote_port, cmd_id, NULL, &ss);	
	if (retval == -1) {
	  printf("[CONNECT] Error with connection transaction to %s.\n", hostname_port);
	  return -1;
	}

	free(hostname_port);
	  
      }

    }
	
    break;
      
  default:

    printf("No match for command.\n");

    return -1;
      
  }

  printf("[SCRIPT] Done.\n");
    

  
  return 0;
  
}

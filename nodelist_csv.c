
#include <stdio.h>
#include <stdlib.h>

#include <stdint.h>

#include <string.h>

#include "nodelist_csv.h"

node_row *import_nodelist(char *nodelist_fn) {

  FILE *fp;

  node_row *node_rows, *w_rowptr;

  long int avail_rows, num_rows;
  
  int retval;
  
  fp = fopen(nodelist_fn, "r");
  if (fp == NULL) {
    perror("fopen");
    return NULL;
  }

  avail_rows = 10;
  
  node_rows = calloc(avail_rows, sizeof(node_row));
  if (node_rows == NULL) {
    perror("calloc");
    return NULL;
  }

  num_rows = 0;
  
  {
    char *line;
    size_t len;

    node_row row;

    char *nodeid_str, *hostname_port;
    
    line = NULL;
    len = 0;

    w_rowptr = node_rows;

    while ((retval = getline(&line,&len,fp)) != -1) {

      nodeid_str = NULL;
      hostname_port = NULL;
      
      retval = csv_nodeline(line, ',', (char**) &nodeid_str, (char**) &hostname_port);

      {

	size_t hp_len;

	long long unsigned int nodeid_tmp;
	
	retval = sscanf(nodeid_str, "%llu", &nodeid_tmp);
	if (retval != 1) {
	  perror("sscanf");
	  return NULL;
	}

	row.node_id = nodeid_tmp;
	
	hp_len = strlen(hostname_port);
	row.hostname_port = malloc(hp_len+1);
	if (row.hostname_port==NULL) {
	  perror("malloc");
	  free(node_rows);
	  return NULL;
	}
	strncpy(row.hostname_port, hostname_port, hp_len+1);
      }

      *w_rowptr = row;

      w_rowptr++;
      
      num_rows = (w_rowptr - node_rows);
      
      if (num_rows == avail_rows) {

	node_row *tmp_rows;
	
	avail_rows += 10;

	tmp_rows = reallocarray(node_rows, avail_rows, sizeof(node_row));
	if (tmp_rows == NULL) {
	  perror("reallocarray");
	  free(node_rows);
	  return NULL;
	}

	node_rows = tmp_rows;

	w_rowptr = (node_rows + num_rows);
	
      }

      
    }

    free(line);
  }

  if (num_rows >= avail_rows) {

    node_row *tmp_rows;
	
    avail_rows += 10;

    tmp_rows = reallocarray(node_rows, avail_rows, sizeof(node_row));
    if (tmp_rows == NULL) {
      perror("reallocarray");
      free(node_rows);
      return NULL;
    }

    node_rows = tmp_rows;

    w_rowptr = (node_rows + num_rows);
    
  }

  *w_rowptr = (node_row) { .node_id = 0, .hostname_port = NULL };
  
  retval = fclose(fp);
  if (retval == -1) {
    perror("fclose");
    return NULL;
  }
  
  return node_rows;

}

int display_nodelist(node_row *rows) {

  for (;;) {

    if (0 == rows->node_id || rows->hostname_port == NULL) {
      break;
    }
    
    printf("%lu %s\n", rows->node_id, rows->hostname_port);
        
    rows++;

  }

  return 0;
  
}

int csv_nodeline(char *csv_line, char delim, char **fill_nodeid, char **fill_hostnameport) {

  char *delim_ptr;

  size_t len;

  char *r_ptr;
  
  delim_ptr = strchr(csv_line, delim);

  if (delim_ptr != NULL) {

    char *nodeid_str;

    len = (delim_ptr - csv_line);
    
    nodeid_str = malloc(len+1);
    memset(nodeid_str, 0, len+1);
    strncpy(nodeid_str, csv_line, len);

    *fill_nodeid = nodeid_str;
    
  }

  r_ptr = (delim_ptr == NULL) ? csv_line : (delim_ptr+1);

  len = 0;
  for (;;) {
    if (r_ptr[len] == '\n' || r_ptr[len] == 0) {
      break;
    }
    len++;
  }
    
  {

    char *hostname;
    
    hostname = malloc(len+1);
    memset(hostname, 0, len+1);
    strncpy(hostname, r_ptr, len);

    *fill_hostnameport = hostname;

  }    
  
  return 0;
  
}

uint64_t find_noderow(node_row *rows, char *hostname_port) {

  size_t len;

  len = strlen(hostname_port);
  
  while (rows != NULL) {
   
    if (!strncmp(rows->hostname_port, hostname_port, len)) {

      return rows->node_id;

    }
    
    rows++;

  }
  
  return 0;

}

char *lookup_address(node_row *rows, uint64_t node_id) {

  char *hostname_port;

  hostname_port = NULL;
  
  for (;;) {
  
    if (0 == rows->node_id || rows->hostname_port == NULL) {
      break;
    }
    
    if (rows->node_id == node_id) {

      size_t len;

      len = strlen(rows->hostname_port);

      hostname_port = malloc(len+1);
      if (hostname_port == NULL) {
	perror("malloc");
	return NULL;
      }

      strncpy(hostname_port, rows->hostname_port, len+1);

      break;
      
    }
    
    rows++;

  }
  
  return hostname_port;
  
}

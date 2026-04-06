#ifndef NODELIST_CSV_H
#define NODELIST_CSV_H

#include <stdint.h>

typedef struct {
  uint64_t node_id;
  char *hostname_port;
} node_row;

int csv_nodeline(char *csv_line, char delim, char **fill_nodeid, char **fill_hostnameport);

node_row *import_nodelist(char *nodelist_fn);

uint64_t find_noderow(node_row *rows, char *hostname_port);

char *lookup_address(node_row *rows, uint64_t node_id);

int display_nodelist(node_row *rows);

#endif


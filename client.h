#ifndef CLIENT_H
#define CLIENT_H

#include <stdint.h>

#include <stddef.h>

#include <rpc/xdr.h>

#include "sendset.h"

typedef struct {
  long int cmd_id;
  char *str;
} str_item;

enum { ASSIGN = 1, SEND, EXEC };

typedef struct {
  uint64_t node_id;
} assign_arg;

typedef struct {
  uint64_t node_id;
  FILE *fp;
  char *subdir;
  char *rel_fn;
} send_arg;

typedef struct {
  uint64_t node_id;
  char *subdir;
  char *rel_fn;
} exec_arg;

extern str_item client_items[];

extern size_t xdr_memsize;

typedef unsigned int (*FillXDR)(XDR *xdrs, void *buf, size_t sz, void *arg);

int tcp_send(int s, FillXDR fill_xdr, void *arg);

int connect_tcp(char *remote_hostname, char *remote_port, long int cmd_id, uint64_t *node_id, sendset *ss);

long int cmd_fromstr(char *cmd_str);

#endif

  

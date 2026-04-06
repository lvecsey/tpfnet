#ifndef PROCESS_CMD_H
#define PROCESS_CMD_H

#include <stddef.h>

#include <stdint.h>

int process_xdrdata(char *cache_dir, uint64_t *node_id, void *buf, size_t len, int (*script_callback)(char *script_cmd, void *arg), void *script_arg);

#endif

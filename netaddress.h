#ifndef NETADDRESS_H
#define NETADDRESS_H

#include <sys/types.h>
#include <sys/socket.h>
#include <netdb.h>

// ai_socktype SOCK_STREAM, SOCK_DGRAM, etc.

int fill_address(char *str_hostname, char *str_port, int ai_socktype, struct sockaddr_in *addr);

#endif

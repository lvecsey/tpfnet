
#include <stdio.h>

#include <sys/types.h>
#include <sys/socket.h>
#include <netdb.h>

#include <string.h>

#include <errno.h>

#include "netaddress.h"

int fill_address(char *str_hostname, char *str_port, int ai_socktype, struct sockaddr_in *addr) {

  struct addrinfo  hints;

  struct addrinfo  *result, *rp;

  int retval;

  memset(&hints, 0, sizeof(hints));
  hints.ai_family = AF_UNSPEC;    /* Allow IPv4 or IPv6 */
  hints.ai_socktype = ai_socktype;
  hints.ai_flags = 0;
  hints.ai_protocol = 0;

  printf("%s: %s:%s\n", __FUNCTION__, str_hostname, str_port);
  
  retval = getaddrinfo(str_hostname, str_port, &hints, &result);
  if (retval != 0) {
    fprintf(stderr, "getaddrinfo: %s\n", gai_strerror(retval));
    return -1;
  }

  for (rp = result; rp != NULL; rp = rp->ai_next) {

    struct sockaddr *ai_addr;
    
    printf("[DEBUG] %d %d %d\n", rp->ai_family, rp->ai_socktype, rp->ai_protocol);

    ai_addr = rp->ai_addr;

    printf("Address family %d\n", ai_addr->sa_family);

    switch(ai_addr->sa_family) {
    case AF_INET:

      printf("IPV4\n");

      {

	in_addr_t s_addr;

	uint16_t port;
	
	memcpy(addr, rp->ai_addr, sizeof(struct sockaddr_in));
	
	s_addr = ntohl(addr->sin_addr.s_addr);

	port = ntohs(addr->sin_port);
	
	printf("IP %u.%u.%u.%u Port %u\n", 255 & (s_addr >> 24), 255 & (s_addr >> 16), 255 & (s_addr >> 8), s_addr & 255, port);

      }
      
      break;

    case AF_INET6:
      printf("IPV6\n");
      break;
    }

    
  }

  freeaddrinfo(result);
  
  return 0;

}



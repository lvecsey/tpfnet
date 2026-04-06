
#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>

#include <stdint.h>

#include <string.h>

#include <netdb.h>

#include <sys/socket.h>

#include <sys/epoll.h>

#include <errno.h>

#include "hostname_util.h"

#include "nonblock.h"

#include "connection.h"

#include "nodelist_csv.h"

#include "tpfnet.h"

#include "kw_util.h"

#include "client.h"

#include "netaddress.h"

#include "fill_sendset.h"

#include "process_cmd.h"

#include "script.h"

int main(int argc, char *argv[]) {

  int opt;

  char *progname;

  int epfd;

  struct epoll_event event;

  int s;
  
  int retval;

  unsigned char *buf;
  size_t len;
  socklen_t addrlen = sizeof(struct sockaddr_in);
  struct sockaddr_in bind_addr;

  char *bind_hostname, *bind_port;

  uint64_t node_id;

  char *remote_hostname;

  char *remote_port;

  char *script_cmd;

  char *nodelist_fn;

  tpfnet tn;
  
  uint64_t counter;

  int verbose;
  
  progname = "tpfnet";

  {
    script_cmd = NULL;
  }

  {
    tn.node_id = &node_id;
    tn.cache_dir = NULL;
  }
  
  {
    verbose = 1;
  }

  {
    xdr_memsize = 32768;
  }
  
  while ((opt = getopt(argc, argv, "ab:n:c:e:m:d:q")) != -1) {
    switch (opt) {
    case 'q':
      verbose = 0;
      break;
    case 'b':
      {

	bind_hostname = NULL;
	bind_port = NULL;

	if (optarg == NULL) {
	  break;
	}
	
	{

	  printf("%s\n", optarg);
	
	  retval = split_hostname(optarg, ':', &bind_hostname, &bind_port);
	  if (retval == -1) {
	    printf("Use a valid hostname:port.\n");
	    return -1;
	  }

	}
	  
      }
      break;
    case 'n':
      {
	char *nodeid_str;
	unsigned long long nodeid_tmp;
	nodeid_str = optarg;

	if (nodeid_str == NULL) {
	  break;
	}
	
	retval = sscanf(nodeid_str, "%llu", &nodeid_tmp);
	if (retval != 1) {
	  printf("Problem reading Node ID value.\n");
	  return -1;
	}
	node_id = nodeid_tmp;
      }
      break;
    case 'c':
      {

	remote_hostname = NULL;
	remote_port = NULL;

	if (optarg != NULL) {
	
	  retval = split_hostname(optarg, ':', &remote_hostname, &remote_port);
	  if (retval == -1) {
	    printf("Use a valid hostname:port.\n");
	    return -1;
	  }

	}
	  
      }
      break;
    case 'd':
      if (optarg != NULL) {
	tn.cache_dir = optarg;
      }
      break;
    case 'm':
      if (optarg != NULL) {
	long int tmp_memsize;
	tmp_memsize = strtol(optarg, NULL, 10);
	if (tmp_memsize > 0) {
	  xdr_memsize = tmp_memsize;
	  printf("[XDR] Updated XDR memory size to %lu\n", xdr_memsize);
	}
      }
      break;
    case 'e':

      if (optarg != NULL) {

	script_cmd = optarg;
	
      }
      
      break;
    default:
      fprintf(stderr, "Usage: %s [-n NodeID] [-b] BindAddress:Port\n",
	      argv[0]);
      exit(EXIT_FAILURE);
    }
  }

  if (tn.cache_dir == NULL) {

    size_t len;

    char *home_cachebase;

    char *env_HOME;
    
    home_cachebase = ".cache/tpfnet";

    env_HOME = getenv("HOME");

    if (env_HOME != NULL) {

      len = strlen(env_HOME) + strlen(home_cachebase) + 1;

      tn.cache_dir = malloc(len+1);
      if (tn.cache_dir == NULL) {
	perror("malloc");
	return -1;
      }

      memset(tn.cache_dir, 0, len+1);

      retval = snprintf(tn.cache_dir, len+1, "%s/%s", env_HOME, home_cachebase);
      if (retval != len) {
	perror("snprintf");
	return -1;
      }

    }
    
  }

  if (tn.cache_dir == NULL) {
    printf("[CACHE] No directory configured.\n");
    return -1;
  }

  printf("[CACHE] Using directory %s\n", tn.cache_dir);
  
  nodelist_fn = "nodelist.csv";

  tn.node_rows = import_nodelist(nodelist_fn);
  if (tn.node_rows == NULL) {
    printf("[NODELIST] Problem importing CSV file.\n");
    return -1;
  }

  display_nodelist(tn.node_rows);

  printf("[%s] Network setup.\n", __FUNCTION__);
  
  {

    struct protoent *pent;

    pent = getprotobyname("tcp");
    if (pent == NULL) {
      perror("getprotobyname");
      return -1;
    }
    
    s = socket(AF_INET, SOCK_STREAM, pent->p_proto);
    if (s == -1) {
      perror("socket");
      return -1;
    }
    
    retval = setNonblocking(s);
    if (retval != 0) {
      printf("[NETWORK] Problem setting socket to non-blocking.\n");
      return -1;
    }
    
  }

  printf("[NETWORK] Lookup address to bind to.\n");
  
  retval = fill_address(bind_hostname, bind_port, SOCK_STREAM, &bind_addr);
  if (retval == -1) {
    printf("[NETWORK] Problem looking up address.\n");
    return -1;
  }

  printf("Binding to port %s\n", bind_port);

  {

    addrlen = sizeof(struct sockaddr);    
  
    retval = bind(s, (const struct sockaddr*) &bind_addr, addrlen);
    if (retval == -1) {
      perror("bind");
      return -1;
    }

  }
  
  retval = listen(s, 5);
  if (retval == -1) {
    perror("listen");
    return -1;
  }

  printf("[NETWORK] Setting up epoll.\n");
  
  {

    epfd = epoll_create1(0);

    if (epfd == -1) {
      perror("epoll_create1");
      return -1;
    }
    
  }

  len = 512;
  
  buf = malloc(len);
  if (buf == NULL) {
    perror("malloc");
    return -1;
  }

  if (script_cmd != NULL) {

    retval = single_script(script_cmd, &tn);
    if (retval == -1) {
      printf("[SCRIPT] Error executing script command.\n");
      return -1;
    }
    
    return 0;
    
  }

  printf("[%s] Event loop.\n", __FUNCTION__);

  {

    struct epoll_event *events;
    
    struct timespec timeout;

    socklen_t addrlen;
    
    int cur_fd;
    
    int n;

    n = 10;
    
    events = calloc(n, sizeof(struct epoll_event));
    if (events == NULL) {
      perror("calloc");
      return -1;
    }

    counter = 0;
    
    for (;;) {

      if (0 == (counter % 500)) {
	if (verbose>=1) {
	  printf("[%lu]\n", counter);
	}
      }
      
      counter++;
      
      timeout.tv_sec = 0;
      timeout.tv_nsec = 750000;
      
      retval = epoll_pwait2(epfd, events, n, &timeout, NULL);
      if (retval == -1) {
	perror("epoll_pwait2");
	return -1;
      }

      if (retval > 0) {

	connection *cptr;
	
	long int ev_idx;
	for (ev_idx = 0; ev_idx < retval; ev_idx++) {

	  cptr = events[ev_idx].data.ptr;

	  if (events[ev_idx].events & EPOLLIN) {

	    printf("[NETWORK] EPOLLIN %d\n", cptr->fd);

	    addrlen = sizeof(struct sockaddr);

	    printf("Connection %d\n", cptr->fd);

	    {
	      ssize_t bytes_read;
	      bytes_read = read(cptr->fd, buf, len);
	      if (bytes_read == -1) {

		perror("read");

		/*
		  printf("[EPOLL] Removing file descriptor %d.\n", cptr->fd);
    
		  retval = epoll_ctl(epfd, EPOLL_CTL_DEL, cptr->fd, events + ev_idx);
		  if (retval == -1) {
		  perror("epoll_ctl");
		  return -1;
		  }	

		  retval = close(cptr->fd);
		  if (retval == -1) {
		  perror("close");
		  return -1;
		  }
		*/		
		
	      }

	      printf("[NETWORK] Read %ld bytes.\n", bytes_read);
	      
	    }

	  }

	  if (events[ev_idx].events & EPOLLOUT) {

	    printf("[NETWORK] EPOLLOUT %d\n", cptr->fd);

	    if (cptr->state == TRANSACTIONS) {

	      printf("[EPOLL] Removing file descriptor %d.\n", cptr->fd);
    
	      retval = epoll_ctl(epfd, EPOLL_CTL_DEL, cptr->fd, events + ev_idx);
	      if (retval == -1) {
		perror("epoll_ctl");
		return -1;
	      }	

	      retval = close(cptr->fd);
	      if (retval == -1) {
		perror("close");
		return -1;
	      }
	      
	    }
	    
	    if (cptr->state == BANNER) {

	      ssize_t bytes_read;

	      transaction *trns;

	      trns = &(cptr->trns);

	      printf("[TRANSACTION] Have %u bytes.\n", trns->pos_count);
	      
	      if (trns->pos_count < 4) {

		long int remaining_bytes;

		remaining_bytes = (4 - trns->pos_count);
		
		bytes_read = read(cptr->fd, &(trns->bytes_sz), remaining_bytes);
		if (bytes_read == -1) {
		  perror("read");
		  return -1;
		}

		if (bytes_read == 0) {

		  cptr->state = TRANSACTIONS;

		  continue;
		  
		}
		
		if (bytes_read > 0) {
		  trns->pos_count += bytes_read;
		}

	      }
	      
	      if (trns->pos_count == 4) {

		printf("[NETWORK] Expecting payload of %u bytes.\n", trns->bytes_sz);

		trns->xdr_buf = malloc(trns->bytes_sz);
		if (trns->xdr_buf == NULL) {
		  perror("malloc");
		  return -1;
		}

		trns->xdr_wptr = trns->xdr_buf;

	      }
	      
	      if (trns->pos_count >= 4 && (trns->pos_count < 4 + trns->bytes_sz)) {
		  
		long int remaining_bytes;

		remaining_bytes = (trns->xdr_wptr + trns->bytes_sz) - trns->xdr_buf;
		  
		bytes_read = read(cptr->fd, trns->xdr_wptr, remaining_bytes);
		if (bytes_read == -1) {
		  perror("read");
		  return -1;
		}

		if (bytes_read > 0) {
		  printf("[NETWORK] Read %ld bytes.\n", bytes_read);
		  trns->pos_count += bytes_read;
		  trns->xdr_wptr += bytes_read;
		}
				
	      }
	      
	      if (trns->pos_count == 4 + trns->bytes_sz) {

		printf("[TRANSACTION] Processing %u bytes.\n", trns->bytes_sz);
		
		retval = process_xdrdata(tn.cache_dir, tn.node_id, trns->xdr_buf, trns->bytes_sz, single_script, &tn);
		if (retval == -1) {
		  printf("%s: Error processing XDR payload.\n", __FUNCTION__);
		  return -1;
		}

		printf("[TRANSACTION] Clearing.\n");
		
		{
		  trns->pos_count = 0;
		  trns->bytes_sz = 0;
		  free(trns->xdr_buf);
		  trns->xdr_buf = NULL;
		}
		
	      }
	      
	    }
	    
	    if (cptr->state == CONNECTED) {
	      ssize_t bytes_written;
	      bytes_written = write(cptr->fd, "TPF!", 4);
	      if (bytes_written != 4) {
		perror("write");
		return -1;
	      }
	      cptr->state = BANNER;
	    }

	  }

	}
	  
	
	
      }
      
      cur_fd = accept(s, (struct sockaddr *restrict) &bind_addr, &addrlen);

      if (cur_fd == -1) {

	switch(cur_fd) {
	case EAGAIN:
	  usleep(500000);
	  break;

	  /*
	case EWOULDBLOCK:
	  break;
	  */

	case ENETDOWN:
	case EPROTO:
	case ENOPROTOOPT:
	case EHOSTDOWN:
	case ENONET:
	case EHOSTUNREACH:
	case EOPNOTSUPP:
	case ENETUNREACH:
	  continue;
	  
	default:
	  // printf("[NETWORK] Warning on accept.\n");
	  // perror("accept");
	  continue;
	  
	}
	
      }

      {
      
	event.events = EPOLLIN | EPOLLOUT;

	{
	  connection *cptr;
	  cptr = malloc(sizeof(connection));
	  if (cptr == NULL) {
	    perror("malloc");
	    return -1;
	  }

	  cptr->state = CONNECTED;
	  cptr->fd = cur_fd;

	  cptr->trns.pos_count = 0;
	  cptr->trns.bytes_sz = 0;
	  cptr->trns.xdr_buf = NULL;
	  cptr->trns.xdr_wptr = NULL;
	  
	  event.data.ptr = cptr;
	}
	  
	printf("[EPOLL] Adding file descriptor %d.\n", cur_fd);
    
	retval = epoll_ctl(epfd, EPOLL_CTL_ADD, cur_fd, &event);
	if (retval == -1) {
	  perror("epoll_ctl");
	  return -1;
	}	
	
      }

    }

    free(events);
    
  }
        
  printf("OK\n");
  
  return 0;

}


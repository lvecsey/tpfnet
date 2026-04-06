
#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>

#include <stdint.h>

#include <rpc/xdr.h>

#include <sys/types.h>
#include <sys/socket.h>
#include <sys/stat.h>
#include <fcntl.h>

#include <netdb.h>

#include <string.h>

#include "tpfnet.h"

#include "client.h"

#include "sendset.h"

#include "netaddress.h"

str_item client_items[] = {
  { .cmd_id = ASSIGN, .str = "ASSIGN" }
  ,{ .cmd_id = SEND, .str = "SEND" }
  ,{ .cmd_id = EXEC, .str = "EXEC" }  
};

size_t xdr_memsize;

unsigned int xdr_test(XDR *xdrs, void *buf, size_t sz, void *arg) {

  unsigned int xdr_len;
  
  long int n;

  bool_t bret;
  
  n = 1;
    
  bret = xdr_long(xdrs + 1, &n);
  if (bret != 1) {
    xdr_len = 0;
    return xdr_len;
  }
  
  xdr_len = xdr_getpos(xdrs + 1);

  xdr_destroy(xdrs + 1);

  return xdr_len;
    
}

unsigned int xdr_assign(XDR *xdrs, void *buf, size_t sz, void *arg) {

  unsigned int xdr_len;
  
  uint64_t *node_id;

  long int cmd_id;

  bool_t bret;
  
  node_id = (uint64_t*) arg;

  cmd_id = ASSIGN;
  
  bret = xdr_long(xdrs + 1, &cmd_id); 
  if (bret != 1) {
    return 0;
  }
  
  {
    unsigned int sizep;
    sizep = sizeof(uint64_t);
    bret = xdr_bytes(xdrs + 1, (char**) &node_id, &sizep, sizep);
    if (bret != 1) {
      return 0;
    }
  }

  xdr_len = xdr_getpos(xdrs + 1);

  xdr_destroy(xdrs + 1);

  return xdr_len;
  
}

unsigned int xdr_send(XDR *xdrs, void *buf, size_t sz, void *arg) {

  unsigned int xdr_len;

  long int cmd_id;

  bool_t bret;

  struct stat fs_buf;
  
  send_arg *sa;

  char *data;

  int retval;
  
  sa = (send_arg*) arg;
  
  cmd_id = SEND;
  
  bret = xdr_long(xdrs + 1, &cmd_id); 
  if (bret != 1) {
    return 0;
  }

  {

    unsigned int sizep;

    unsigned long pth_len;

    {
    
      uint64_t *node_id;

      node_id = &(sa->node_id);
    
      sizep = sizeof(uint64_t);
      bret = xdr_bytes(xdrs + 1, (char**) &(node_id), &sizep, sizep);
      if (bret != 1) {
	return 0;
      }

    }
      
    pth_len = strlen(sa->subdir);
    
    bret = xdr_u_long(xdrs + 1, &pth_len);
    if (bret != 1) {
      return 0;
    }

    sizep = pth_len;
    bret = xdr_bytes(xdrs + 1, (char**) &(sa->subdir), &sizep, sizep);
    if (bret != 1) {
      return 0;
    }

    pth_len = strlen(sa->rel_fn);

    bret = xdr_u_long(xdrs + 1, &pth_len);
    if (bret != 1) {
      return 0;
    }
    
    sizep = pth_len;
    bret = xdr_bytes(xdrs + 1, (char**) &(sa->rel_fn), &sizep, sizep);
    if (bret != 1) {
      return 0;
    }
    
  }

  
  {

    int fd;

    fd = fileno(sa->fp);
    if (fd == -1) {
      perror("fileno");
      return -1;
    }
    
    retval = fstat(fd, &fs_buf);
    if (retval == -1) {
      perror("fstat");
      return -1;
    }

    {
      unsigned long filesize;
      filesize = fs_buf.st_size;
      bret = xdr_u_long(xdrs + 1, &filesize);
      if (bret != 1) {
	return 0;
      }
    }
    
    data = malloc(fs_buf.st_size);
    if (data == NULL) {
      perror("malloc");
      return -1;
    }

    {
      size_t bread;
      bread = fread(data, 1, fs_buf.st_size, sa->fp);
      if (bread != fs_buf.st_size) {
	perror("fread");
	return -1;
      }
    }
    
  }
  
  {
    unsigned int sizep;
    sizep = fs_buf.st_size;
    bret = xdr_bytes(xdrs + 1, &data, &sizep, sizep);
    if (bret != 1) {
      return 0;
    }
  }
    
  {

    free(data);
    
  }
  
  xdr_len = xdr_getpos(xdrs + 1);

  xdr_destroy(xdrs + 1);
     
  return xdr_len;
  
}

unsigned int xdr_exec(XDR *xdrs, void *buf, size_t sz, void *arg) {

  unsigned int xdr_len;

  long int cmd_id;

  bool_t bret;
  
  exec_arg *ea;

  int retval;
  
  ea = (exec_arg*) arg;
  
  cmd_id = EXEC;
  
  bret = xdr_long(xdrs + 1, &cmd_id); 
  if (bret != 1) {
    return 0;
  }

  {

    unsigned int sizep;

    unsigned long pth_len;

    {
    
      uint64_t *node_id;

      node_id = &(ea->node_id);
    
      sizep = sizeof(uint64_t);
      bret = xdr_bytes(xdrs + 1, (char**) &(node_id), &sizep, sizep);
      if (bret != 1) {
	return 0;
      }

    }
      
    pth_len = strlen(ea->subdir);
    
    bret = xdr_u_long(xdrs + 1, &pth_len);
    if (bret != 1) {
      return 0;
    }

    sizep = pth_len;
    bret = xdr_bytes(xdrs + 1, (char**) &(ea->subdir), &sizep, sizep);
    if (bret != 1) {
      return 0;
    }

    pth_len = strlen(ea->rel_fn);

    bret = xdr_u_long(xdrs + 1, &pth_len);
    if (bret != 1) {
      return 0;
    }
    
    sizep = pth_len;
    bret = xdr_bytes(xdrs + 1, (char**) &(ea->rel_fn), &sizep, sizep);
    if (bret != 1) {
      return 0;
    }
    
  }
  
  xdr_len = xdr_getpos(xdrs + 1);

  xdr_destroy(xdrs + 1);
     
  return xdr_len;
  
}

int tcp_send(int s, FillXDR fill_xdr, void *arg) {

  char *buf;

  XDR xdrs[2];

  unsigned int xdr_len;

  printf("[NETWORK] Allocate temporary buffer of size %lu.\n", xdr_memsize);
  
  buf = malloc(xdr_memsize);
  if (buf == NULL) {
    perror("malloc");
    return -1;
  }

  xdrmem_create(xdrs + 1, buf, xdr_memsize, XDR_ENCODE);

  if (fill_xdr != NULL) {

    ssize_t bytes_written;

    printf("%s: Create XDR payload.\n", __FUNCTION__);
    
    xdr_len = fill_xdr(xdrs, buf, xdr_memsize, arg);

    printf("%s: Send XDR payload with size %u.\n", __FUNCTION__, xdr_len);
    
    {
      uint32_t bytes_sz;
      
      bytes_sz = xdr_len;
      
      bytes_written = write(s, &bytes_sz, sizeof(bytes_sz));
      if (bytes_written != sizeof(bytes_sz)) {
	perror("write");
	return -1;
      }
    }
    
    {
      bytes_written = write(s, buf, xdr_len);
      if (bytes_written != xdr_len) {
	perror("write");
	return -1;
      }
    }

  }
  
  free(buf);

  return 0;
  
}

int connect_tcp(char *remote_hostname, char *remote_port, long int cmd_id, uint64_t *node_id, sendset *ss) {

  struct protoent *pent;

  struct sockaddr_in dest_addr;

  socklen_t addrlen;

  FillXDR fill_xdr;
  
  int retval;
  
  int s;
  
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

  printf("[NETWORK] Lookup hostname.\n");

  retval = fill_address(remote_hostname, remote_port, SOCK_STREAM, &dest_addr);
  if (retval == -1) {
    printf("[NETWORK] Problem looking up address.\n");
    return -1;
  }

  printf("[NETWORK] Connect to %s:%s.\n", remote_hostname, remote_port);
  
  {

    addrlen = sizeof(struct sockaddr_in);
    
    retval = connect(s, (struct sockaddr *) &dest_addr, addrlen);
    if (retval == -1) {
      perror("connect");
      return -1;
    }

  }

  printf("[NETWORK] Read connection banner.\n");
  
  {
    ssize_t bytes_read;
    char banner_header[4];
    char *w_ptr;
    size_t remaining_bytes;
    remaining_bytes = sizeof(banner_header);
    w_ptr = banner_header;

    while (remaining_bytes > 0) {
      
      bytes_read = read(s, w_ptr, remaining_bytes);
      if (bytes_read == -1) {
	perror("read");
	return -1;
      }

      if (bytes_read > 0) {
	remaining_bytes -= bytes_read;
	w_ptr += bytes_read;
      }
	
    }
      
  }

  printf("[NETWORK] Generate and send XDR payload.\n");
  
  switch (cmd_id) {

  case ASSIGN:

    fill_xdr = xdr_assign;
    
    if (node_id == NULL) {
      printf("[NETWORK] Bad Node ID parameter.\n");
      return -1;
    }
    
    retval = tcp_send(s, fill_xdr, node_id);
    if (retval == -1) {
      printf("[NETWORK] Problem with TCP Send.\n");
      return -1;
    }

    break;

  case SEND:

    fill_xdr = xdr_send;
    
    if (ss == NULL) {
      printf("[NETWORK] Bad parameter for SEND.\n");
      return -1;
    }
    
    {

      FILE *fp;

      char *cache_fn;

      cache_fn = combine_filename(ss);
      if (cache_fn == NULL) {
	printf("[NETWORK] Error opening cache file.\n");
	return -1;
      }
      
      fp = fopen(cache_fn, "r");
      if (fp == NULL) {
	perror("fopen");
	return -1;
      }

      free(cache_fn);

      {

	send_arg sa;

	sa.node_id = ss->node_id;
	sa.fp = fp;
	sa.subdir = ss->subdir;
	sa.rel_fn = ss->rel_fn;
	
	retval = tcp_send(s, fill_xdr, &sa);
	if (retval == -1) {
	  printf("[NETWORK] Problem with TCP Send.\n");
	  return -1;
	}

      }
      
      retval = fclose(fp);
      if (retval == -1) {
	perror("fclose");
	return -1;
      }

    }
    
    break;

  case EXEC:

    fill_xdr = xdr_exec;
    
    if (ss == NULL) {
      printf("[NETWORK] Bad parameter for EXEC.\n");
      return -1;
    }
    
    {

      char *cache_fn;

      cache_fn = combine_filename(ss);
      if (cache_fn == NULL) {
	printf("[NETWORK] Error opening cache file.\n");
	return -1;
      }
      
      free(cache_fn);

      {

	exec_arg ea;

	ea.node_id = ss->node_id;
	ea.subdir = ss->subdir;
	ea.rel_fn = ss->rel_fn;
	
	retval = tcp_send(s, fill_xdr, &ea);
	if (retval == -1) {
	  printf("[NETWORK] Problem with TCP Send.\n");
	  return -1;
	}

      }

    }
    
    break;
    
  }

  printf("[NETWORK] Close client socket %d.\n", s);
  
  retval = close(s);
  if (retval == -1) {
    perror("close");
    return -1;
  }

  printf("[NETWORK] %s done.\n", __FUNCTION__);
  
  return 0;
  
}

long int cmd_fromstr(char *cmd_str) {

  long int num_items;

  size_t len;
  
  num_items = sizeof(client_items) / sizeof(str_item);

  len = strlen(cmd_str);

  {
    long int item_idx;
    for (item_idx = 0; item_idx < num_items; item_idx++) {
      if (!strncmp(client_items[item_idx].str, cmd_str, len)) {
	return client_items[item_idx].cmd_id;
      }
    }
  }
     
  return 0;
  
}


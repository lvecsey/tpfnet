
#include <stdio.h>

#include <stdint.h>

#include <rpc/xdr.h>

#include <string.h>

#include "sendset.h"

#include "client.h"

#include "process_cmd.h"

#include "str_nocr.h"

int process_xdrdata(char *cache_dir, uint64_t *node_id, void *buf, size_t len, int (*script_callback)(char *script_cmd, void *arg), void *script_arg) {

  XDR xdrs[2];
  
  long int cmd_id;

  bool_t bret;

  int retval;

  printf("%s: XDR Decoding.\n", __FUNCTION__);
  
  xdrmem_create(xdrs + 0, buf, len, XDR_DECODE);
  
  bret = xdr_long(xdrs + 0, &cmd_id); 
  if (bret != 1) {
    return 0;
  }

  printf("%s: Have Command ID %ld\n", __FUNCTION__, cmd_id);
  
  switch(cmd_id) {
  case ASSIGN:

    if (node_id == NULL) {
      break;
    }
    
    {
      unsigned int sizep;
      sizep = sizeof(uint64_t);
      bret = xdr_bytes(xdrs + 0, (char**) &node_id, &sizep, sizep);
      if (bret != 1) {
	return 0;
      }
    }
    
    break;

  case SEND:

    {

      send_arg sa;
      
      unsigned long filesize;
      
      char *data;
      
      {

	unsigned int sizep;

	unsigned long pth_len;

	{

	  uint64_t *dst_nodeid;

	  dst_nodeid = &(sa.node_id);
	  
	  sizep = sizeof(uint64_t);
	  bret = xdr_bytes(xdrs + 0, (char**) &(dst_nodeid), &sizep, sizep);
	  if (bret != 1) {
	    printf("[XDR] Fail.\n");
	    return 0;
	  }

	}
	  
	bret = xdr_u_long(xdrs + 0, &pth_len);
	if (bret != 1) {
	    printf("[XDR] Fail.\n");
	    return 0;
	}
	
	sa.subdir = malloc(pth_len+1);
	if (sa.subdir == NULL) {
	  perror("malloc");
	  return -1;
	}
	
	memset(sa.subdir, 0, pth_len+1);
	
	sizep = pth_len;
	bret = xdr_bytes(xdrs + 0, (char**) &(sa.subdir), &sizep, sizep);
	if (bret != 1) {
	    printf("[XDR] Fail.\n");
	    return -1;
	}

	bret = xdr_u_long(xdrs + 0, &pth_len);
	if (bret != 1) {
	    printf("[XDR] Fail.\n");
	    return -1;
	}

	sa.rel_fn = malloc(pth_len+1);
	if (sa.rel_fn == NULL) {
	  perror("malloc");
	  return -1;
	}

	memset(sa.rel_fn, 0, pth_len+1);
	
	sizep = pth_len;
	bret = xdr_bytes(xdrs + 0, (char**) &(sa.rel_fn), &sizep, sizep);
	if (bret != 1) {
	    printf("[XDR] Fail.\n");
	    return -1;
	}

	
      }

      printf("[NETWORK] Request is for %s %s\n", sa.subdir, sa.rel_fn);
      
      bret = xdr_u_long(xdrs + 0, &filesize);
      if (bret != 1) {
	return 0;
      }

      printf("[NETWORK] Retrieving data of size %lu\n", filesize);
      
      data = malloc(filesize);
      if (data == NULL) {
	perror("malloc");
	return -1;
      }
      
      {
	unsigned int sizep;
	sizep = filesize;
	bret = xdr_bytes(xdrs + 0, &data, &sizep, sizep);
	if (bret != 1) {
	  printf("[CACHE] XDR failure decoding bytes.\n");
	  return 0;
	}
      }

      printf("[NETWORK] Received payload.\n");

      if (sa.node_id != *node_id) {
	printf("[FILTER] Ignoring target Node ID %lu\n", sa.node_id);
	free(data);
	break;
      }
      
      {

	FILE *fp;

	char *cache_fn;

	{
	
	  sendset ss;

	  ss.node_id = sa.node_id;
	  ss.cache_dir = cache_dir;
	  ss.subdir = sa.subdir;
	  ss.rel_fn = sa.rel_fn;
	  
	  cache_fn = combine_filename(&ss);
	  if (cache_fn == NULL) {
	    printf("[CACHE] Error with cache filename.\n");
	    return -1;
	  }

	}
	  
	printf("[CACHE] Writing to file %s.\n", cache_fn);
	
	fp = fopen(cache_fn, "w");
	if (fp == NULL) {
	  perror("fopen");
	  return -1;
	}

	{
	  size_t bwrite;
	  bwrite = fwrite(data, 1, filesize, fp);
	  if (bwrite != filesize) {
	    perror("fwrite");
	    return -1;
	  }
	}
    
	free(data);
      
	retval = fclose(fp);
	if (retval == -1) {
	  printf("[CACHE] Error closing file pointer.\n");
	  return -1;
	}

	printf("[CACHE] Wrote file %s with %lu bytes.\n", cache_fn, filesize);

      }
      
    }
      
    break;

  case EXEC:

    {

      exec_arg ea;
            
      {

	unsigned int sizep;

	unsigned long pth_len;

	{

	  uint64_t *dst_nodeid;

	  dst_nodeid = &(ea.node_id);
	  
	  sizep = sizeof(uint64_t);
	  bret = xdr_bytes(xdrs + 0, (char**) &(dst_nodeid), &sizep, sizep);
	  if (bret != 1) {
	    printf("[XDR] Fail.\n");
	    return 0;
	  }

	}
	  
	bret = xdr_u_long(xdrs + 0, &pth_len);
	if (bret != 1) {
	    printf("[XDR] Fail.\n");
	    return 0;
	}
	
	ea.subdir = malloc(pth_len+1);
	if (ea.subdir == NULL) {
	  perror("malloc");
	  return -1;
	}
	
	memset(ea.subdir, 0, pth_len+1);
	
	sizep = pth_len;
	bret = xdr_bytes(xdrs + 0, (char**) &(ea.subdir), &sizep, sizep);
	if (bret != 1) {
	    printf("[XDR] Fail.\n");
	    return -1;
	}

	bret = xdr_u_long(xdrs + 0, &pth_len);
	if (bret != 1) {
	    printf("[XDR] Fail.\n");
	    return -1;
	}

	ea.rel_fn = malloc(pth_len+1);
	if (ea.rel_fn == NULL) {
	  perror("malloc");
	  return -1;
	}

	memset(ea.rel_fn, 0, pth_len+1);
	
	sizep = pth_len;
	bret = xdr_bytes(xdrs + 0, (char**) &(ea.rel_fn), &sizep, sizep);
	if (bret != 1) {
	    printf("[XDR] Fail.\n");
	    return -1;
	}

	
      }

      printf("[NETWORK] Request is for %s %s\n", ea.subdir, ea.rel_fn);
      
      if (ea.node_id != *node_id) {
	printf("[FILTER] Ignoring target Node ID %lu\n", ea.node_id);
	break;
      }
      
      {

	FILE *fp;

	char *cache_fn;

	{
	
	  sendset ss;

	  ss.node_id = ea.node_id;
	  ss.cache_dir = cache_dir;
	  ss.subdir = ea.subdir;
	  ss.rel_fn = ea.rel_fn;
	  
	  cache_fn = combine_filename(&ss);
	  if (cache_fn == NULL) {
	    printf("[CACHE] Error with cache filename.\n");
	    return -1;
	  }

	}
	  
	printf("[CACHE] Opening script file %s.\n", cache_fn);
	
	fp = fopen(cache_fn, "r");
	if (fp == NULL) {
	  perror("fopen");
	  return -1;
	}

	if (script_callback != NULL) {

	  char *line;
	  size_t len;
	  ssize_t nread;
	   
	  char *script_cmd;

	  script_cmd = malloc(4096);
	  if (script_cmd == NULL) {
	    perror("malloc");
	    return -1;
	  }
	  
	  line = NULL;
	  len = 0;
	
	  while ((nread = getline(&line,&len,fp)) != -1) {
	    
	    memset(script_cmd, 0, (nread+1) % 4096);
	    str_nocr(script_cmd, nread, line, "\r\n");
	    
	    printf("%s\n", script_cmd);
	    
	    retval = script_callback(script_cmd, script_arg);
	    if (retval == -1) {
	      printf("[SCRIPT] Failure on command.\n");
	      return -1;
	    }
	    
	  }

	  free(script_cmd);
	  
	}
	  
	retval = fclose(fp);
	if (retval == -1) {
	  printf("[CACHE] Error closing file pointer.\n");
	  return -1;
	}

	printf("[CACHE] Finished processing file %s.\n", cache_fn);

      }
      
    }
      
    break;
    
  default:
    printf("[PROCESS] Command unrecognized.\n");
    return -1;
    
  }

  xdr_destroy(xdrs + 0);

  return 0;
  
}

#ifndef TRANSACTIONS_H
#define TRANSACTIONS_H

typedef struct {

  unsigned int pos_count;
  
  uint32_t bytes_sz;
  
  void *xdr_buf, *xdr_wptr;
  
} transaction;

#endif

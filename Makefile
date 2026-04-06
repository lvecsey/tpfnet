
CC=gcc

LDFLAGS=-L./

CFLAGS=-O3 -Wall -g -pg $(INCLUDES)

INCLUDES=-I/usr/include/tirpc

PROGRAM=tpfnet

all : $(PROGRAM)

libtpfnet.a : hostname_util.o nonblock.o client.o nodelist_csv.o kw_util.o fill_sendset.o clear_sendset.o sendset.o netaddress.o str_nocr.o process_cmd.o script.o
	@ar rcs $@ $^

$(PROGRAM) : OBJS=tpfnet.o

$(PROGRAM) : LIBS=-ltpfnet -ltirpc

$(PROGRAM) : libtpfnet.a tpfnet.o
	$(CC) $(OBJS) $(LDFLAGS) $(LIBS) -o $@

clean :
	-rm $(PROGRAM) *.a *.o

backup.tar.bz2 :
	@tar cf - *.c *.h Makefile README.md | bzip2 -9 > $@.tmp
	mv $@.tmp $@

#ifndef NONBLOCK_H
#define NONBLOCK_H

enum { NB_DISABLE, NB_ENABLE };

int setNonblocking(int fd);

#endif

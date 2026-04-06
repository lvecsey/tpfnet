
#define STDIN_FILENO 0

#include "nonblock.h"

#ifdef WIN32
#include <windows.h>
#endif

#ifndef WIN32
#include <sys/ioctl.h>
#endif

#include <unistd.h>
#include <fcntl.h>

#ifdef WIN32
int setNonblocking(int fd) {

  int retval;
  
  unsigned long val = 1;
  
  retval = ioctlsocket(fd, FIONBIO, &val);

  return retval;
  
}
#else
int setNonblocking(int fd) {

  int flags;

  if (-1 == (flags = fcntl(fd, F_GETFL, 0)))
    flags = 0;
  return fcntl(fd, F_SETFL, flags | O_NONBLOCK);

    /*
    flags = 1;
    return ioctl(fd, FIOBIO, &flags);
    */

}
#endif

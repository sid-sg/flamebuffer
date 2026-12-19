#define _POSIX_C_SOURCE 200112L

#include "shm.h"

#include <errno.h>
#include <fcntl.h>
#include <sys/mman.h>
#include <time.h>
#include <unistd.h>

static void randname(char *buf) {
  struct timespec ts;
  clock_gettime(CLOCK_REALTIME, &ts);
  long r = ts.tv_nsec;

  // replace the 6 X's with random letters between A-P or a-p
  for (int i = 0; i < 6; i++) {
    // N & (2^n - 1) is equivalent to N % 2^n for N>=0
    int position = r & 0b01111; // r&15 acts like r%16, since r>=0

    // N & (2^n) is equivalent to 0 if bit n = 0,
    // or equivalent to 2^n if bit n = 1
    int lowercase = r & 0b10000; // r&16 is either 0 or 16

    buf[i] = (char)('A' + position + lowercase * 2);
    r >>= 5;
  }
}

static int create_shm_file(void) {
  int retries = 100;

  do {
    char name[] = "/wl-shm-XXXXXX";
    randname(name + sizeof(name) - 7);
    --retries;

    int fd = shm_open(name, O_RDWR | O_CREAT | O_EXCL, 0600);
    if (fd >= 0) {
      // remove the name of shared mem (not closing it) to prevent mem leaks
      shm_unlink(name);
      return fd;
    }
  } while (retries > 0 && errno == EEXIST);

  return -1;
}

int allocate_shm_file(size_t size) {
  int fd = create_shm_file();
  if (fd < 0) {
    return -1;
  }

  // set size of shared memory
  int ret;
  do {
    ret = ftruncate(fd, (off_t)size);
  } while (ret < 0 && errno == EINTR);

  if (ret < 0) {
    close(fd);
    return -1;
  }

  return fd;
}

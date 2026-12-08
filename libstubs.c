#include <sys/time.h>
#include <sys/stat.h>
#include <sys/fcntl.h>
#include <sys/unistd.h>
#include <errno.h>
#include <string.h>
#include <sys/times.h>

int gettimeofday (struct timeval * restrict tp,  void * restrict tzvp)
{
  if (tp)
    {
      struct stat buf;
      char TMPFILE[] = "/tmp/ttimeXXXXXX";
      int fd;

      if ((fd = mkstemp(TMPFILE)) != -1) {
        if (fstat(fd, &buf))
          return -1;
        fclose(fd);
        unlink(TMPFILE);
      }
      tp->tv_sec = buf.st_ctim.tv_sec;
      tp->tv_usec = buf.st_ctim.tv_nsec / 1000;
    }

  if (tzvp)
    {
      memset(tzvp, 0x0, sizeof(struct timezone));
    }

  return 0;
}

clock_t times(struct tms *buf)
{
  return 0;
}

int ffsl(long n)
{
  for (int i = 0; i < sizeof(long); i++)
    if ((n & (1 << i)) == 1)
      return i + 1;
  return 0;
}

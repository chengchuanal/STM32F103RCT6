/* Minimal syscalls stubs for bare-metal + nano.specs */
#include <sys/stat.h>
#include <stdlib.h>
#include <errno.h>

/* Avoid warning from unused _impure_ptr */
void *_sbrk_r(struct _reent *r, ptrdiff_t incr)
{
  (void)r;
  (void)incr;
  errno = ENOMEM;
  return (void *)-1;
}

int _close(int file) { (void)file; return -1; }
int _fstat(int file, struct stat *st) { (void)file; st->st_mode = S_IFCHR; return 0; }
int _isatty(int file) { (void)file; return 1; }
int _lseek(int file, int ptr, int dir) { (void)file; (void)ptr; (void)dir; return 0; }
int _read(int file, char *ptr, int len) { (void)file; (void)ptr; (void)len; return 0; }
int _write(int file, char *ptr, int len) { (void)file; (void)ptr; (void)len; return len; }
void _exit(int status) { (void)status; while (1) { } }

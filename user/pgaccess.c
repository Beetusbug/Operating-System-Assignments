#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"

int
main(int argc, char *argv[])
{
  int npages = 32;
  char *a = sbrk(npages * 4096);

  // Access only even-numbered pages
  for (int i = 0; i < npages; i += 2)
    a[i * 4096] = 1;

  unsigned int mask = 0;
  pgaccess(a, npages, &mask);

  for (int i = 0; i < npages; i++) {
    int accessed = (mask >> i) & 1;
    printf("Page %d, accessed: %d\n", i, accessed);
  }

  exit(0);
}
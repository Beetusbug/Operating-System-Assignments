#include "kernel/types.h"
#include "user/user.h"

int main(void) {
    int pid = getpid();
    int num = getfilenum(pid);

    printf("Process %d has %d open files\n", pid, num);

    exit (0);
}
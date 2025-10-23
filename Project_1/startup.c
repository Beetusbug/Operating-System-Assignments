#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s program [args..]\n", argv[0]);
        return 1;
    }
    if (execv(argv[1], argv + 1) == -1) {
        perror("Failed to start program");
        return 1;
    }
    return 0;
}
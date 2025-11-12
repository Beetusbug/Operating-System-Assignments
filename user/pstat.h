#ifndef _PSTAT_H_
#define _PSTAT_H_
#define NPROC 64

struct pstat {
    int inused[NPROC];
    int pid[NPROC];
    int runtime[NPROC];
    int ticks[NPROC];
    int pass[NPROC];
    int stride[NPROC];
    int passTotal;
};
#endif 
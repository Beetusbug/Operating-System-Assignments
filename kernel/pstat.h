#ifndef _PSTAT_H_
#define _PSTAT_H_

#include "param.h"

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
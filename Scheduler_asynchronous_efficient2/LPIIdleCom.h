#ifndef LPIIDLECOM_H_INCLUDDED
#define LPIIDLECOM_H_INCLUDDED

#include "common.h"

vector<Timeslot> scheduleUntilLPI2(vector<Chunk> *readychunks,bool *running, bool *idle,int *advance,long *releasetimes, Task* tasks, int *apis, long *mytlast,long slow_tlast,int core, long *t,long *next_t,bool EDF,long *tfin);

vector<Timeslot>* schedulerLPIIdleCom(Job *jobs,Task *tasks,int* apis,int schedulejobnum, bool EDF);

#endif
#ifndef DELAYWCET_H_INCLUDDED
#define DELAYWCET_H_INCLUDDED

#include "common.h"

vector<Timeslot> scheduleUntilWCET(vector<Chunk> *readychunks,Task *tasks,bool *running,int *advance,long *idle_until,int core, long t,long end_t);

vector<Timeslot>* schedulerDelayWCET(Job *jobs, Task *tasks, int schedulejobnum);

#endif
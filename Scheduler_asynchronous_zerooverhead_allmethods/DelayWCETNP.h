#ifndef DELAYWCETNP_H_INCLUDDED
#define DELAYWCETNP_H_INCLUDDED

#include "common.h"
#include "releaseNP_common.h"

vector<Timeslot>* schedulerDelayWCETNP(Job *jobs, Task *tasks, int schedulejobnum,int schedulingoverhead=0,vector<int> *insersionoverhead=NULL);

vector<Timeslot> scheduleUntilWCETNP(vector<Job> *readyjobs,Task *tasks,bool *running,int *advance,long *idle_until,int core, long t,long end_t,int schedulingoverhead);

#endif
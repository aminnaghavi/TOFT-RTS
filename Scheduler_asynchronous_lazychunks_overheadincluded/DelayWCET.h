#ifndef DELAYWCET_H_INCLUDDED
#define DELAYWCET_H_INCLUDDED

#include "common.h"
#include "release_common.h"

vector<Timeslot> scheduleUntilWCET(ExeQueue *exequeue,JobQueue *readyjobs,Task *tasks,bool *running,int *advance,long *idle_until,int core, long *t,long end_t,int schedulingoverhead=0,vector<Overhead> *schedulingO=NULL);

vector<Timeslot>* schedulerDelayWCET(Job *jobs, Task *tasks, int schedulejobnum,int schedulingoverhead=0,vector<int> *insersionoverhead=NULL,vector<Overhead> *schedulingO=NULL, vector<Overhead> *agreementO=NULL);

void releaseJobDelayWCET(ExeQueue *exequeue,JobQueue *readyjobs,int *advance,bool *running,Job *job,long *t,int max_insertion_overhead=0,vector<int> *insersionoverhead=NULL, vector<Overhead> *agreementO=NULL);

#endif
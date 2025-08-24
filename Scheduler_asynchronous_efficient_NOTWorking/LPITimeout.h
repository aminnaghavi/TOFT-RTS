#ifndef LPITIMEOUT_H_INCLUDDED
#define LPITIMEOUT_H_INCLUDDED

#include "common.h"

vector<Timeslot> scheduleUntilLPITimeout(vector<Chunk> *readychunks,bool *running,int *advance, int prev_max_prog,long *releasetimes, Task* tasks, int *apis, long *mytlast,long slow_tlast,int core, long t,long end_t,bool EDF,long *tfin,int advance_prefix, Packet *packet);

void NormalizeBySlowCoreTimeout(vector<Chunk> *readychunks, int*advances,bool *running, long* tlasts,int *advance_prefix, int *prev_max_prog, long *slow_tlast,long *tfin, Packet *packet);

vector<Timeslot>* schedulerLPITimeout(Job *jobs,Task *tasks,int* apis,int schedulejobnum,int timeout,bool EDF);

void releaseJobLPITimeout(vector<Chunk> *readychunks, long* releasetimes, Task *tasks, int* apis,int *prev_max_prog ,long slow_tlast, long t,Job job,bool EDF,int* advances,bool *running);

int findInsersionPointLPITimeout(vector<Chunk> *readychunks, long* releasetimes, Task *tasks, int* apis,int *prev_max_prog, long slow_tlast , long t,Job job,bool EDF,int*advances=NULL,bool* running=NULL);

void filterByWCP(vector<Chunk> *readychunks, int*advances,bool *running,long *tlast ,long *tfin,long event_t);

#endif

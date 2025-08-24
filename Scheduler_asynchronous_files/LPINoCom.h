#ifndef LPINOCOM_H_INCLUDDED
#define LPINOCOM_H_INCLUDDED

#include "common.h"

int findLastAllowedProgress(vector<Chunk> *readychunks, long* releasetimes, Task *tasks, int* apis, long slow_tlast , long t,bool EDF);

int findInsersionPointLPINoCom(vector<Chunk> *readychunks, long* releasetimes, Task *tasks, int* apis,int *prev_max_prog, long slow_tlast , long t,Job job,bool EDF,int*advances=NULL,bool* running=NULL);


void releaseJobLPINoCom(vector<Chunk> *readychunks, long* releasetimes, Task *tasks, int* apis,int *prev_max_prog ,long *slow_tlast, long t,Job job,bool EDF,int*advances=NULL,bool *running=NULL);


void NormalizeByWCP(vector<Chunk> *readychunks, int*advances,bool *running, long* tlasts, int *advance_prefix, int *prev_max_prog, long *slow_tlast,long *tfin,long event_t);

vector<Timeslot>* schedulerLPINoCom(Job *jobs,Task *tasks,int* apis,int schedulejobnum,bool EDF);

#endif
#ifndef WANG_H_INCLUDDED
#define WANG_H_INCLUDDED

#include "common.h"

int findAverageProgress(int *advances,bool *running);

int findInsersionPointWang(vector<Chunk> *readychunks, int*advances, bool *running, Job job);

void releaseJobWang(vector<Chunk> *readychunks,int *advances,bool* running,Job job,Task *tasks);

vector<Timeslot>* schedulerWang(Job *jobs, Task *tasks, int schedulejobnum,int timeout=0);

#endif
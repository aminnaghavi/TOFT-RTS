#ifndef WANG_H_INCLUDDED
#define WANG_H_INCLUDDED

#include "common.h"

int findAverageProgress(int *advances,bool *running);

int findInsersionPointWang(vector<ChunkData> *readychunks, int*advances, bool *running, Job *job);

int releaseJobWang(vector<ChunkData> *readychunks,int *advances,bool* running,Job *job);

void rollbackWang(vector<ChunkData> *readychunks,int *advances,bool* running,Job *job,Task *tasks, int min_inspoint);

vector<Timeslot>* schedulerWang(Job *jobs, Task *tasks, int schedulejobnum,int timeout);

#endif
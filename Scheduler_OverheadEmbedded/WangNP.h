#ifndef WANGNP_H_INCLUDDED
#define WANGNP_H_INCLUDDED

#include "common.h"

vector<Timeslot>* schedulerWangNP(Job *jobs,Task *tasks, int schedulejobnum);

int findInsersionPointWangNP(vector<Job> *readyjobs, int*advances, bool *running, Job *job);

void releaseJobWangNP(vector<Job> *readyjobs,int *advances,bool* running,Job *job,Task *tasks);

#endif
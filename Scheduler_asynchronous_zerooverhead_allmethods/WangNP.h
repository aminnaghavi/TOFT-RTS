#ifndef WANGNP_H_INCLUDDED
#define WANGNP_H_INCLUDDED

#include "common.h"

vector<Timeslot>* schedulerWangNP(Job *jobs,Task *tasks, int schedulejobnum, int timeout=0);

int findInsersionPointWangNP(vector<Job> *readyjobs, int*advances, bool *running, Job *job);

int releaseJobWangNP(vector<Job> *readyjobs,int *advances,bool* running,Job *job);

void rollbackWangNP(vector<Job> *readyjobs,int *advances,bool* running,Task *tasks, int min_inspoint);

#endif
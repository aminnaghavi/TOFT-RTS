#ifndef RODRIGUESNP_H_INCLUDDED
#define RODRIGUESNP_H_INCLUDDED

#include "common.h"
#include "releaseNP_common.h"

vector<Timeslot>* schedulerRodriguezNP(Job *jobs, Task *tasks, int schedulejobnum, int timeout=0);

int findInsersionPointRodriguezNP(vector<Job> *readyjobs, int*advances, bool *running, Job *job);

int releaseJobRodriguezNP(vector<Job> *readyjobs,int *advances,bool* running,Job *job);

vector<Timeslot> scheduleUntilRodriguezNP(vector<Job> *readyjobs,bool *running,int *advance,int core, long t,long end_t,Packet *packet=NULL);

#endif
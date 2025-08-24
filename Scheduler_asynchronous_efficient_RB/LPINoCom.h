#ifndef LPINOCOM_H_INCLUDDED
#define LPINOCOM_H_INCLUDDED

#include "common.h"

vector<int> getImminentTasks(long t_fin, Task* tasks, long *releasetimes, long t);

tuple<int,int> findLastAllowedProgress(ChunkBuffer *readychunks, JobQueue *readyjobs, long* releasetimes, Task *tasks, int* apis, long tfin , long t,int prev_max_prog,long* tfin_prev_max, bool EDF ,int advances=0,bool running=false,vector<Overhead> *agreementO=NULL);

int findInsersionPointLPINoCom(ChunkBuffer *readychunks, JobQueue *readyjobs, long* releasetimes, Task *tasks, int* apis,int *prev_max_prog, long *tfin , long t,Job job,bool EDF,int*advances=NULL,bool* running=NULL,vector<Overhead> *agreementO=NULL);


void releaseJobLPINoCom(ChunkBuffer *readychunks, JobQueue *readyjobs, long* releasetimes, Task *tasks, int* apis,int *prev_max_prog,long *tfin_prev_max ,long* tfin, long t,Job job,bool EDF,int*advances=NULL,bool *running=NULL,vector<Overhead> *agreementO=NULL);


void NormalizeByWCP(ChunkBuffer *readychunks, int*advances,bool *running, int *advance_prefix, int *prev_max_prog, long *tfin_prev_max, long *tfin,long event_t);

vector<Timeslot>* schedulerLPINoCom(Job *jobs,Task *tasks,int* apis,int schedulejobnum,bool EDF);

#endif
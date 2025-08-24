#ifndef LPINOCOM_H_INCLUDDED
#define LPINOCOM_H_INCLUDDED

#include "common.h"

vector<int> getImminentTasks(long t_fin, Task* tasks, long *releasetimes, long t);

void findLastAllowedProgress(JobQueue *readyjobs, long* releasetimes, Task *tasks, int* apis, long tfin , long t,long* tfin_prev_max, bool EDF ,int advances=0,bool running=false,vector<Overhead> *agreementO=NULL);

void releaseJobLPINoCom(ExeQueue *exequeue, JobQueue *readyjobs, long* releasetimes, Task *tasks, int* apis,long *tfin_prev_max ,long* tfin, long* t,Job job,bool EDF,int*advances=NULL,bool *running=NULL, int *agreementoverhead=NULL, vector<Overhead> *agreementO=NULL);


void NormalizeByWCP(ExeQueue *exequeue, int*advances,bool *running, int *advance_prefix, long *tfin_prev_max, long *tfin,long event_t);

vector<Timeslot>* schedulerLPINoCom(Job *jobs,Task *tasks,int* apis,int schedulejobnum,bool EDF,int* schedulingoverhead,int *agreementoverhead);

#endif
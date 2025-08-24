#ifndef LPINOCOM_H_INCLUDDED
#define LPINOCOM_H_INCLUDDED

#include "common.h"

vector<int> getImminentTasks(long t_fin, Task* tasks, long *releasetimes, long t);

void findLastAllowedProgress(JobQueue *readyjobs, long* releasetimes, Task *tasks,int* apis, long tfin , long t,long* tfin_prev_max, bool EDF ,int advances,bool running, int max_agreement_overhead=0, vector<Overhead> *agreementO=NULL);

void releaseJobLPINoCom(ExeQueue *exequeue, JobQueue *readyjobs, long* releasetimes, Task *tasks, int* apis,long *tfin_prev_max, long* t,Job *job,bool EDF,int*advances,int* advance_prefix, int max_agreement_overhead=0, int maxChunk=0, vector<int> *agreementoverhead=NULL, vector<Overhead> *agreementO=NULL);


void NormalizeByWCP(ExeQueue *exequeue, int*advances,bool *running, int *advance_prefix, long *tfin_prev_max, int max_agreement_overhead,long event_t);

vector<Timeslot>* schedulerLPINoCom(Job *jobs,Task *tasks,int* apis,int schedulejobnum,bool EDF,vector<int> schedulingoverhead,int *agreementoverhead);

#endif
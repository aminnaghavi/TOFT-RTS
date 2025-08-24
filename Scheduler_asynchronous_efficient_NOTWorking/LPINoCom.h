#ifndef LPINOCOM_H_INCLUDDED
#define LPINOCOM_H_INCLUDDED

#include "common.h"

vector<int> getImminentTasks(long t_fin, Task* tasks, long *releasetimes, long t);

int findLastAllowedProgress(vector<Chunk> *readychunks, long* releasetimes, Task *tasks, int* apis, long tfin , long t,int prev_max_prog,long* tfin_prev_max, bool EDF, vector<int> *imminent ,int advances=0,bool running=false,vector<Overhead> *agreementO=NULL);

int findInsersionPointLPINoCom(vector<Chunk> *readychunks, long* releasetimes, Task *tasks, int* apis,int *prev_max_prog, long *tfin , long t,Job job,bool EDF,int*advances=NULL,bool* running=NULL,vector<Overhead> *agreementO=NULL);


void releaseJobLPINoCom(vector<Chunk> *readychunks, long* releasetimes, Task *tasks, int* apis,int *prev_max_prog,long *tfin_prev_max ,long* tfin, long t,Job job,bool EDF,int*advances=NULL,bool *running=NULL,vector<Overhead> *agreementO=NULL);


void NormalizeByWCP(vector<Chunk> *readychunks, int*advances,bool *running, int *advance_prefix, int *prev_max_prog, long *tfin_prev_max, long *tfin,long event_t);

vector<Timeslot>* schedulerLPINoCom(Job *jobs,Task *tasks,int* apis,int schedulejobnum,bool EDF);

#endif
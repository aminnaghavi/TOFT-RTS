#ifndef LPIASYNCCOM_H_INCLUDDED
#define LPIASYNCCOM_H_INCLUDDED

#include "common.h"

void NormalizeBySlowCoreAsync(vector<Chunk> *readychunks, int*advances,bool *running, long* tlasts,int *advance_prefix, int *prev_max_prog, long *slow_tlast,long *tfin, Packet *packet);

vector<Timeslot>* schedulerLPIAsyncCom(Job *jobs,Task *tasks,int* apis,int schedulejobnum,int timeout,bool EDF,vector<Overhead> *schedulingO=NULL, vector<Overhead> *agreementO=NULL);

#endif
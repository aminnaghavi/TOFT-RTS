#ifndef LPIASYNCCOM_H_INCLUDDED
#define LPIASYNCCOM_H_INCLUDDED

#include "common.h"

void NormalizeBySlowCoreAsync(ExeQueue *exequeue, int*advances,bool *running,int *advance_prefix, long *tfin_prev_max, long *tfin, Packet *packet, long t);

vector<Timeslot>* schedulerLPIAsyncCom(Job *jobs,Task *tasks,int* apis,int schedulejobnum,int timeout,int maxChunk,bool EDF,vector<int> *schedulingoverhead,vector<int> *agreementoverhead,vector<Overhead> *schedulingO=NULL, vector<Overhead> *agreementO=NULL);

#endif
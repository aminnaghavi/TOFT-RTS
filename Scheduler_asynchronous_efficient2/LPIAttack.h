#ifndef LPIATTACK_H_INCLUDDED
#define LPIATTACK_H_INCLUDDED

#include "common.h"

void NormalizeBySlowCoreAttack(vector<Chunk> *readychunkshealthy,vector<Chunk> *readychunksfaulty,int first_healthy,int last_healthy, int*advances,bool *running, long* tlasts,int *advance_prefix, int *prev_max_prog, long *slow_tlast,long *tfin,long event_t);

vector<Timeslot>* schedulerLPIAttack(Job *fjobs,Task *tasks,int* apis,int schedulejobnum,bool EDF);

#endif
#ifndef LPIBlocking_H_INCLUDDED
#define LPIBlocking_H_INCLUDDED

#include "common.h"

vector<Timeslot>* schedulerLPIBlocking(Job *jobs,Task *tasks,int* apis,int schedulejobnum,int timeout,bool EDF);
#endif
#ifndef MININTCOM_H_INCLUDDED
#define MININTCOM_H_INCLUDDED

#include "common.h"

vector<Timeslot>* schedulerLPIMinIntCom(Job *jobs,Task *tasks,int* apis,int schedulejobnum,long minint_com,bool EDF);

#endif
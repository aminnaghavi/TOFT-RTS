#ifndef LPIPERIODICCOM_H_INCLUDDED
#define LPIPERIODICCOM_H_INCLUDDED

#include "common.h"

vector<Timeslot>* schedulerLPIPeriodicCom(Job *jobs,Task *tasks,int* apis,int schedulejobnum,int timeout,int comperiod,bool EDF);

#endif
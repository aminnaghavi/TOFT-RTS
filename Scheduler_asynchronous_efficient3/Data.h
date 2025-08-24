#ifndef DATA_H_INCLUDDED
#define DATA_H_INCLUDDED

#include "common.h"

Task* getTasksFromCSV(string filename,int **apisRM,int **apisEDF);

Job* getJobsFromCSV(string filename,Task* tasks);

void makeEDFPriorities(Job *jobs);

#endif
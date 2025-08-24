#ifndef DATA_H_INCLUDDED
#define DATA_H_INCLUDDED

#include "common.h"

Task* getTasksFromCSV(string filename,int **apisRM,int **apisEDF);

Job* getJobsFromCSV(string filename,Task* tasks);

int* getOverheadFromCSV(string filename,int tasknum);

void makeEDFPriorities(Job *jobs);

int* getOverheadFromCSV(string filename,int tasknum);

#endif
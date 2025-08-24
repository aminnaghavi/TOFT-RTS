#ifndef WORSTCASE_H_INCLUDDED
#define WORSTCASE_H_INCLUDDED

#include "common.h"

void releaseJobWorstCase(vector<ChunkData> *readychunks,int *advance,bool running,Job job);

vector<Timeslot>* schedulerWorstCaseResponeTime(Job *fjobs,Task *tasks, int schedulejobnum);

#endif
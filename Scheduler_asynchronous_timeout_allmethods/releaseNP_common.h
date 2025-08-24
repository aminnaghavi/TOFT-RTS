#ifndef RELEASENPCOMMON_H_INCLUDDED
#define RELEASENPCOMMON_H_INCLUDDED

#include "common.h"

void normalizeQueueNP(vector<Job> *readyjobs, int min_prog);

void normalizeProgressesNP(int *advances, int min_prog,int* prev_max_prog=NULL);

/* Find the progress made by the slowest core */
int findSlowCore(int *advances,bool *running);

/* Find the progress made by the fastest core */
int findFastCore(int *advances,bool *running);

int findAverageProgress(int *advances,bool *running);

#endif
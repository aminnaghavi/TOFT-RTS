#ifndef RELEASECOMMON_H_INCLUDDED
#define RELEASECOMMON_H_INCLUDDED

#include "common.h"

void normalizeQueue(vector<Chunk> *readychunks, int min_prog);
void normalizeProgresses(int *advances, int min_prog,int* prev_max_prog=NULL, int *advance_prefix=NULL);
int findSlowCore(int *advances,bool *running);
int findFastCore(int *advances,bool *running);

#endif
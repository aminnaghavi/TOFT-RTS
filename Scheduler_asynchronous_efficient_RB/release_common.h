#ifndef RELEASECOMMON_H_INCLUDDED
#define RELEASECOMMON_H_INCLUDDED

#include "common.h"

void insertQueue(Chunk *readychunks, int *Qstart, int *Qsize, Job* job, int insersion_point);
void normalizeQueue(Chunk *readychunks, int *Qstart, int *Qend, int min_prog);
void normalizeProgresses(int *advances, int min_prog,int* prev_max_prog=NULL, int *advance_prefix=NULL);
int findSlowCore(int *advances,bool *running);
int findFastCore(int *advances,bool *running);
vector<int> getImminentTasks(long t_fin, Task* tasks, long *releasetimes, long t);
vector<int> sortImminents(vector<int> *imminent,Task *tasks,long *releasetimes,string sortby="Release");

#endif
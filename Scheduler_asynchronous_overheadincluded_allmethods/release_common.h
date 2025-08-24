#ifndef RELEASECOMMON_H_INCLUDDED
#define RELEASECOMMON_H_INCLUDDED

#include "common.h"

void insertQueue(Chunk *readychunks, int *Qstart, int *Qsize, Job* job, int insersion_point);
void normalizeQueue(vector<ChunkData> *readychunks, int min_prog);
// void normalizeProgress(int *advances, int min_prog, int *advance_prefix=NULL, int* prev_max_prog=NULL);
void normalizeProgress(int *advances, int min_prog, int *advance_prefix);
void normalizeProgresses(int *advances, int min_prog,int* prev_max_prog=NULL, int *advance_prefix=NULL);
int findSlowCore(int *advances,bool *running);
int findFastCore(int *advances,bool *running);
int findAverageProgress(int *advances,bool *running);
vector<int> getImminentTasks(long t_fin, Task* tasks, long *releasetimes, long t);
vector<int> sortImminents(vector<int> *imminent,Task *tasks,long *releasetimes,string sortby="Release");
void sortTasks(int* sortedtasks,Task *tasks,long *releasetimes,long t,string sortby="Release");
void collectGarbage(JobNode* garbagehead,int garbagesize);


#endif
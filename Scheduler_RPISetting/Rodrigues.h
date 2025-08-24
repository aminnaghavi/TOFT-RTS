#ifndef RODRIGUES_H_INCLUDDED
#define RODRIGUES_H_INCLUDDED

#include "common.h"
#include "release_common.h"

vector<Timeslot> scheduleUntilRodriguez(vector<ChunkData> *readyChunkDatas,bool *running,int *advance,int core, long t,long end_t,Packet *packet=NULL);


int findInsersionPointRodriguez(vector<ChunkData> *readyChunkDatas, int*advances, bool *running, Job job);


void releaseJobRodriguez(vector<ChunkData> *readyChunkDatas,int *advances,bool* running,Job *job);

vector<Timeslot>* schedulerRodriguez(Job *jobs, Task *tasks, int schedulejobnum, int timeout=0);

#endif
#ifndef AMIN_H_INCLUDDED
#define AMIN_H_INCLUDDED

#include "common.h"

bool isPIFaulty(vector<ChunkData> *readychunks, int advance,long *releasetimes,Task *tasks,int* apis,long slow_tlast,long t, bool EDF);

long checkPIBeforeScheduling(vector<ChunkData> *readychunks, int advance,long *releasetimes,Task *tasks,int* apis,long tlast,long t,bool EDF,long *tfin);

vector<Timeslot> scheduleUntilAmin(vector<ChunkData> *readychunks,bool *running,int *advance,long *releasetimes, Task* tasks, int *apis, long *mytlast,long slow_tlast,int core, long t,long end_t,bool EDF,long *tfin,int lockindex);

int findSlowCoreAmin(int *advances,bool *running,long *tlasts);

int findFastNonFaultyCore(vector<ChunkData> *readychunks, int*advances, bool *running, long* releasetimes, Task *tasks, int* apis, long slow_tlast , long t,bool EDF);

vector<Timeslot>* schedulerLPIAsyncCom(Job *jobs,Task *tasks,int* apis,int schedulejobnum,int timeout, int maxChunk,bool EDF,vector<int> *schedulingoverhead,vector<int> *agreementoverhead,vector<Overhead> *schedulingO, vector<Overhead> *agreementO);

int findInsersionPointAmin(vector<ChunkData> *readychunks, long* releasetimes, Task *tasks, int* apis,int *prev_max_prog, long slow_tlast , long t,Job *job,bool EDF,int*advances=NULL,bool* running=NULL);

void releaseJobAmin(vector<ChunkData> *readychunks, long* releasetimes, Task *tasks, int* apis,int *prev_max_prog ,long *slow_tlast, long t,Job *job,bool EDF,int*advances=NULL,bool *running=NULL);

void NormalizeByWCP(vector<ChunkData> *readychunks, int*advances,bool *running, long* tlasts, int *prev_max_prog, long *slow_tlast,long *tfin,long event_t);

void NormalizeBySlowCore(vector<ChunkData> *readychunks, int*advances,bool *running, long* tlasts, int *prev_max_prog, long *slow_tlast,long *tfin,long event_t);

int getLockIndex(vector<ChunkData> *readychunks,bool running,int advance,long slow_tlast, long end_t, int timeout);

long getQtfin(vector<ChunkData> *readychunks,long slow_tlast);

vector<Timeslot>* schedulerAmin(Job *jobs,Task *tasks,int* apis,int schedulejobnum,int timeout,bool EDF);

#endif
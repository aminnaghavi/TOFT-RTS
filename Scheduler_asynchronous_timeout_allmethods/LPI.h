#ifndef LPI_H_INCLUDDED
#define LPI_H_INCLUDDED

#include "common.h"
#include "release_common.h"

long getWCP(Chunk *readychunks, int advance, long slow_tlast);

int findSlowCoreLPI(int *advances,bool *running,long *tlasts);

void NormalizeBySlowCore(ChunkBuffer *readychunks, int*advances,bool *running, long* tlasts,int *advance_prefix, int *prev_max_prog, long *slow_tlast,long *tfin,long event_t);

int findInsersionPointLPI(ChunkBuffer *readychunks, JobQueue *readyjobs, long* releasetimes, Task *tasks, int* apis, long slow_tlast , long t,Job job,bool EDF,int*advances,bool* running);

void releaseJobLPI(ExeQueue *exequeue, JobQueue *readyjobs, long* releasetimes, Task *tasks, int* apis, long* tfin_prev_max, long *t,Job *job,bool EDF, int* advance_prefix, int *advances, bool *runnings, int core, int max_agreement_overhead, int maxChunk, vector<int> *agreementoverhead, vector<Overhead> *agreementO);

int findFastNonFaultyCore(ChunkBuffer *readychunks, JobQueue *readyjobs, int*advances, bool *running, long* releasetimes, Task *tasks, int* apis, long slow_tlast , long t,bool EDF);

vector<Timeslot>* schedulerLPI(Job *jobs,Task *tasks,int* apis,int schedulejobnum,int timeout,int maxChunk,bool EDF,vector<int> *schedulingoverhead,vector<int> *agreementoverhead,vector<Overhead> *schedulingO=NULL, vector<Overhead> *agreementO=NULL);

long checkPIBeforeScheduling(ExeQueue *exequeue, JobQueue *readyjobs, int advance, long *min_tr, int *prev_tid, long *releasetimes,Task *tasks,int* apis,long t,bool EDF, long *tfin_prev_max, int scheduling_cal_threashold , int max_agreement_overhead=0,int maxChunk=0, Overhead *overhead=NULL);

vector<Timeslot> scheduleUntilLPI(ExeQueue *exequeue, JobQueue *readyjobs, bool *running,int *advance,long *releasetimes, Task* tasks, int *apis, long *mytlast,int core, long *t,long end_t,bool EDF, long *tfin_prev_max, int lockindex, int scheduling_cal_threashold, int max_agreement_overhead, vector<int> *schedulingoverhead,int maxChunk=0, vector<Overhead> *schedulingO=NULL);

bool isPIFaulty(ExeQueue *exequeue, JobQueue *readyjobs, int prefix, int max_prog, long* releasetimes, Task *tasks, int* apis, long t, long* tfin_prev_max, bool EDF, int maxChunk, int max_agreement_overhead, Overhead *overhead);
#endif
#ifndef LPI_H_INCLUDDED
#define LPI_H_INCLUDDED

#include "common.h"
#include "release_common.h"

long getWCP(ChunkBuffer *readychunks, int advance, long slow_tlast);

int findSlowCoreLPI(int *advances,bool *running,long *tlasts);

void NormalizeBySlowCore(ChunkBuffer *readychunks, int*advances,bool *running, long* tlasts,int *advance_prefix, int *prev_max_prog, long *slow_tlast,long *tfin,long event_t);

int findInsersionPointLPI(ChunkBuffer *readychunks, JobQueue *readyjobs, long* releasetimes, Task *tasks, int* apis, long slow_tlast , long t,Job job,bool EDF,int*advances,bool* running);

void releaseJobLPI(ChunkBuffer *readychunks, JobQueue *readyjobs, long* releasetimes, Task *tasks, int* apis,int *prev_max_prog ,long slow_tlast, long t,Job job,bool EDF,int* advances,bool *running);

int findFastNonFaultyCore(ChunkBuffer *readychunks, JobQueue *readyjobs, int*advances, bool *running, long* releasetimes, Task *tasks, int* apis, long slow_tlast , long t,bool EDF);

vector<Timeslot>* schedulerLPI(Job *jobs,Task *tasks, int* apis, int schedulejobnum, bool EDF, int scheduling_cal_threashold, int schedulingoverhead=0,int agreementoverhead=0);

long checkPIBeforeScheduling(ExeQueue *exequeue, ChunkBuffer *chunksbuffer, JobQueue *readyjobs, int advance, long *min_tr, int *prev_tid, long *releasetimes,Task *tasks,int* apis,long t,bool EDF, long *tfin_prev_max, int scheduling_cal_threashold, int max_agreement_overhead=0, Overhead *overhead=NULL);

vector<Timeslot> scheduleUntilLPI(ExeQueue *exequeue, ChunkBuffer *chunksbuffer, JobQueue *readyjobs, bool *running,int *advance,long *releasetimes, Task* tasks, int *apis, long *mytlast,int core, long *t,long end_t,bool EDF, long *tfin_prev_max, int scheduling_cal_threashold, int max_agreement_overhead, vector<int> *schedulingoverhead, vector<Overhead> *schedulingO=NULL);

bool isPIFaulty(ChunkBuffer *readychunks, JobQueue *readyjobs, int advance,long *releasetimes,Task *tasks,int* apis,long slow_tlast,long t, bool EDF);
#endif
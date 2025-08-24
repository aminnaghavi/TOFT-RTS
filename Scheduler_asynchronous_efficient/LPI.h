#ifndef LPI_H_INCLUDDED
#define LPI_H_INCLUDDED

#include "common.h"
#include "release_common.h"

long getWCP(vector<Chunk> *readychunks, int advance, long slow_tlast);

int findSlowCoreLPI(int *advances,bool *running,long *tlasts);

void NormalizeBySlowCore(vector<Chunk> *readychunks, int*advances,bool *running, long* tlasts,int *advance_prefix, int *prev_max_prog, long *slow_tlast,long *tfin,long event_t);

int findInsersionPointLPI(vector<Chunk> *readychunks, long* releasetimes, Task *tasks, int* apis,int *prev_max_prog, long slow_tlast , long t,Job job,bool EDF,int*advances,bool* running);

void releaseJobLPI(vector<Chunk> *readychunks, long* releasetimes, Task *tasks, int* apis,int *prev_max_prog ,long slow_tlast, long t,Job job,bool EDF,int* advances,bool *running);

int findFastNonFaultyCore(vector<Chunk> *readychunks, int*advances, bool *running, long* releasetimes, Task *tasks, int* apis, long slow_tlast , long t,bool EDF);

vector<Timeslot>* schedulerLPI(Job *jobs,Task *tasks,int* apis,int schedulejobnum,bool EDF);

long checkPIBeforeScheduling(vector<Chunk> *readychunks, int advance, int max_agreed_prog, long *releasetimes,Task *tasks,int* apis,long tlast,long t,bool EDF,long *tfin, vector<int> *imminent,vector<Overhead> *schedulingO=NULL);

vector<Timeslot> scheduleUntilLPI(vector<Chunk> *readychunks,bool *running,int *advance,int max_agreed_prog,long *releasetimes, Task* tasks, int *apis, long *mytlast,long slow_tlast,int core, long t,long end_t,bool EDF,long *tfin,vector<Overhead> *schedulingO=NULL);

bool isPIFaulty(vector<Chunk> *readychunks, int advance,long *releasetimes,Task *tasks,int* apis,long slow_tlast,long t, bool EDF);
#endif
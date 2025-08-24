#include "release_common.h"

void normalizeQueue(vector<Chunk> *readychunks, int min_prog){
    if(min_prog>0){
        (*readychunks).erase((*readychunks).begin(),(*readychunks).begin()+min_prog);
    }
}

void normalizeProgresses(int *advances, int min_prog,int* prev_max_prog, int *advance_prefix){
    for(int i=0;i<corenum;i++)
        advances[i]-=min_prog;
    if(prev_max_prog){
        (*prev_max_prog)=max((*prev_max_prog)-min_prog,0);
    }
    if(advance_prefix)
        (*advance_prefix)+=min_prog;
}

/* Find the progress made by the slowest core */
int findSlowCore(int *advances,bool *running){
    int minel=advances[0];
    int minrun=running[0];
    int slowcore=0;
    for(int i=0;i<corenum;i++){
        if(advances[i]<minel){
            minel=advances[i];
            minrun=running[i];
            slowcore=i;
        }
        else if(advances[i]==minel && running[i]==false && minrun==true)
        {
            minrun=running[i];
            slowcore=i;
        }
    }
    return slowcore;
}

int findFastCore(int *advances,bool *running){
    int maxel=advances[0];
    int maxrun=running[0];
    int fastcore=0;
    for(int i=0;i<corenum;i++){
        if(advances[i]>maxel){
            maxel=advances[i];
            maxrun=running[i];
            fastcore=i;
        }
        else if(advances[i]==maxel && running[i]==true && maxrun==false)
        {
            maxrun=running[i];
            fastcore=i;
        }
    }
    return fastcore;
}

vector<int> getImminentTasks(long t_fin, Task* tasks, long *releasetimes, long t){
    vector<int> imminent;
    long rp;
     for(int i=0;i<tasknum;i++){
        rp=max(t,releasetimes[i]+tasks[i].period);
        if((t_fin)<rp)
            continue;
        else
            imminent.push_back(i);
    }
    return imminent;
}

vector<int> sortImminents(vector<int> *imminent,Task *tasks,long *releasetimes,string sortby){
    long minfornow=-1;
    long nextfornow=LONG_MAX;
    vector<int> imminentSorted;
    int ind=0;
    int prev_ind=-1;
    long tpri=0;
    for(auto &j:*imminent){
        nextfornow=LONG_MAX;
        for(auto &i:*imminent){
            if(sortby=="Release")
                tpri=releasetimes[i]+tasks[i].period;
            else if(sortby=="PriorityEDF")
                tpri=releasetimes[i]+tasks[i].period+tasks[i].deadline;
            else if(sortby=="PriorityRM")
                tpri=tasks[i].priority;
            else{
                cout<<"invalid input";
                exit(0);
            }
            if((tpri>minfornow || (tpri==minfornow && i>prev_ind)) && tpri<nextfornow){
                nextfornow=tpri;
                ind=i;
            }
        }
        imminentSorted.push_back(ind);
        prev_ind=ind;
        minfornow=nextfornow;
    }
    return imminentSorted;
}

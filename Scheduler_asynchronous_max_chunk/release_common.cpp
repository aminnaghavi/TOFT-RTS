#include "release_common.h"

void normalizeQueue(vector<Chunk> *readychunks, int min_prog){
    if(min_prog>0){
        (*readychunks).erase((*readychunks).begin(),(*readychunks).begin()+min_prog);
    }
}

void normalizeProgresses(int *advances, int min_prog,int* prev_max_prog, int *advance_prefix){
    for(int i=0;i<corenum;i++)
        advances[i]-=min_prog;
    if(prev_max_prog)
        (*prev_max_prog)-=min_prog;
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
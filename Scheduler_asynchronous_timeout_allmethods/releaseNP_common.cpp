#include "releaseNP_common.h"
#include "release_common.h"

void normalizeQueueNP(vector<Job> *readyjobs, int min_prog){
    if(min_prog>0){

    (*readyjobs).erase((*readyjobs).begin(),(*readyjobs).begin()+min_prog);
    }
}

void normalizeProgressesNP(int *advances, int min_prog,int* prev_max_prog){
        for(int i=0;i<corenum;i++)
        advances[i]-=min_prog;
        if(prev_max_prog)
            (*prev_max_prog)-=min_prog;
}

#include "release_common.h"

void normalizeProgress(int *advances, int min_prog,int *advance_prefix){
    *advances-=min_prog;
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

int findAverageProgress(int *advances,bool *running){
    int* vals=new int[corenum];
    for(int i=0;i<corenum;i++){
        vals[i]=advances[i]+int(running[i]);
    }
    sort(vals,vals+corenum);
    return vals[(int)(floor(corenum/2))];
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


void sortTasks(int* imminentSorted,Task *tasks,long *releasetimes,long t,string sortby){
    long minfornow=-1;
    long nextfornow=LONG_MAX;
    int ind=0;
    int prev_ind=-1;
    long tpri=0;
    int tid=0;
    for(int j=0;j<tasknum;j++){
        nextfornow=LONG_MAX;
        for(int i=0;i<tasknum;i++){
            if(sortby=="Release")
                tpri=max(releasetimes[i]+tasks[i].period,t);
            else if(sortby=="PriorityEDF")
                tpri=max(releasetimes[i]+tasks[i].period,t)+tasks[i].deadline;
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
        imminentSorted[j]=ind;
        prev_ind=ind;
        minfornow=nextfornow;
    }
}

void normalizeQueue(vector<ChunkData> *readychunks, int min_prog){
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

void collectGarbage(JobNode* garbagehead,int garbagesize){
    JobNode *node=garbagehead->nextnode;
    for(int i=0;i<garbagesize;i++){
        delete garbagehead;
        garbagehead=node;
        node=node->nextnode;
    }
}
//Quick sort
// void swap(int* a, int* b) 
// { 
//     int t = *a; 
//     *a = *b; 
//     *b = t; 
// } 
   
// long partition (int arr[], long low, long high) 
// { 
//     long pivot = tasks[arr[high]].release;    // pivot 
//     int i = (low - 1);   
   
//     for (int j = low; j <= high- 1; j++) 
//     { 
//         //if current element is smaller than pivot, increment the low element
//         //swap elements at i and j
//         if (arr[j].release <= pivot) 
//         { 
//             i++;    // increment index of smaller element 
//             swap(&arr[i], &arr[j]); 
//         } 
//     } 
//     swap(&arr[i + 1], &arr[high]); 
//     return (i + 1); 
// } 
   
// //quicksort algorithm
// void quickSort(Job arr[], int low, int high) 
// { 
//     if (low < high) 
//     { 
//         //partition the array 
//         int pivot = partition(arr, low, high); 
   
//         //sort the sub arrays independently 
//         quickSort(arr, low, pivot - 1); 
//         quickSort(arr, pivot + 1, high); 
//     } 
// } 
// //end of Quick sort

// void quickSortJobs(Job* jobs){
//     quickSort(jobs,0,jobnum-1);
// }
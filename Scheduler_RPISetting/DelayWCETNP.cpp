#include "DelayWCETNP.h"
#include "RodriguesNP.h"

vector<Timeslot>* schedulerDelayWCETNP(Job *jobs, Task *tasks, int schedulejobnum,int schedulingoverhead,vector<int> *insersionoverhead){

    vector<Timeslot> *timeslots=new vector<Timeslot>[corenum];
    vector<Timeslot> newtimeslots;
    int max_insertion_overhead=*max_element(insersionoverhead->begin(), insersionoverhead->end());
    long end_t;
    if (schedulejobnum<=jobnum)
        end_t=jobs[schedulejobnum-1].deadline;
    else
        end_t=jobs[jobnum-1].deadline;
    int pos=0;
    vector<Job> readyjobs;
    int* advances=new int[corenum];
    bool* running=new bool[corenum];
    long* idle_until=new long[corenum];;
    for(int i=0;i<corenum;i++){
        running[i]=false;
        advances[i]=0;
        idle_until[i]=0;
    }
    long t=0;
    long next_t;
    while(t<end_t){
        if(pos>=jobnum)
            next_t=end_t;
        else
            next_t=jobs[pos].release;
        for(int i=0;i<corenum;i++){
            if(readyjobs.size()>advances[i]){
            // cout<<endl<<"advance before: "<<advances[i]<<endl;
            newtimeslots=scheduleUntilWCETNP(&readyjobs,tasks,&(running[i]),&(advances[i]),&(idle_until[i]),i,t,next_t,schedulingoverhead);
            // cout<<endl<<"advance after: "<<advances[i]<<endl;
            timeslots[i].insert(timeslots[i].end(), newtimeslots.begin(), newtimeslots.end());
            }
        }
        int sc=findSlowCore(advances,running);
        int min_prog=advances[sc];
        normalizeQueueNP(&readyjobs,min_prog);
        normalizeProgressesNP(advances,min_prog);
        int insertion_point=0;
        while(pos<jobnum && jobs[pos].release<=next_t)
        {
        insertion_point=releaseJobRodriguezNP(&readyjobs,advances,running,jobs[pos].copy());
        #if CALCULATE_OVERHEAD == 0
        if(insertion_point<insersionoverhead->size())
            t+=insersionoverhead->at(insertion_point);
        else
            t+=max_insertion_overhead;
        #endif
        pos++;
        }
        t=max(t,min(end_t,next_t));
    }
    return timeslots;

}

vector<Timeslot> scheduleUntilWCETNP(vector<Job> *readyjobs,Task *tasks,bool *running,int *advance,long *idle_until,int core, long t,long end_t,int schedulingoverhead){
    vector<Timeslot> newslots;
    Job *nextjob;
    int elapse;
    // cout<<"core "<<core<<":"<<endl;
    while(t<end_t){
        if((*idle_until)>t){
          t=*idle_until;
        continue;
        }

        if(*advance>=(*readyjobs).size()){
            break;
        }
        #if CALCULATE_OVERHEAD == 0
        if(*running=false){
                t+=schedulingoverhead;
        }
        #endif
        nextjob=&((*readyjobs).at(*advance));
        elapse=(*nextjob).AETs[core];
        if(elapse>(end_t-t))
        {
            elapse=end_t-t;
            // cout<<endl<<"Preempting--> "<<"AET is: "<<(*nextjob).AETs[core]<<", end_t - t: "<<end_t-t<<", t: "<<t<<endl;
            (*nextjob).AETs[core]=(*nextjob).AETs[core]-elapse;
            newslots.push_back(Timeslot(t,t+elapse,nextjob->tid,nextjob->jid,'r'));
            // printTimeSlot(*(newslots.end()-1));
            *running=true;
            break;
        }
        else{
            // cout<<"advance: "<<*advance<<", queuesize: "<<(*readyjobs).size()<<endl;
            // for(int i=0;i<readyjobs.size();i++)
            //     printJob(&(readyjobs.at(i)));
            // cout<<endl<<"AET is: "<<(*nextjob).AETs[core]<<", end_t - t: "<<end_t-t<<", t: "<<t<<endl;
            if((*nextjob).AETs[core]>0){
            newslots.push_back(Timeslot(t,t+elapse,nextjob->tid,nextjob->jid,'e'));
            (*nextjob).AETs[core]=0;
            (*idle_until)=t+elapse+(tasks[nextjob->tid].jobs[nextjob->jid].wcet-tasks[nextjob->tid].jobs[nextjob->jid].AETs[core]);
            }
            // printTimeSlot(*(newslots.end()-1));
            ++(*advance);
            *running=false;
        }
        t=t+elapse;
    }
    return newslots;
}
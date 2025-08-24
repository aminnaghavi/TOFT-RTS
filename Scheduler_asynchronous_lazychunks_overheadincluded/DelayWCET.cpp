#include "DelayWCET.h"

vector<Timeslot> scheduleUntilWCET(ExeQueue *exequeue,JobQueue *readyjobs,Task *tasks,bool *running,int *advance,long *idle_until,int core, long *t,long end_t,int schedulingoverhead,vector<Overhead> *schedulingO){
    vector<Timeslot> newslots;
    ChunkData *nextchunk;
    int elapse;
    // cout<<"core "<<core<<":"<<endl;
    while(*t<end_t){
        if((*idle_until)>*t){
          *t=*idle_until;
        continue;
        }

        if(!exequeue->getChunk() && readyjobs->Qsize==0){
            break;
        }
        if(*running==false){
            #if CALCULATE_OVERHEAD == 1
                Overhead overhead;
                if(readyjobs->firstJob()->firstchunk==readyjobs->firstJob()->lastchunk)
                    overhead.numMovedJobs=1;
                overhead.numMovedChunks=1;
                overhead.numLastJobChunks=1;
                system_clock::time_point start_t = system_clock::now();
            #endif

            exequeue->safejobs->push_tail_chunks(readyjobs->firstJob(),readyjobs->firstJob()->firstchunk);
            readyjobs->pop_head_chunks(1);

            #if CALCULATE_OVERHEAD == 1
                system_clock::time_point current_t = system_clock::now();
                auto toverhead = duration_cast<std::chrono::nanoseconds>(current_t - start_t);
                overhead.t_overhead=toverhead.count();
                schedulingO->push_back(overhead);
            #endif

            #if CALCULATE_OVERHEAD == 0
                (*t)+=schedulingoverhead;
            #endif
        }
        nextchunk=exequeue->getChunk();
        elapse=(*nextchunk).aets[core];
        if(elapse>(end_t-*t))
        {
            elapse=end_t-*t;
            // cout<<endl<<"Preempting--> "<<"AET is: "<<(*nextchunk).aets[core]<<", end_t - t: "<<end_t-t<<", t: "<<t<<endl;
            (*nextchunk).aets[core]=(*nextchunk).aets[core]-elapse;
            newslots.push_back(Timeslot(*t,*t+elapse,nextchunk->job->tid,nextchunk->job->jid,nextchunk->cid,'r'));
            // printTimeSlot(*(newslots.end()-1));
            *running=true;
            break;
        }
        else{
            // cout<<"advance: "<<*advance<<", queuesize: "<<(*readychunks).size()<<endl;
            // for(int i=0;i<readychunks.size();i++)
            //     printJob(&(readychunks.at(i)));
            // cout<<endl<<"AET is: "<<(*nextchunk).aets[core]<<", end_t - t: "<<end_t-t<<", t: "<<t<<endl;
            // if((*nextchunk).aets[core]>0){
            if((*nextchunk).cid+1==(*nextchunk).job->chunksnum)
                newslots.push_back(Timeslot(*t,*t+elapse,nextchunk->job->tid,nextchunk->job->jid,nextchunk->cid,'e'));
            else
                newslots.push_back(Timeslot(*t,*t+elapse,nextchunk->job->tid,nextchunk->job->jid,nextchunk->cid,'p'));
            (*nextchunk).aets[core]=0;

            #if DM_DEBUG == 1   
            if(*t+elapse>(*nextchunk).job->deadline){
                cout<<DM_count<<" Deadline Miss! RT="<<*t+elapse<<" deadline:"<<(*nextchunk).job->deadline<<endl;
                DM_count++;
            }
            #endif
            
            (*idle_until)=*t+elapse+(tasks[nextchunk->job->tid].chunk_wcets[nextchunk->cid]-tasks[nextchunk->job->tid].jobs[nextchunk->job->jid].chunksdata->at(nextchunk->cid).aets[core]);
            // }
            // printTimeSlot(*(newslots.end()-1));
            ++(*advance);
            exequeue->finishChunk();
            *running=false;
        }
        *t=*t+elapse;
    }
    return newslots;
}

void releaseJobDelayWCET(ExeQueue *exequeue,JobQueue *readyjobs,int *advance,bool *running,Job *job,long *t,int max_insertion_overhead,vector<int> *insersionoverhead,vector<Overhead> *agreementO){
    // cout<<"size before erase: "<<readychunks->size()<<endl;

    int garbagesize=exequeue->safejobs->Qsize;
    JobNode* garbagehead=exequeue->safejobs->head;
    bool istheregarbage=false;
    int insersion_point_ready=0;

    #if CALCULATE_OVERHEAD == 1
        Overhead overhead;
        system_clock::time_point start_t = system_clock::now();
    #endif

    if(exequeue->isEnd()){
        #if CALCULATE_OVERHEAD == 1
            overhead.numDeletedJobs=exequeue->safejobs->Qsize;
        #endif
        exequeue->reset();
        *advance=0;
    }

    if(readyjobs->Qsize>0){
        readyjobs->resetpos();
        while(insersion_point_ready < readyjobs->Qsize){
            if(readyjobs->nextJob()->priority > job->priority)
                break;
            readyjobs->next();
            insersion_point_ready++;
        }
        readyjobs->insertCurrent(job);
    }
    else{
        readyjobs->push_head(job);
    }

    #if CALCULATE_OVERHEAD == 1
        overhead.numReadyHPJobs=insersion_point_ready;

        system_clock::time_point current_t = system_clock::now();

        auto toverhead = duration_cast<std::chrono::nanoseconds>(current_t - start_t);
        overhead.t_overhead=toverhead.count();

        agreementO->push_back(overhead);

    #endif

    #if CALCULATE_OVERHEAD == 0
        if(insersion_point_ready<insersionoverhead->size())
            (*t)+=insersionoverhead->at(insersion_point_ready);
        else
            (*t)+=max_insertion_overhead;
    #endif

    if(istheregarbage)
        collectGarbage(garbagehead,garbagesize);
    
}

vector<Timeslot>* schedulerDelayWCET(Job *jobs, Task *tasks, int schedulejobnum,int schedulingoverhead,vector<int> *insersionoverhead,vector<Overhead> *schedulingO, vector<Overhead> *agreementO){


    vector<Timeslot> *timeslots=new vector<Timeslot>[corenum];
    vector<Timeslot> newtimeslots;
    int max_insertion_overhead=*max_element(insersionoverhead->begin(), insersionoverhead->end());
    long end_t;
    if (schedulejobnum<=jobnum)
        end_t=jobs[schedulejobnum-1].deadline;
    else
        end_t=jobs[jobnum-1].deadline;
    int pos=0;
    JobQueue *readyjobs=new JobQueue[corenum];
    ExeQueue *exequeues=new ExeQueue[corenum];
    int* advances=new int[corenum];
    bool* running=new bool[corenum];
    long* idle_until=new long[corenum];
    long *t=new long[corenum];

    for(int i=0;i<corenum;i++){
        t[i]=0;
        running[i]=false;
        advances[i]=0;
        idle_until[i]=0;
    }

    long next_t=0;
    while(next_t<end_t){
        if(pos>=jobnum)
            next_t=end_t;
        else
            next_t=jobs[pos].release;
        for(int i=0;i<corenum;i++){
            if(t[i]<next_t && (exequeues[i].getChunk()!=NULL || readyjobs[i].Qsize>0)){
            // cout<<endl<<"advance before: "<<advances[i]<<endl;
            newtimeslots=scheduleUntilWCET(&(exequeues[i]),&(readyjobs[i]),tasks,&(running[i]),&(advances[i]),&(idle_until[i]),i,&(t[i]),next_t,schedulingoverhead,schedulingO);
            // cout<<endl<<"advance after: "<<advances[i]<<endl;
            timeslots[i].insert(timeslots[i].end(), newtimeslots.begin(), newtimeslots.end());
            }
        }
        while(pos<jobnum && jobs[pos].release<=next_t)
        {
        for(int i=0;i<corenum;i++){
            releaseJobDelayWCET(&(exequeues[i]),&(readyjobs[i]),&(advances[i]),&(running[i]),jobs[pos].copy(),&(t[i]),max_insertion_overhead,insersionoverhead,agreementO);
        }
        pos++;
        }
        for(int i=0;i<corenum;i++)
            t[i]=max(t[i],min(end_t,next_t));
    }
    return timeslots;

}

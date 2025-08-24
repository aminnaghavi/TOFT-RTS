#include "LPINoCom.h"
#include "LPI.h"


void findLastAllowedProgress(ExeQueue *exequeue, ChunkBuffer *chunksbuffer, JobQueue *readyjobs, long* releasetimes, Task *tasks, int* apis, long t, long* tfin_prev_max, bool EDF, int max_agreement_overhead, Overhead *overhead){
    overhead->numExploredImminent=0;
    long rp=0;
    long budget=0;
    long tpri;
    long additional=(tasknum-readyjobs->Qsize)*max_agreement_overhead;
    if(readyjobs->Qsize==0){
        return;
    }
    
    long tfin=*tfin_prev_max+additional;

    int nextWCET;
    long min_slack=99999999999999;
    int im=0;
    ChunkData *nextChunk;
    readyjobs->resetpos();
    im=0;
    while(readyjobs->currentpos < readyjobs->Qsize){
        nextChunk = &(readyjobs->nextJob()->chunksdata->at(readyjobs->nextJob()->firstchunk));
        while(im<tasknum){
            rp=max(t,releasetimes[im]+tasks[im].period);
            tpri=tasks[im].priority;
            #if EDF_ENABLED==1
            if(EDF)
                tpri=t+tasks[im].deadline;
            #endif
            if(tpri<nextChunk->job->priority){
                if(rp+apis[im]<min_slack){
                    min_slack=rp+apis[im];
                }
                im++;
                (overhead->numExploredImminent)++;
            }
            else{
                break;
            }
        }
        nextWCET=(nextChunk->job->wcet-tasks[nextChunk->job->tid].chunk_starts[nextChunk->cid]);
        budget=min_slack-tfin;
        if(budget<nextWCET){
            break;
        }
        (overhead->numMovedJobs)++;
        (overhead->numMovedChunks)+=(nextChunk->job->chunksnum-nextChunk->job->firstchunk);
        additional+=max_agreement_overhead;
        tfin+=max_agreement_overhead;
        tfin+=nextWCET;
        chunksbuffer->lazyAppend(readyjobs->nextJob());
        // exequeue->safejobs->push_tail(readyjobs->nextJob());
        readyjobs->next();
        // readyjobs->pop_head();
        

    }

    if(readyjobs->currentpos>0){
        int numtasks=readyjobs->currentpos;
        JobNode *readyfirstnode = readyjobs->firstNode();
        JobNode *newexetail=readyjobs->unconcat_current();
        exequeue->safejobs->concat_tail(readyfirstnode,newexetail,numtasks);
    }
    
    int safechunkid=0;
    if(readyjobs->Qsize>0){
        safechunkid=readyjobs->firstJob()->firstchunk;
        int numchunks=readyjobs->firstJob()->chunksnum;
        budget=min_slack-tfin;
        while(safechunkid<numchunks){
            nextChunk=&(readyjobs->firstJob()->chunksdata->at(safechunkid));
            if(budget<nextChunk->wcet){
                break;
            }
            tfin+=nextChunk->wcet;
            budget-=nextChunk->wcet;
            safechunkid++;
        }
        if(safechunkid!=readyjobs->firstJob()->firstchunk){
            exequeue->safejobs->push_tail_chunks(readyjobs->firstJob(),safechunkid-1);
            chunksbuffer->lazyAppend(readyjobs->firstJob(),safechunkid-1);
            (overhead->numLastJobChunks)=safechunkid-readyjobs->firstJob()->firstchunk;
            (overhead->numMovedChunks)+=(overhead->numLastJobChunks);
            readyjobs->firstJob()->firstchunk=safechunkid;
        }
    }

    *tfin_prev_max=tfin-additional;
    return;
}




void releaseJobLPINoCom(ExeQueue *exequeue, ChunkBuffer *chunksbuffer, JobQueue *readyjobs, long* releasetimes, Task *tasks, int* apis, long* tfin_prev_max, long *t,Job *job,bool EDF,int*advance, int* advance_prefix,int max_agreement_overhead, vector<int> *agreementoverhead, vector<Overhead> *agreementO){

    int insersion_point_ready=0;
    int garbagesize=exequeue->safejobs->Qsize;
    JobNode* garbagehead=exequeue->safejobs->head;
    bool istheregarbage=false;
    Overhead overhead;

    // int additional=max_agreement_overhead;
    #if CALCULATE_OVERHEAD == 1
        system_clock::time_point start_t = system_clock::now();
    #endif
    //Normalize by WCP
    // if(exequeue->isEnd() && *tfin_prev_max<job->release){
    if(*advance>=chunksbuffer->Qsize && *tfin_prev_max<job->release){
        istheregarbage=true;
        overhead.numDeletedJobs=exequeue->safejobs->Qsize;
        normalizeProgress(advance,*advance,advance_prefix);
        chunksbuffer->reset();
        exequeue->reset();
        *tfin_prev_max=job->release;
        // if(*advance<0){
        //     cout<<"ERROR: Negative advance!"<<endl;
        //     exit(0);
        // }
    }

    findLastAllowedProgress(exequeue,chunksbuffer, readyjobs, releasetimes, tasks, apis,job->release,tfin_prev_max, EDF,max_agreement_overhead,&overhead);

    if(readyjobs->Qsize>0){
        readyjobs->resetpos();
        while(insersion_point_ready<readyjobs->Qsize){
            if(readyjobs->nextJob()->priority>job->priority)
                break;
            readyjobs->next();
            insersion_point_ready++;
        }
        readyjobs->insertCurrent(job);
    }
    else{
        readyjobs->push_head(job);
    }
    overhead.numReadyHPJobs=insersion_point_ready;
    
    #if CALCULATE_OVERHEAD == 1

        system_clock::time_point current_t = system_clock::now();

        auto toverhead = duration_cast<std::chrono::nanoseconds>(current_t - start_t);
        overhead.t_overhead=toverhead.count();

        agreementO->push_back(overhead);

    #endif
    int element_index=overhead.numExploredImminent+overhead.numMovedJobs+overhead.numLastJobChunks+overhead.numReadyHPJobs;

    if(element_index<agreementoverhead->size())
        (*t)+=agreementoverhead->at(element_index);
    else
        (*t)+=max_agreement_overhead;

    if(istheregarbage)
        collectGarbage(garbagehead,garbagesize);
}


void NormalizeByWCP(ExeQueue *exequeue,ChunkBuffer *chunksbuffer, int*advance,bool *running, int *advance_prefix,long *tfin_prev_max, int max_agreement_overhead,long event_t){

    #if debug_com1==1
    cout<<"wcp:"<<wcp<<" event_t:"<<event_t<<endl;
    cout<<"progwcp:"<<progwcp<<" size"<<readychunks->size()<<endl;
    #endif
    int additional=max_agreement_overhead;
    // if(*advance>=exequeue->safejobs->Qsize && *tfin_prev_max+additional<event_t){
    if(*advance>=chunksbuffer->Qsize && *tfin_prev_max+additional<event_t){
        normalizeProgress(advance,*advance,advance_prefix);
        exequeue->reset();
        chunksbuffer->reset();
        *tfin_prev_max=event_t;
        if(*advance<0){
            cout<<"ERROR: Negative advance!"<<endl;
            exit(0);
        }
    }


}

vector<Timeslot>* schedulerLPINoCom(Job *jobs,Task *tasks,int* apis,int schedulejobnum,bool EDF, int scheduling_cal_threashold, int max_agreement_overhead, vector<int> *schedulingoverhead,vector<int> *agreementoverhead,vector<Overhead> *agreementO=NULL){
    vector<Timeslot> *timeslots=new vector<Timeslot>[corenum];
    vector<Timeslot> newtimeslots;
    long end_t;
    int *advance_prefix=new int[corenum];
    if (schedulejobnum<=jobnum)
        end_t=jobs[schedulejobnum-1].deadline;
    else
        end_t=jobs[jobnum-1].deadline;
    long *releasetimes=new long[tasknum];
    int pos=0;
    long *tfin_prev_max=new long[corenum];
    long *tlasts=new long[corenum];
    ChunkBuffer *chunksbuffer=new ChunkBuffer[corenum];
    JobQueue *readyjobs=new JobQueue[corenum];
    ExeQueue *exequeues=new ExeQueue[corenum];
    int* advances=new int[corenum];
    bool* running=new bool[corenum];
    for(int i=0;i<corenum;i++){
        chunksbuffer[i].constract(chunknum,i);
        tfin_prev_max[i]=0;
        advance_prefix[i]=0;
        running[i]=false;
        advances[i]=0;
        tlasts[i]=0;
    }
    for(int i=0;i<tasknum;i++){
        releasetimes[i]=LONG_MIN;
    }
    long t=0;
    long next_t;
    while(t<end_t){
        if(pos>=jobnum)
            next_t=end_t;
        else
            next_t=jobs[pos].release;
        for(int i=0;i<corenum;i++){
            // if(exequeues[i].getChunk()!=NULL || readyjobs[i].Qsize>0){
            if(advances[i]<chunksbuffer[i].Qsize || readyjobs[i].Qsize>0){
            #if debug_com1==1
                cout<<endl<<"advance before: "<<advances[i]<<endl;
                cout<<"t:"<<t<<" next_t:"<<next_t<<"wcet: "<<readychunks.at(0).wcet<<" aet["<<i<<"]="<<readychunks.at(0).aets[i]<<endl;
            #endif
            newtimeslots=scheduleUntilLPI(&(exequeues[i]),&(chunksbuffer[i]), &(readyjobs[i]), &(running[i]),&(advances[i]),releasetimes,tasks,apis,&(tlasts[i]),i,&t,next_t,EDF,&(tfin_prev_max[i]),scheduling_cal_threashold,max_agreement_overhead,schedulingoverhead);

            // cout<<endl<<"advance after: "<<advances[i]<<endl;
        
            timeslots[i].insert(timeslots[i].end(), newtimeslots.begin(), newtimeslots.end());
            }
        }
        #if debug_com1==1
        cout<<"after"<<endl;
        for(int i=0;i<corenum;i++){
            cout<<"advance "<<i<<" :"<<advances[i]<<endl;
        }
        #endif

        while(pos<jobnum && jobs[pos].release<=next_t)
        {
        for(int i=0;i<corenum;i++){
            releaseJobLPINoCom(&(exequeues[i]),&(chunksbuffer[i]),&(readyjobs[i]), releasetimes, tasks,  apis,&(tfin_prev_max[i]), &next_t, jobs[pos].copy(),EDF,advances,advance_prefix,max_agreement_overhead,agreementoverhead,agreementO);
        }
        releasetimes[jobs[pos].tid]=jobs[pos].release;
        pos++;
        
        }

        t=min(end_t,next_t);
    }
    return timeslots;
}
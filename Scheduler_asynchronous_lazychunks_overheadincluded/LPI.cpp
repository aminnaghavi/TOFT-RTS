#include "LPI.h"

long getWCP(Chunk *readychunks, int Qstart, int Qsize, int advance, long slow_tlast){
    long wcp=slow_tlast;
    for(int j=Qstart;j<Qstart+Qsize;j++)
        wcp+=readychunks[j].wcet;
    return wcp;
}

vector<Timeslot>* schedulerLPI(Job *jobs,Task *tasks,int* apis,int schedulejobnum,bool EDF,int scheduling_cal_threashold,int max_agreement_overhead,vector<int> *schedulingoverhead,int agreementoverhead){
    vector<Timeslot> *timeslots=new vector<Timeslot>[corenum];
    vector<Timeslot> newtimeslots;
    long end_t;
    int advance_prefix=0;
    int *prev_max_prog=new int[corenum];
    long slow_tlast=0;
    if (schedulejobnum<=jobnum)
        end_t=jobs[schedulejobnum-1].deadline;
    else
        end_t=jobs[jobnum-1].deadline;
    long *releasetimes=new long[tasknum];
    int pos=0;
    long *tfin=new long[corenum];
    long *tfin_prev_max=new long[corenum];
    long *tlasts=new long[corenum];
    ChunkBuffer *chunksbuffer=new ChunkBuffer[corenum];
    JobQueue *readyjobs=new JobQueue[corenum];
    ExeQueue *exequeues=new ExeQueue[corenum];
    int* advances=new int[corenum];
    bool* running=new bool[corenum];
    for(int i=0;i<corenum;i++){
        tfin_prev_max[i]= 0;
        prev_max_prog[i]= 0;
        chunksbuffer[i].constract(chunknum,i);
        running[i]=false;
        advances[i]=0;
        tlasts[i]=0;
        tfin[i]=0;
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
            if(chunksbuffer[i].Qsize>advances[i] || readyjobs[i].Qsize>0){
            #if debug_com1==1
                cout<<endl<<"advance before: "<<advances[i]<<endl;
                cout<<"t:"<<t<<" next_t:"<<next_t<<"wcet: "<<readychunks.at(0).wcet<<" aet["<<i<<"]="<<readychunks.at(0).aets[i]<<endl;
            #endif
            newtimeslots=scheduleUntilLPI(&(exequeues[i]),&(chunksbuffer[i]), &(readyjobs[i]), &(running[i]),&(advances[i]),releasetimes,tasks,apis,&(tlasts[i]),i,&t,next_t,EDF,&(tfin_prev_max[i]),scheduling_cal_threashold,max_agreement_overhead,schedulingoverhead);
            // cout<<endl<<"advance after: "<<advances[i]<<endl;
            timeslots[i].insert(timeslots[i].end(), newtimeslots.begin(), newtimeslots.end());
            }
        }
        //Computing slow_tlast for releaseJob
        #if debug_com1==1
        cout<<"before before at time:"<<t<<" next_t is:"<<next_t<<" slowest tlast is:"<<slow_tlast<<endl;
        for(int i=0;i<corenum;i++){
            cout<<"advance "<<i<<": "<<advances[i]<<" running "<<i<<": "<<running[i]<<endl;
        }
        #endif
        // NormalizeByWCP(&readychunks,advances,running,tlasts,&prev_max_prog,&slow_tlast,tfin,next_t);
        #if debug_com1==1
        cout<<"before: size of readyqueue:"<<readychunks.size()<<endl;
        for(int i=0;i<corenum;i++){
            cout<<"advance "<<i<<" :"<<advances[i]<<endl;
        }
        #endif
        for(int i=0;i<corenum;i++)
            NormalizeBySlowCore(chunksbuffer,advances,running,tlasts,&advance_prefix,prev_max_prog,&slow_tlast,tfin,next_t);
        #if debug_com1==1
        cout<<"after"<<endl;
        for(int i=0;i<corenum;i++){
            cout<<"advance "<<i<<" :"<<advances[i]<<endl;
        }
        #endif
        // for(int i=0;i<corenum;i++)
        //     cout<<"time "<< t<<" core "<<i<<" tlast="<<tlasts[i]<<endl;
        // cout<<endl;
        // sleep(1);

        while(pos<jobnum && jobs[pos].release<=next_t)
        {
        for(int i=0;i<corenum;i++){
            releaseJobLPI(&(chunksbuffer[i]),&(readyjobs[i]),releasetimes, tasks,  apis,&(prev_max_prog[i]),slow_tlast , next_t, jobs[pos],EDF,advances,running);
        }
        pos++;
        // cout<<endl<<"****SCHEUDLING****"<<endl;
        // jobs[pos].print();
        }

        t=min(end_t,next_t);
    }
    return timeslots;
}


int findSlowCoreLPI(int *advances,bool *running,long *tlasts){
    int minel=advances[0];
    bool minrun=running[0];
    long slowtlast=tlasts[0];
    int slowcore=0;
    for(int i=1;i<corenum;i++){
        if(advances[i]<minel){
            minel=advances[i];
            minrun=running[i];
            slowtlast=tlasts[i];
            slowcore=i;
        }
        else if(advances[i]==minel && running[i]==false && minrun==true)
        {
            minrun=running[i];
            slowtlast=tlasts[i];
            slowcore=i;
        }
        else if(advances[i]==minel && running[i]==minrun && tlasts[i]>slowtlast){
            slowtlast=tlasts[i];
            slowcore=i;
        }
    }
    return slowcore;

}

void normalizeProgressLPI(int *advances, int min_prog,int *advance_prefix,int* prev_max_prog){
    *advances-=min_prog;
    if(prev_max_prog){
        (*prev_max_prog)=max((*prev_max_prog)-min_prog,0);
    }
    if(advance_prefix)
        (*advance_prefix)+=min_prog;
}

void NormalizeBySlowCore(ChunkBuffer *readychunks, int*advances,bool *running, long* tlasts,int *advance_prefix, int *prev_max_prog, long *slow_tlast,long *tfin,long event_t){
        int sc=findSlowCoreLPI(advances,running,tlasts);
        int min_prog=advances[sc];
        normalizeProgressLPI(advances,min_prog,advance_prefix,prev_max_prog);
        readychunks->pop(min_prog);
        (*slow_tlast)=event_t;
        for(int k=0;k<corenum;k++){
            long twcp=event_t;
            for (int i=advances[sc]+int(running[sc]);i<advances[k]+int(running[k]);i++){
                twcp+=readychunks->getChunk(i)->wcet;
            }
            if(twcp<tfin[k]){
                tlasts[k]=event_t;
                tfin[k]=twcp;
            }
        }
}




bool isPIFaulty(ChunkBuffer *readychunks, int advance,long *releasetimes,Task *tasks,int* apis,long slow_tlast,long t, bool EDF){
    // return false;//FOR DEBUGING
    long wcpi;
    long rp;
    long t_fin=slow_tlast;
    long idle;
    long idle_until=t;
    int api;
    long tpri;
    #if debug_com1==1
        cout<<"ISPIFAULTY!"<<endl;
        cout<<"tlast: "<<slow_tlast<<endl;
        cout<<"wcets:"<<endl;
        for(int j=0;j<advance;j++){
            cout<<(*readychunks).at(j).wcet<<",";
        }
        cout<<endl;
    #endif
    if(advance<=1)
        return false; //if it was just one task ahead of the slow core
    if(advance>readychunks->Qsize)
        return true; //if it is faulty and reports an unreasonable progress
    for(int j=0;j<advance;j++){
        t_fin+=readychunks->getChunk(j)->wcet;
        for(int i=0;i<tasknum;i++){
            rp=max(t,releasetimes[i]+tasks[i].period);
            if(EDF)
                tpri=rp+tasks[i].deadline;
            else
                tpri=tasks[i].priority;
            if(readychunks->getChunk(j)->job->priority<=tpri)
                continue;
            wcpi=t_fin-rp;           
            idle=wcpi-apis[i];
            if(idle>0){
                // cout<<"idle = "<<idle<<" tlast = "<<tlast<<endl;
                // cerr<<"ERROR: FAULTY CORE!"<<endl;
                // exit(0);
                return true;
            }
        }
    }
return false;
}


int findFastNonFaultyCore(ChunkBuffer *readychunks, int*advances, bool *running, long* releasetimes, Task *tasks, int* apis, long slow_tlast , long t,bool EDF){
    int *cadvances=new int[corenum];
    for(int i=0;i<corenum;i++){
        cadvances[i]=advances[i];
    }
    int fc=findFastCore(cadvances,running);
    int max_prog=cadvances[fc]+int(running[fc]);
    while(isPIFaulty(readychunks,max_prog,releasetimes,tasks,apis,slow_tlast,t,EDF)){
        #if debug_com1==2
        cout<<"Faulty Core Found: "<<fc<<endl;
        exit(0);
        #endif
        cadvances[fc]=-2;
        // advances[fc]=0;
        fc=findFastCore(cadvances,running);
        max_prog=cadvances[fc]+int(running[fc]);
    }
    //for debuging
    // if(fc==0){
        
    //     int t_fin=tlast;
    //     for(int j=0;j<max_prog;j++)
    //         t_fin+=(*readychunks).at(j).wcet;
    //     cout<<"t = "<<t<<" t_fin = "<<t_fin<<" slow_tlast = "<<tlast<<endl;
    //     for(int i=0;i<corenum;i++)
    //         cout<<"core "<<i<<" prog: "<<advances[i]<<endl;
    // }
    // for(int i=0;i<corenum;i++){
    //     if(cadvances[i]<0){
    //         ((*readychunks)[advances[i]]).aets[i]=0;
    //         advances[i]=max_prog;
    //         running[i]=false;
    //     }
    // }
    return fc;
}

int findInsersionPointLPI(ChunkBuffer *readychunks, long* releasetimes, Task *tasks, int* apis,int *prev_max_prog, long slow_tlast , long t,Job job,bool EDF,int*advances=NULL,bool* running=NULL)
{
    int fnc=findFastNonFaultyCore(readychunks, advances, running, releasetimes, tasks, apis, slow_tlast , t,EDF);
    *prev_max_prog=max(advances[fnc]+int(running[fnc]),*prev_max_prog);
    int insersion_point=*prev_max_prog;
    while(insersion_point<readychunks->Qsize){
        if(readychunks->getChunk(insersion_point)->job->priority > job.priority)
            break;
        insersion_point++;
    }
    return insersion_point;
}


void releaseJobLPI(ChunkBuffer *readychunks, JobQueue *readyjobs, long* releasetimes, Task *tasks, int* apis,int *prev_max_prog ,long slow_tlast, long t,Job job,bool EDF,int* advances=NULL,bool *running=NULL){
    

    // cout<<sc<<" ------ "<<advances[sc]<<endl;

    int insersion_point=findInsersionPointLPI(readychunks,releasetimes, tasks,  apis, prev_max_prog, slow_tlast , t, job,EDF,advances,running);

    readychunks->insert(&job,insersion_point);
    readyjobs->insert(&job,insersion_point);

    releasetimes[job.tid]=job.release;

}



long checkPIBeforeScheduling(ExeQueue *exequeue, ChunkBuffer *chunksbuffer, JobQueue *readyjobs, int advance, long *min_tr, int *prev_tid, long *releasetimes,Task *tasks,int* apis,long t,bool EDF, long *tfin_prev_max, int scheduling_cal_threashold, int max_agreement_overhead, Overhead *overhead){

    long rp=0;
    long idle_until=t;
    long tpri;
    overhead->numExploredImminent=0;
    long budget=0;
    int min_api=999999999;
    int releaseoverhead=0;
    long prev_prio=-1;
    long tfin=*tfin_prev_max;
    int additional=(tasknum-readyjobs->Qsize)*max_agreement_overhead;
    // if(exequeue->getExeNode()){
    if(advance > 0){
        prev_prio=chunksbuffer->getChunk(advance-1)->job->priority;
        // prev_prio=exequeue->getExeJob()->priority;
    }
    // if(exequeue->getChunk()){
    if(advance < chunksbuffer->Qsize){
        chunksbuffer->updateChunk(advance);
        return t;
    }
    ChunkData *nextchunk=&(readyjobs->firstJob()->chunksdata->at(readyjobs->firstJob()->firstchunk));
    if(advance==0 || tfin-t<=scheduling_cal_threashold){
        //for calculating the algorithm timeing overhead
        tfin+=(nextchunk->wcet);
        if(nextchunk->cid+1==nextchunk->job->chunksnum){
            overhead->numMovedChunks=nextchunk->job->chunksnum-nextchunk->job->firstchunk;
            overhead->numLastJobChunks=overhead->numMovedChunks;
            overhead->numMovedJobs=1;
            exequeue->safejobs->concat_tail(readyjobs->unconcat_head());
        }
        else{
            exequeue->safejobs->push_tail_chunks(readyjobs->firstJob(),nextchunk->cid);
            (readyjobs->firstJob()->firstchunk)++;
            overhead->numMovedChunks=1;
            overhead->numLastJobChunks=1;
        }
        chunksbuffer->append(nextchunk);
        *tfin_prev_max=tfin;
        return t;
    }
    tfin+=additional;
    if(*min_tr<tfin+nextchunk->wcet){
        *min_tr=9999999999999999;
        prev_prio=-1;
        *prev_tid=0;
    }
    if(prev_prio<nextchunk->job->priority){
        min_api=999999999;
        for(int i=*prev_tid;i<tasknum;i++){
            rp=max(t,releasetimes[i]+tasks[i].period);
            tpri=tasks[i].priority;
            #if EDF_ENABLED==1
            if(EDF)
                tpri=t+tasks[i].deadline;
            #endif
            if(nextchunk->job->priority <= tpri){
                *prev_tid=i;
                break;
            }
            if(tasks[i].id==nextchunk->job->tid)
                continue;
            if(*min_tr>rp+apis[i]){
                *min_tr=rp+apis[i];
                if((tfin+(nextchunk->wcet))>rp+apis[i]){
                    min_api=max(min(min_api,apis[i]),0);
                };
            }
            (overhead->numExploredImminent)++;
        }
    }
    
    budget=(*min_tr)-tfin;
    int nextWCET=(nextchunk->job->wcet-tasks[nextchunk->job->tid].chunk_starts[nextchunk->cid]);
    if(budget>=nextWCET){
        idle_until=t;
        tfin+=nextWCET;
        overhead->numMovedJobs=1;
        overhead->numMovedChunks=nextchunk->job->chunksnum-nextchunk->job->firstchunk;
        overhead->numLastJobChunks=overhead->numMovedChunks;
        exequeue->safejobs->concat_tail(readyjobs->unconcat_head());
        chunksbuffer->lazyAppend(nextchunk,nextchunk->job->chunksnum-1);
    }
    else if(budget>=nextchunk->wcet){
        idle_until=t;
        tfin+=(nextchunk->wcet);
        exequeue->safejobs->push_tail_chunks(readyjobs->firstJob(),nextchunk->cid);
        readyjobs->firstJob()->firstchunk++;
        overhead->numMovedChunks=1;
        overhead->numLastJobChunks=1;
        chunksbuffer->append(nextchunk);
    }
    else{
        idle_until=tfin+nextchunk->wcet-min_api;
    }
    *tfin_prev_max=tfin-additional;
    return idle_until;
}




// long checkPIBeforeScheduling_Notoptimized(vector<Chunk> *readychunks, int advance, int *max_agreed_prog, long *min_rp, int *min_slack, int *prev_prio, long *releasetimes,Task *tasks,int* apis,long t,bool EDF,long *tfin,vector<int> *imminent,vector<Overhead> *schedulingO){
//     #if CALCULATE_OVERHEAD == 1
//         system_clock::time_point start_t = system_clock::now();
//     #endif
//     long wcpi;
//     Chunk *nextchunk=&((*readychunks)[advance]);
//     long rp;
//     long idle;
//     long idle_until=t;
//     long tpri;
//     int imminentcount=0;
//     #if debug_com1==1
//         cout<<"CheckPIBeforeScheduling!"<<endl;
//         cout<<"tlast: "<<tlast<<endl;
//         cout<<"wcets:"<<endl;
//         for(int j=0;j<advance;j++){
//             cout<<(*readychunks).at(j).wcet<<",";
//         }
//         cout<<endl;
//     #endif
//     if(advance<*max_agreed_prog){
//         // (*tfin)+=(nextchunk->wcet);
//         #if CALCULATE_OVERHEAD == 1

//             system_clock::time_point current_t = system_clock::now();

//             auto toverhead = duration_cast<std::chrono::nanoseconds>(current_t - start_t);

//             schedulingO->push_back(Overhead(toverhead.count(),imminent->size(),advance,readychunks->size()));

//         #endif
//         return t;
//     }
//     if(advance==0){

//         // (*tfin)+=(nextchunk->wcet);
//         #if CALCULATE_OVERHEAD == 1

//             system_clock::time_point current_t = system_clock::now();

//             auto toverhead = duration_cast<std::chrono::nanoseconds>(current_t - start_t);

//             schedulingO->push_back(Overhead(toverhead.count(),imminent->size(),advance,readychunks->size()));

//         #endif
        
//         return t;

//     }
//     for(int i:*imminent){
//         rp=max(t,releasetimes[i]+tasks[i].period);
//         if(EDF)
//             tpri=rp+tasks[i].deadline;
//         else
//             tpri=tasks[i].priority;
//         if(tasks[i].id==nextchunk->job->tid || ((*tfin)+nextchunk->wcet)<rp || nextchunk->job->priority<= tpri)
//             continue;
//         imminentcount+=1;
//         if((*tfin)+nextchunk->wcet-rp-apis[i]>0){
//             idle_until=max((*tfin)+nextchunk->wcet-apis[i],idle_until);
//         }
//     }
//     // if (idle_until==t){
//     //     (*tfin)+=(nextchunk->wcet);
//     // }
//     //for calculating the algorithm timeing overhead
//     #if CALCULATE_OVERHEAD == 1
//         system_clock::time_point current_t = system_clock::now();
//         auto toverhead = duration_cast<std::chrono::nanoseconds>(current_t - start_t);
//         schedulingO->push_back(Overhead(toverhead.count(),imminent->size(),advance,readychunks->size()));
//     #endif
//     return idle_until;
// }

vector<Timeslot> scheduleUntilLPI(ExeQueue *exequeue,ChunkBuffer *chunksbuffer, JobQueue *readyjobs,bool *running,int *advance, long *releasetimes, Task* tasks, int *apis, long *mytlast,int core, long *t,long end_t,bool EDF, long *tfin_prev_max, int scheduling_cal_threashold, int max_agreement_overhead, vector<int> *schedulingoverhead, vector<Overhead> *schedulingO){
    int min_api=-1;
    long min_tr=-1;
    int prev_tid=-1;
    vector<Timeslot> newslots;
    long idle_until=0;
    ChunkData *nextchunk;
    Chunk *nextchunk1;
    int elapse;
    // cout<<"core "<<core<<":"<<endl;
    while(*t<end_t){
        // cout<<"core "<<core<<" t="<<*t<<endl;
        //FOR DEBUG DEADLINE MISS      
        // if(*t==1355780)
        //     cout<<"hey"<<endl;
        // if(*t==403899966)
        //     cout<<"END"<<endl;
        // if(!exequeue->getChunk() && readyjobs->Qsize==0){
        if(*advance>=chunksbuffer->Qsize && readyjobs->Qsize==0){
            break;
        }
        //next job in the queue
        // nextchunk=readychunks->getChunk(*advance);
        //if the core is idle
        if(*running==false){
            //find the time that we should remain idle until then to don't miss any deadline
            *mytlast=*t;
            // vector<int> imminent=getImminentTasks(*tfin,tasks,releasetimes,t);
            // #if SORT_IMMINENT == 1
            //     imminent=sortImminents(&imminent,tasks,releasetimes,"PriorityRM"); 
            //     // for(auto &i: imminent)
            //     //     cout<<i<<",";
            //     // cout<<endl;
            // #endif

            // long idle_until2=checkPIBeforeScheduling_Notoptimized(readychunks,*advance,&max_agreed_prog,&min_tr,&min_api,&prev_prio,releasetimes,tasks,apis,t,EDF,tfin,&imminent,schedulingO); 
            Overhead overhead;   
            #if CALCULATE_OVERHEAD == 1
                system_clock::time_point start_t = system_clock::now();
            #endif
            
            idle_until=checkPIBeforeScheduling(exequeue,chunksbuffer,readyjobs,*advance,&min_tr,&prev_tid,releasetimes,tasks,apis,*t,EDF,tfin_prev_max,scheduling_cal_threashold,max_agreement_overhead,&overhead);

            #if CALCULATE_OVERHEAD == 1
                system_clock::time_point current_t = system_clock::now();
                auto toverhead = duration_cast<std::chrono::nanoseconds>(current_t - start_t);
                overhead.t_overhead=toverhead.count();
                schedulingO->push_back(overhead);
            #endif
            if(overhead.numMovedJobs>0){
                
                if(overhead.numExploredImminent<schedulingoverhead->size())
                    (*t)+=schedulingoverhead->at(overhead.numExploredImminent);
                else
                    (*t)+=scheduling_cal_threashold;
            }
            // if(idle_until2!=idle_until){
            //     cout<<"Complain"<<endl;
            // }
            // idle_until=t;
            // cout<<"idle_time: "<<idle_until<<endl;
            //if idle_until is bigger than current time we let the core to be idle until next job release (end_t) or until the end of idle_period (idle_until)
            if(idle_until>*t){
                *t=min(end_t,idle_until);
                continue;
                // cout<<"\n******************************* idle ***********************************\n";
                // cout<<endl<< "normal scheduling: "<<endl;
                // printTimeSlots(newslots);
                // printTimeSlots(worstcaseproj);
            }
        }
        // if(readychunks->getChunk(*advance)->cid!=readychunks->getChunk(*advance)->cid || readychunks->getChunk(*advance)->job->jid!=readychunks->getChunk(*advance)->job->jid)
        //     cout<<"ERROROROR"<<endl;
        nextchunk=exequeue->getChunk();
        nextchunk1=chunksbuffer->getChunk(*advance);
        elapse=(*nextchunk).aets[core];
        if(elapse>(end_t-*t))
        {
            #if debug_com1==1
                cout<<"replica "<<core<<"not finished task "<<(*nextchunk).tid <<" (WCET"<<nextchunk->wcet<<") remaining:"<<(*nextchunk).aets[core]<<" available time: "<<end_t-t<<endl;
            #endif
            elapse=end_t-*t;
            // cout<<endl<<"Preempting--> "<<"AET is: "<<(*nextchunk).aets[core]<<", end_t - t: "<<end_t-t<<", t: "<<t<<endl;
            
            *running=true;
            (*nextchunk).aets[core]=(*nextchunk).aets[core]-max(elapse,0);
            nextchunk1->aet=nextchunk1->aet-max(elapse,0);
            newslots.push_back(Timeslot(*t,*t+max(elapse,0),nextchunk->job->tid,nextchunk->job->jid,nextchunk->cid,'r'));
            // printTimeSlot(*(newslots.end()-1));
            break;
        }
        else{
            // cout<<"advance: "<<*advance<<", queuesize: "<<readychunks.size()<<endl;
            // for(int i=0;i<readychunks.size();i++)
            //     printJob(&(readychunks.at(i)));
            // cout<<endl<<"AET is: "<<(*nextchunk).aets[core]<<", end_t - t: "<<end_t-t<<", t: "<<t<<endl;
            if((*nextchunk).cid+1==(*nextchunk).job->chunksnum)
                newslots.push_back(Timeslot(*t,*t+elapse,nextchunk->job->tid,nextchunk->job->jid,nextchunk->cid,'e'));
            else
                newslots.push_back(Timeslot(*t,*t+elapse,nextchunk->job->tid,nextchunk->job->jid,nextchunk->cid,'p'));
            // cout<<(*nextchunk).cid<<"*"<<(*nextchunk).job->chunksnum<<endl;
            // worstcaseproj.push_back(Timeslot(slow_tlast,slow_tlast+nextchunk->wcet,(*nextchunk)));
            (*nextchunk).aets[core]=0;
            (*nextchunk1).aet=0;
            //FOR DEBUG DEADLINE MISS   
            #if DM_DEBUG == 1   
            if(*t+elapse>(*nextchunk).job->deadline){
                cout<<DM_count<<" Deadline Miss! RT="<<*t+elapse<<" deadline:"<<(*nextchunk).job->deadline<<endl;
                DM_count++;
            }
            #endif
            // printTimeSlot(*(newslots.end()-1));
            ++(*advance);
            exequeue->finishChunk();
            *running=false;
            *t=*t+elapse;
            #if debug_com1==1
                cout<<"replica "<<core<<"finished task "<<(*nextchunk).tid <<" (WCET"<<nextchunk->wcet<<") at:"<<t<<endl;
            #endif
            *mytlast=*t;
        }
        
    }

    return newslots;
}





#include "LPI.h"
// #include "LPINoCom.h"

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


bool isPIFaulty(ExeQueue *exequeue, JobQueue *readyjobs, int prefix, int max_prog, long* releasetimes, Task *tasks, int* apis, long t, long* tfin_prev_max, bool EDF, int maxChunk, int max_agreement_overhead, Overhead *overhead){
    overhead->numExploredImminent=0;
    long rp=0;
    long budget=0;
    long tpri;
    long additional=(tasknum-readyjobs->Qsize)*max_agreement_overhead;
    int prog=prefix+exequeue->safejobs->get_chunksnum();
    if(readyjobs->Qsize==0 || prog>=max_prog){
        return false;
    }
    long tfin=*tfin_prev_max;
    ChunkData *nextChunk;
    readyjobs->resetpos();
    //Added to fix the error
    // while(tfin-t<=maxChunk && readyjobs->Qsize>0){
    //     //for calculating the algorithm timeing overhead
    //     nextChunk=&(readyjobs->nextJob()->chunksdata->at(readyjobs->nextJob()->firstchunk));
    //     tfin+=(nextChunk->wcet);
    //     if(nextChunk->cid+1==nextChunk->job->chunksnum){
    //         overhead->numMovedJobs++;
    //         exequeue->safejobs->concat_tail(readyjobs->unconcat_head());
    //         additional+=max_agreement_overhead;
    //     }
    //     else{
    //         exequeue->safejobs->push_tail_chunks(readyjobs->firstJob(),nextChunk->cid);
    //         (readyjobs->firstJob()->firstchunk)++;
    //         overhead->numMovedChunks++;
    //     }
    // }

    tfin+=additional;
    int nextWCET;
    long min_slack=99999999999999;
    int im=0;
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
        if(prog+(nextChunk->job->chunksnum - nextChunk->cid)>max_prog)
            break;
        nextWCET=(nextChunk->job->wcet-tasks[nextChunk->job->tid].chunk_starts[nextChunk->cid]);
        budget=min_slack-tfin;
        if(budget<nextWCET){
            return true;
        }
        (overhead->numMovedJobs)++;
        additional+=max_agreement_overhead;
        tfin+=max_agreement_overhead;
        tfin+=nextWCET;
        prog+=(nextChunk->job->chunksnum - nextChunk->cid);
        // exequeue->safejobs->push_tail(readyjobs->nextJob());
        readyjobs->next();
        // readyjobs->pop_head();
    }

    
    int chunkidtocheck;
    if(max_prog>prog){
        chunkidtocheck=(readyjobs->nextJob()->firstchunk)+(max_prog-prog);
        // if(chunkidtocheck<0)
        //     cout<<readyjobs->nextJob()->firstchunk<<" "<<max_prog<<" "<<prog<<endl;
        budget=min_slack-tfin;
        budget=budget-(tasks[readyjobs->nextJob()->tid].chunk_starts[chunkidtocheck]-tasks[readyjobs->nextJob()->tid].chunk_starts[readyjobs->nextJob()->firstchunk]);
    }
    if(budget>=0){
        if(readyjobs->currentpos>0){
            int numtasks=readyjobs->currentpos;
            JobNode *readyfirstnode = readyjobs->firstNode();
            JobNode *newexetail=readyjobs->unconcat_current();
            exequeue->safejobs->concat_tail(readyfirstnode,newexetail,numtasks);
        }

        if(max_prog>prog){
            tfin+=(tasks[readyjobs->firstJob()->tid].chunk_starts[chunkidtocheck]-tasks[readyjobs->firstJob()->tid].chunk_starts[readyjobs->firstJob()->firstchunk]);
            exequeue->safejobs->push_tail_chunks(readyjobs->firstJob(),chunkidtocheck-1);
            overhead->numMovedChunks=chunkidtocheck-readyjobs->firstJob()->firstchunk;
            readyjobs->firstJob()->firstchunk=chunkidtocheck;
        }
    }
    else{
        return true;
    }
     

    *tfin_prev_max=tfin-additional;
    return false;
}



void releaseJobLPI(ExeQueue *exequeue, JobQueue *readyjobs, long* releasetimes, Task *tasks, int* apis, long* tfin_prev_max, long *t,Job *job,bool EDF, int* advance_prefix, int *advance, Packet *packet, int max_agreement_overhead, int maxChunk, vector<int> *agreementoverhead, vector<Overhead> *agreementO){

    int insersion_point_ready=0;
    Overhead overhead;

    // int additional=max_agreement_overhead;
    #if CALCULATE_OVERHEAD == 1
        system_clock::time_point start_t = system_clock::now();
    #endif
    //Normalize by WCP

    int fc=findFastCore(packet->advances,packet->running);
    int max_prog=packet->advances_prefix[fc]+packet->advances[fc]+int(packet->running[fc]);
    //UNCOMMENT
    while(isPIFaulty(exequeue, readyjobs,*advance_prefix, max_prog,releasetimes, tasks, apis,job->release,tfin_prev_max, EDF, maxChunk,max_agreement_overhead,&overhead)){
        cout<<"******************************************Faulty Core Found: "<<fc<<endl;
        cout<<"Faulty found*** at time:"<<t<<endl;
        packet->advances[fc]=-2;
        packet->advances_prefix[fc]=-2;
        // advances[fc]=0;
        fc=findFastCore(packet->advances,packet->running);
        max_prog=packet->advances_prefix[fc]+packet->advances[fc]+int(packet->running[fc]);
    }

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
}




long checkPIBeforeScheduling(ExeQueue *exequeue, JobQueue *readyjobs, int advance, long *min_tr, int *prev_tid, long *releasetimes,Task *tasks,int* apis,long t,bool EDF, long *tfin_prev_max, int scheduling_cal_threashold, int max_agreement_overhead,int maxChunk, Overhead *overhead){

    long rp=0;
    long idle_until=t;
    long tpri;
    overhead->numExploredImminent=0;
    long budget=0;
    int min_slack=999999999;
    int releaseoverhead=0;
    long prev_prio=-1;
    long tfin=*tfin_prev_max;
    int additional=(tasknum-readyjobs->Qsize)*max_agreement_overhead;
    if(exequeue->getExeNode()){
        prev_prio=exequeue->getExeJob()->priority;
    }
    if(exequeue->getChunk()){
        return t;
    }
    ChunkData *nextchunk=&(readyjobs->firstJob()->chunksdata->at(readyjobs->firstJob()->firstchunk));
    // if(advance==0 || tfin-t<=maxChunk){
    //     //for calculating the algorithm timeing overhead
    //     tfin+=(nextchunk->wcet);
    //     if(nextchunk->cid+1==nextchunk->job->chunksnum){
    //         overhead->numMovedJobs=1;
    //         exequeue->safejobs->concat_tail(readyjobs->unconcat_head());
    //     }
    //     else{
    //         exequeue->safejobs->push_tail_chunks(readyjobs->firstJob(),nextchunk->cid);
    //         (readyjobs->firstJob()->firstchunk)++;
    //         overhead->numLastJobChunks=1;
    //         overhead->numMovedChunks=1;
    //     }
    //     *tfin_prev_max=tfin;
    //     return t;
    // }
    tfin+=additional;
    if(*min_tr<tfin+nextchunk->wcet){
        *min_tr=9999999999999999;
        prev_prio=-1;
        *prev_tid=0;
    }
    if(prev_prio<nextchunk->job->priority){
        min_slack=999999999;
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
                    min_slack=max(min(min_slack,apis[i]),0);
                };
            }
            (overhead->numExploredImminent)++;
        }
    }

    budget=(*min_tr)-tfin;
    // int nextWCET=(nextchunk->job->wcet-tasks[nextchunk->job->tid].chunk_starts[nextchunk->cid]);
    // if(budget>=nextWCET){
    //     idle_until=t;
    //     tfin+=nextWCET;
    //     overhead->numMovedJobs=1;
    //     exequeue->safejobs->concat_tail(readyjobs->unconcat_head());
    // }
    if(budget>=nextchunk->wcet){
        overhead->numLastJobChunks=1;
        tfin+=(nextchunk->wcet);
        if(nextchunk->cid+1==nextchunk->job->chunksnum){
            overhead->numMovedJobs=1;
            exequeue->safejobs->concat_tail(readyjobs->unconcat_head());
        }
        else{
            exequeue->safejobs->push_tail_chunks(readyjobs->firstJob(),nextchunk->cid);
            (readyjobs->firstJob()->firstchunk)++;
            overhead->numLastJobChunks=1;
            overhead->numMovedChunks=1;
        }
    }
    else{
        idle_until=tfin+nextchunk->wcet-min_slack;
    }
    *tfin_prev_max=tfin-additional;
    return idle_until;
}


vector<Timeslot> scheduleUntilLPI(ExeQueue *exequeue, JobQueue *readyjobs,bool *running,int *advance, long *releasetimes, Task* tasks, int *apis, long *mytlast,int core, long *t,long end_t,bool EDF, long *tfin_prev_max, int lockindex, int scheduling_cal_threashold, int max_agreement_overhead, vector<int> *schedulingoverhead,int maxChunk, vector<Overhead> *schedulingO){
    int min_api=-1;
    long min_tr=-1;
    int prev_tid=-1;
    vector<Timeslot> newslots;
    long idle_until=0;
    ChunkData *nextchunk;
    int elapse;
    while(*t<end_t){
        if(*t==448157)
            cout<<"HERE SCHEDULING"<<endl;
        if((!exequeue->getChunk() && readyjobs->Qsize==0)||(*advance>=lockindex)){
            break;
        }
        //if the core is idle
        if(*running==false){
            //find the time that we should remain idle until then to don't miss any deadline
            *mytlast=*t;
            Overhead overhead;   
            #if CALCULATE_OVERHEAD == 1
                system_clock::time_point start_t = system_clock::now();
            #endif
            idle_until=checkPIBeforeScheduling(exequeue,readyjobs,*advance,&min_tr,&prev_tid,releasetimes,tasks,apis,*t,EDF,tfin_prev_max,scheduling_cal_threashold,max_agreement_overhead, maxChunk,&overhead);

            #if CALCULATE_OVERHEAD == 1
                system_clock::time_point current_t = system_clock::now();
                auto toverhead = duration_cast<std::chrono::nanoseconds>(current_t - start_t);
                overhead.t_overhead=toverhead.count();
                schedulingO->push_back(overhead);
            #endif
            
            if(idle_until>*t){//Don't change the order with overhead inclusion
                *t=min(end_t,idle_until);
                continue;
            }

            // if(overhead.numExploredImminent+overhead.numLastJobChunks>0){
            //     if(overhead.numExploredImminent+overhead.numLastJobChunks<schedulingoverhead->size())
            //         *t=min(*tfin_prev_max,*t+schedulingoverhead->at(overhead.numExploredImminent+overhead.numLastJobChunks));
            //     else
            //         *t=min(*tfin_prev_max,*t+scheduling_cal_threashold);
            // }
        }
        nextchunk=exequeue->getChunk();
        elapse=(*nextchunk).aets[core];
        if(elapse>(end_t-*t))
        {
            #if debug_com1==1
                cout<<"replica "<<core<<"not finished task "<<(*nextchunk).tid <<" (WCET"<<nextchunk->wcet<<") remaining:"<<(*nextchunk).aets[core]<<" available time: "<<end_t-t<<endl;
            #endif
            elapse=end_t-*t;            
            *running=true;
            (*nextchunk).aets[core]=(*nextchunk).aets[core]-max(elapse,0);
            newslots.push_back(Timeslot(*t,*t+max(elapse,0),nextchunk->job->tid,nextchunk->job->jid,nextchunk->cid,'r'));
            break;
        }
        else{
            if((*nextchunk).cid+1==(*nextchunk).job->chunksnum)
                newslots.push_back(Timeslot(*t,*t+elapse,nextchunk->job->tid,nextchunk->job->jid,nextchunk->cid,'e'));
            else
                newslots.push_back(Timeslot(*t,*t+elapse,nextchunk->job->tid,nextchunk->job->jid,nextchunk->cid,'p'));
            (*nextchunk).aets[core]=0;
            //FOR DEBUG DEADLINE MISS   
            #if DM_DEBUG == 1   
            if(*t+elapse>(*nextchunk).job->deadline){
                cout<<DM_count<<" Deadline Miss! RT="<<*t+elapse<<" deadline:"<<(*nextchunk).job->deadline<<endl;
                DM_count++;
            }
            #endif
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




long getWCP(Chunk *readychunks, int Qstart, int Qsize, int advance, long slow_tlast){
    long wcp=slow_tlast;
    for(int j=Qstart;j<Qstart+Qsize;j++)
        wcp+=readychunks[j].wcet;
    return wcp;
}

void NormalizeByWCP(ExeQueue *exequeue, int*advances,bool *running, int *advance_prefix,long *tfin_prev_max, long *tlast,long Qtfin, int max_agreement_overhead,long event_t){


    int additional=max_agreement_overhead;
    
    if(Qtfin<=event_t){
        normalizeProgress(advances,*advances,advance_prefix);
        exequeue->reset();
        *tfin_prev_max=event_t;
        *tlast=event_t;
        if(*advances<0){
            cout<<"ERROR: Negative advance!"<<endl;
            exit(0);
        }
    }
    // else{
    //     if(*tfin_prev_max==Qtfin){
    //         normalizeProgress(advances,*advances-1,advance_prefix);
    //         exequeue->normalize(*advances-1);
    //     }
    //     else{
    //         normalizeProgress(advances,*advances,advance_prefix);
    //         exequeue->normalize(*advances);
    //     }
    // }

}

void NormalizeBySlowCore(Task* tasks, ExeQueue *exequeue, int*advance,bool *running,int *advance_prefix, long *tfin_prev_max, long *tlast, Packet *packet,long event_t){

    int sc=findSlowCoreLPI(packet->advances,packet->running,packet->tlasts);
    int min_prog=(packet->advances[sc]+packet->advances_prefix[sc])-(*advance_prefix);
    if(min_prog>0){
        // cout<<"min_prog: "<<min_prog<<endl;
        // long tfin_withoutoverhead=exequeue->safejobs->get_wcp_progress(tasks,*advances+int(*running));
        long wcp=exequeue->safejobs->get_wcp(tasks)-exequeue->safejobs->get_wcp_progress(tasks,min_prog);
        long tlast_slow;
        if(packet->running[sc]==false){
            *tlast=event_t;
            tlast_slow=event_t;
        }
        else{
            tlast_slow=packet->tlasts[sc];
        }
        *tfin_prev_max=tlast_slow+wcp;
        normalizeProgress(advance,min_prog,advance_prefix);
        exequeue->normalize(min_prog);
    }

}

long getQtfin(long tfin_prev_max,JobQueue *readyjobs,Task *tasks){
    int nextWCET;
    readyjobs->resetpos();
    while(readyjobs->currentpos < readyjobs->Qsize){
        nextWCET=(readyjobs->nextJob()->wcet - tasks[readyjobs->nextJob()->tid].chunk_starts[readyjobs->nextJob()->firstchunk]);
        tfin_prev_max+=nextWCET;
        readyjobs->next();
    }
    readyjobs->resetpos();
    return tfin_prev_max;

}

int getLockIndex(Task *tasks, ExeQueue *exequeue, long tfin_prev_max, int advance, bool running, long end_t, int timeout){

    long wcpdif=exequeue->safejobs->get_wcp(tasks)-exequeue->safejobs->get_wcp_progress(tasks,advance+running);
    long t_fin=tfin_prev_max-wcpdif;
    if(t_fin>end_t+timeout)
        return advance+running;
    else{
        return advance+running+1;        
    }

}

vector<Timeslot>* schedulerLPI(Job *jobs,Task *tasks,int* apis,int schedulejobnum,int timeout, int maxChunk,bool EDF,vector<int> *schedulingoverhead,vector<int> *agreementoverhead,vector<Overhead> *schedulingO, vector<Overhead> *agreementO){
    vector<Timeslot> *timeslots=new vector<Timeslot>[corenum];
    vector<Timeslot> newtimeslots;
    int scheduling_cal_threashold=*max_element(schedulingoverhead->begin(), schedulingoverhead->end());
    int max_agreement_overhead=*max_element(agreementoverhead->begin(), agreementoverhead->end());
    long infinit=numeric_limits<long>::max();
    long *tfin_prev_max=new long[corenum];
    int *advance_prefix=new int[corenum];
    // if (schedulejobnum<=schedulejobnum)
    //     infinit=jobs[schedulejobnum-1].deadline;
    // else
    //     infinit=jobs[schedulejobnum-1].deadline;
    long *releasetimes=new long[tasknum];
    int pos=0;
    long *tlasts=new long[corenum];
    JobQueue *readyjobs=new JobQueue[corenum];
    ExeQueue *exequeues=new ExeQueue[corenum];
    int start_chunk; 
    int* advances=new int[corenum];
    bool* running=new bool[corenum];
    int *sizeee=new int[corenum];//REMOVE

    Packet received_buffer(advances,advance_prefix,running,tlasts,0,0);
    long *t=new long[corenum];
    for(int i=0;i<corenum;i++){
        t[i]=0;
        advance_prefix[i]=0;
        tfin_prev_max[i]=0;
        running[i]=false;
        advances[i]=0;
        tlasts[i]=0;
    }
    for(int i=0;i<tasknum;i++){
        releasetimes[i]=LONG_MIN;
    }
    
    long next_t=0;
    while(pos<=schedulejobnum){
        if(jobs[pos].tid==11 && jobs[pos].jid==2)
            cout<<"HERE"<<endl;
        if(pos==schedulejobnum)
            next_t=infinit;
        else
            next_t=jobs[pos].release;
    
        for(int i=0;i<corenum;i++){
            if(t[i]<next_t && (exequeues[i].getChunk()!=NULL || readyjobs[i].Qsize>0)){
                newtimeslots=scheduleUntilLPI(&(exequeues[i]),&(readyjobs[i]),&(running[i]),&(advances[i]),releasetimes,tasks,apis,&(tlasts[i]),i,&(t[i]),next_t,EDF,&(tfin_prev_max[i]),jobnum,scheduling_cal_threashold,max_agreement_overhead,schedulingoverhead,maxChunk,schedulingO);
            
                timeslots[i].insert(timeslots[i].end(), newtimeslots.begin(), newtimeslots.end());
                // t[i]=max(t[i],next_t);
            }
        }

        bool communication_flag=false;

        // if(next_t>=60893715)
        //     cout<<"HERE"<<endl;
        for(int i=0;i<corenum;i++){
            long Qtfin=getQtfin(tfin_prev_max[i],&(readyjobs[i]),tasks);
            if(Qtfin<=next_t+timeout){
                NormalizeByWCP(exequeues,&(advances[i]),&(running[i]),&(advance_prefix[i]),&(tfin_prev_max[i]),&(tlasts[i]),Qtfin,max_agreement_overhead,next_t);
            }
            else{
                communication_flag=true;
                int lockindex=getLockIndex(tasks,exequeues,tfin_prev_max[i],advances[i],running[i],next_t,timeout);
                t[i]=max(t[i],next_t);
                if(t[i]<next_t+timeout && (exequeues[i].getChunk()!=NULL || readyjobs[i].Qsize>0)){
                    newtimeslots=scheduleUntilLPI(&(exequeues[i]),&(readyjobs[i]),&(running[i]),&(advances[i]),releasetimes,tasks,apis,&(tlasts[i]),i,&(t[i]),next_t+timeout,EDF,&(tfin_prev_max[i]),lockindex,scheduling_cal_threashold,max_agreement_overhead,schedulingoverhead,maxChunk,schedulingO);
                    timeslots[i].insert(timeslots[i].end(), newtimeslots.begin(), newtimeslots.end());
                }
            }
        }
        received_buffer.update(advances,advance_prefix,running,tlasts,next_t,next_t+timeout);
        if(communication_flag){
            for(int i=0;i<corenum;i++){
                NormalizeBySlowCore(tasks, &(exequeues[i]),&(advances[i]),&(running[i]),&(advance_prefix[i]),&(tfin_prev_max[i]),&(tlasts[i]),&received_buffer,next_t+timeout);
                sizeee[i]=exequeues[i].safejobs->get_chunksnum();
                t[i]=max(t[i],next_t+timeout);
            }
            next_t=next_t+timeout;
        }


        if(pos>=schedulejobnum)
            break;
        // cout<<next_t<<endl;

        while(pos<schedulejobnum && jobs[pos].release<=next_t)
        {
            for(int i=0;i<corenum;i++){
                releaseJobLPI(&(exequeues[i]),&(readyjobs[i]),releasetimes, tasks,  apis ,&(tfin_prev_max[i]) , &(t[i]), jobs[pos].copy(),EDF,&(advance_prefix[i]),&(advances[i]),&received_buffer,max_agreement_overhead, maxChunk,agreementoverhead,agreementO);
                sizeee[i]=exequeues[i].safejobs->get_chunksnum();
                tfin_prev_max[i]+=max_agreement_overhead;
                if(tfin_prev_max[0]!=tfin_prev_max[i]){
                    cout<<"WHAT at t:"<<t[0]<<"! different tfin_max! "<<"tfin0: "<<tfin_prev_max[0]<<" tfin"<<i<<":"<<tfin_prev_max[i]<<endl;
                }
            }
            releasetimes[jobs[pos].tid]=jobs[pos].release;
            pos++;
        
        }

        for(int i=0;i<corenum;i++)
            t[i]=max(t[i],next_t);
    }
    return timeslots;
}

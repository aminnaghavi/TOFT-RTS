#include "LPI.h"

long getWCP(vector<Chunk> *readychunks, int advance, long slow_tlast){
    long wcp=slow_tlast;
    for(int j=0;j<advance;j++)
        wcp+=readychunks->at(j).wcet;
    return wcp;
}

vector<Timeslot>* schedulerLPI(Job *jobs,Task *tasks,int* apis,int schedulejobnum,bool EDF){
    vector<Timeslot> *timeslots=new vector<Timeslot>[corenum];
    vector<Timeslot> newtimeslots;
    long end_t;
    int advance_prefix=0;
    int prev_max_prog=0;
    long slow_tlast=0;
    if (schedulejobnum<=jobnum)
        end_t=jobs[schedulejobnum-1].deadline;
    else
        end_t=jobs[jobnum-1].deadline;
    long *releasetimes=new long[tasknum];
    int pos=0;
    long *tfin=new long[corenum];
    long *tlasts=new long[corenum];
    vector<Chunk> readychunks;
    int* advances=new int[corenum];
    bool* running=new bool[corenum];
    for(int i=0;i<corenum;i++){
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
            if(readychunks.size()>advances[i]){
            #if debug_com1==1
                cout<<endl<<"advance before: "<<advances[i]<<endl;
                cout<<"t:"<<t<<" next_t:"<<next_t<<"wcet: "<<readychunks.at(0).wcet<<" aet["<<i<<"]="<<readychunks.at(0).aets[i]<<endl;
            #endif
            newtimeslots=scheduleUntilLPI(&readychunks,&(running[i]),&(advances[i]),prev_max_prog,releasetimes,tasks,apis,&(tlasts[i]),i,t,next_t,EDF,&(tfin[i]));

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
        NormalizeBySlowCore(&readychunks,advances,running,tlasts,&advance_prefix,&prev_max_prog,&slow_tlast,tfin,next_t);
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

        releaseJobLPI(&readychunks,releasetimes, tasks,  apis,&prev_max_prog,slow_tlast , next_t, jobs[pos],EDF,advances,running);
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

void cal_tfin(vector<Chunk> *readychunks, int*advances,bool *running, long slow_tlast,long *tfin){
    for(int i=0;i<corenum;i++){
        tfin[i]=slow_tlast;
        for(int j=0;j<(advances[i]+int(running[i]));j++)
            tfin[i]+=readychunks->at(j).wcet;
    }
}


void NormalizeBySlowCore(vector<Chunk> *readychunks, int*advances,bool *running, long* tlasts,int *advance_prefix, int *prev_max_prog, long *slow_tlast,long *tfin,long event_t){
        int sc=findSlowCoreLPI(advances,running,tlasts);
        int min_prog=advances[sc];
        normalizeProgresses(advances,min_prog,prev_max_prog,advance_prefix);
        normalizeQueue(readychunks,min_prog);
        (*slow_tlast)=event_t;
        for(int k=0;k<corenum;k++){
            long twcp=event_t;
            for (int i=advances[sc]+int(running[sc]);i<advances[k]+int(running[k]);i++){
                twcp+=readychunks->at(i).wcet;
            }
            if(twcp<tfin[k]){
                tlasts[k]=event_t;
                tfin[k]=twcp;
            }
        }
}




bool isPIFaulty(vector<Chunk> *readychunks, int advance,long *releasetimes,Task *tasks,int* apis,long slow_tlast,long t, bool EDF){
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
    if(advance>readychunks->size())
        return true; //if it is faulty and reports an unreasonable progress
    for(int j=0;j<advance;j++){
        t_fin+=(*readychunks).at(j).wcet;
        for(int i=0;i<tasknum;i++){
            rp=max(t,releasetimes[i]+tasks[i].period);
            if(EDF)
                tpri=rp+tasks[i].deadline;
            else
                tpri=tasks[i].priority;
            if(readychunks->at(j).job->priority<=tpri)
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


int findFastNonFaultyCore(vector<Chunk> *readychunks, int*advances, bool *running, long* releasetimes, Task *tasks, int* apis, long slow_tlast , long t,bool EDF){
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

int findInsersionPointLPI(vector<Chunk> *readychunks, long* releasetimes, Task *tasks, int* apis,int *prev_max_prog, long slow_tlast , long t,Job job,bool EDF,int*advances=NULL,bool* running=NULL)
{
    int fnc=findFastNonFaultyCore(readychunks, advances, running, releasetimes, tasks, apis, slow_tlast , t,EDF);
    *prev_max_prog=max(advances[fnc]+int(running[fnc]),*prev_max_prog);
    int insersion_point=*prev_max_prog;
    while(insersion_point<readychunks->size()){
        if(readychunks->at(insersion_point).job->priority > job.priority)
            break;
        insersion_point++;
    }
    return insersion_point;
}


void releaseJobLPI(vector<Chunk> *readychunks, long* releasetimes, Task *tasks, int* apis,int *prev_max_prog ,long slow_tlast, long t,Job job,bool EDF,int* advances=NULL,bool *running=NULL){
    

    // cout<<sc<<" ------ "<<advances[sc]<<endl;

    int insersion_point=findInsersionPointLPI(readychunks,releasetimes, tasks,  apis, prev_max_prog, slow_tlast , t, job,EDF,advances,running);

    (*readychunks).insert((*readychunks).begin()+insersion_point, job.chunks->begin(), job.chunks->end());

    releasetimes[job.tid]=job.release;

}



long checkPIBeforeScheduling(vector<Chunk> *readychunks, int advance, int *max_agreed_prog, long *min_tr, int *prev_prio, long *releasetimes,Task *tasks,int* apis,long t,bool EDF,long *tfin,vector<Overhead> *schedulingO){
    #if CALCULATE_OVERHEAD == 1
        int chunkcheck=0;
        system_clock::time_point start_t = system_clock::now();
    #endif
    Chunk *nextchunk=&((*readychunks)[advance]);
    long rp=0;
    long idle_until=t;
    long tpri;
    int imminentcount=0;
    long budget=0;
    int min_api=999999999;
    #if debug_com1==1
        cout<<"CheckPIBeforeScheduling!"<<endl;
        cout<<"tlast: "<<tlast<<endl;
        cout<<"wcets:"<<endl;
        for(int j=0;j<advance;j++){
            cout<<(*readychunks).at(j).wcet<<",";
        }
        cout<<endl;
    #endif
    if(advance<*max_agreed_prog){
        //for calculating the algorithm timeing overhead
        (*tfin)+=(nextchunk->wcet);
        #if CALCULATE_OVERHEAD == 1

            system_clock::time_point current_t = system_clock::now();

            auto toverhead = duration_cast<std::chrono::nanoseconds>(current_t - start_t);

            schedulingO->push_back(Overhead(toverhead.count(),imminentcount,0,0));

        #endif
        return t;
    }
    if(advance==0){

        //for calculating the algorithm timeing overhead
        (*tfin)+=(nextchunk->wcet);
        #if CALCULATE_OVERHEAD == 1

            system_clock::time_point current_t = system_clock::now();

            auto toverhead = duration_cast<std::chrono::nanoseconds>(current_t - start_t);

            schedulingO->push_back(Overhead(toverhead.count(),imminentcount,0,0));

        #endif
        
        return t;
    }
    if(*min_tr<*tfin+nextchunk->wcet){
        
        *min_tr=9999999999999999;
        for(int i=0;i<tasknum;i++){
            rp=max(t,releasetimes[i]+tasks[i].period);
            tpri=tasks[i].priority;
            // if(EDF)
            //     tpri=rp+tasks[i].deadline;
            if(nextchunk->job->priority <= tpri)
                break;
            if(tasks[i].id==nextchunk->job->tid)
                continue;

            if(*min_tr>rp+apis[i]){
                *min_tr=rp+apis[i];
                if(((*tfin)+(nextchunk->wcet))>rp+apis[i]){
                    min_api=min(min_api,apis[i]);
                }
            }
            imminentcount+=1;
            
        }
    }
    else if(*prev_prio<nextchunk->job->priority){
        min_api=999999999;
        for(int i=*prev_prio;i<tasknum;i++){
            rp=max(t,releasetimes[i]+tasks[i].period);
            tpri=tasks[i].priority;
            // if(EDF)
            //     tpri=rp+tasks[i].deadline;
            if(nextchunk->job->priority <= tpri)
                break;
            if(tasks[i].id==nextchunk->job->tid)
                continue;
            if(*min_tr>rp+apis[i]){
                *min_tr=rp+apis[i];
                if(((*tfin)+(nextchunk->wcet))>rp+apis[i]){
                    min_api=min(min_api,apis[i]);
                };
            }
            imminentcount++;
        }
    }
    
    budget=(*min_tr)-(*tfin);
    int nextWCET=(nextchunk->job->wcet-tasks[nextchunk->job->tid].chunk_starts[nextchunk->cid]);
    if(budget>=nextWCET){
        idle_until=t;
        *prev_prio=nextchunk->job->priority;
        (*max_agreed_prog)+=((nextchunk->job->chunksnum-nextchunk->cid)-1);
        (*tfin)+=(nextchunk->wcet);
    }
    else if(budget>=nextchunk->wcet){
        idle_until=t;
        *prev_prio=nextchunk->job->priority;
        (*max_agreed_prog)+=1;
        (*tfin)+=(nextchunk->wcet);
        chunkcheck=1;
    }
    else{
        idle_until=(*tfin)+nextchunk->wcet-min_api;
    }
    #if CALCULATE_OVERHEAD == 1
        system_clock::time_point current_t = system_clock::now();
        auto toverhead = duration_cast<std::chrono::nanoseconds>(current_t - start_t);
        schedulingO->push_back(Overhead(toverhead.count(),imminentcount,1,chunkcheck));
    #endif
    return idle_until;
}


long checkPIBeforeScheduling_Notoptimized(vector<Chunk> *readychunks, int advance, int *max_agreed_prog, long *min_rp, int *min_slack, int *prev_prio, long *releasetimes,Task *tasks,int* apis,long t,bool EDF,long *tfin,vector<int> *imminent,vector<Overhead> *schedulingO){
    #if CALCULATE_OVERHEAD == 1
        system_clock::time_point start_t = system_clock::now();
    #endif
    long wcpi;
    Chunk *nextchunk=&((*readychunks)[advance]);
    long rp;
    long idle;
    long idle_until=t;
    long tpri;
    int imminentcount=0;
    #if debug_com1==1
        cout<<"CheckPIBeforeScheduling!"<<endl;
        cout<<"tlast: "<<tlast<<endl;
        cout<<"wcets:"<<endl;
        for(int j=0;j<advance;j++){
            cout<<(*readychunks).at(j).wcet<<",";
        }
        cout<<endl;
    #endif
    if(advance<*max_agreed_prog){
        // (*tfin)+=(nextchunk->wcet);
        #if CALCULATE_OVERHEAD == 1

            system_clock::time_point current_t = system_clock::now();

            auto toverhead = duration_cast<std::chrono::nanoseconds>(current_t - start_t);

            schedulingO->push_back(Overhead(toverhead.count(),imminent->size(),advance,readychunks->size()));

        #endif
        return t;
    }
    if(advance==0){

        // (*tfin)+=(nextchunk->wcet);
        #if CALCULATE_OVERHEAD == 1

            system_clock::time_point current_t = system_clock::now();

            auto toverhead = duration_cast<std::chrono::nanoseconds>(current_t - start_t);

            schedulingO->push_back(Overhead(toverhead.count(),imminent->size(),advance,readychunks->size()));

        #endif
        
        return t;

    }
    for(int i:*imminent){
        rp=max(t,releasetimes[i]+tasks[i].period);
        if(EDF)
            tpri=rp+tasks[i].deadline;
        else
            tpri=tasks[i].priority;
        if(tasks[i].id==nextchunk->job->tid || ((*tfin)+nextchunk->wcet)<rp || nextchunk->job->priority<= tpri)
            continue;
        imminentcount+=1;
        if((*tfin)+nextchunk->wcet-rp-apis[i]>0){
            idle_until=max((*tfin)+nextchunk->wcet-apis[i],idle_until);
        }
    }
    // if (idle_until==t){
    //     (*tfin)+=(nextchunk->wcet);
    // }
    //for calculating the algorithm timeing overhead
    #if CALCULATE_OVERHEAD == 1
        system_clock::time_point current_t = system_clock::now();
        auto toverhead = duration_cast<std::chrono::nanoseconds>(current_t - start_t);
        schedulingO->push_back(Overhead(toverhead.count(),imminent->size(),advance,readychunks->size()));
    #endif
    return idle_until;
}


// long checkPIBeforeScheduling(vector<Chunk> *readychunks, int advance, int max_agreed_prog, long *releasetimes,Task *tasks,int* apis,long tlast,long t,bool EDF,long *tfin){
//     //the function returns the time that the processor should remain idle until that time
//     //readyjobs: is the jobs in the queue
//     //advance: the progress of the core; this number indicates the next task in the queue that need to be executed (or the executing task if running = true)
//     //nextreleasetimes: the time that the last job of each task has been released
//     //tasks: all of the tasks
//     //apis: the api of the tasks
//     //tlast: the time that all of the cores have finished the last task before the agreement time
//     //t: current time
//     //wcpi for each imminnent task for a task i is the maximum time that the task i may be delayed by the slowest core to execute the tasks that are already executed by this core
//     long wcpi;
//     Chunk *nextchunk=&((*readychunks)[advance]);
//     // if(nextjob.tid==39 && nextjob.jid==807)
//     //     cout<<"THIS JOB SHOULD NOT BE EXECUTED"<<endl;
//     long rp;
//     long idle;
//     long idle_until=t;
//     long tpri;
//     if(advance<max_agreed_prog){
//         //for calculating the algorithm timeing overhead
//         return t;
//     }
//     if(advance==0){
//         (*tfin)=(*tfin)+nextchunk->wcet;
//         return t;
//     }
//     //calculating tfin which is the maximum time that it may take for the slowest core to finish the tasks that have been executed by this core
//     //iterating to calculate the wcpi of each task and compare it to its api
//     for(int i=0;i<tasknum;i++){
//         //rp is the next possible releasetime of the imminent task i which is the maximum between the current time and next relesetime of the task
//         rp=max(t,releasetimes[i]+tasks[i].period);
//         if(EDF)
//             tpri=rp+tasks[i].deadline;
//         else
//             tpri=tasks[i].priority;
//         //if the task has less priority than the nextjob in the queue or if tfin is less than the next possible releasetime of the job then we don't need to check wcpi for the task
//         if(((*tfin)+nextchunk->wcet)<rp || tasks[i].id==nextchunk->job->tid || nextchunk->job->priority<= tpri)
//             continue;
//         //for calculating the algorithm timing overhead
//         //this for loop starts from the last executed task in the queue to the begining of the queue or until it reaches a task in the queue which its worst case starting time on the slowest core is less than rp
//         wcpi=(*tfin)-rp;
//         //adding wcet of the next task in the queue (or the portion of the next task that is executed after tfin and rp) and then calculate how much delay do we need in order to not miss any deadlines
//         idle=wcpi+nextchunk->wcet-apis[i];

//         //if the amount of the idle time that we need is possitive we save that idle time and we keep searching until we find the maximum idle_time that we need
//         if(idle>0){
//             idle_until=max(rp+(*tfin)-rp+nextchunk->wcet-apis[i],idle_until);
//         }
//     }
//     if(t>=idle_until)
//         (*tfin)=(*tfin)+nextchunk->wcet;
//     return idle_until;
// }

vector<Timeslot> scheduleUntilLPI(vector<Chunk> *readychunks,bool *running,int *advance,int max_agreed_prog,long *releasetimes, Task* tasks, int *apis, long *mytlast,int core, long t,long end_t,bool EDF,long *tfin,vector<Overhead> *schedulingO){
    int min_api=-1;
    long min_tr=-1;
    int prev_prio=-1;
    vector<Timeslot> newslots;
    long idle_until=0;
    Chunk *nextchunk;
    int elapse;
    // cout<<"core "<<core<<":"<<endl;
    while(t<end_t){
        //FOR DEBUG DEADLINE MISS      
        // if(t==403689600)
        //     cout<<"hey"<<endl;
        // if(t==403899966)
        //     cout<<"END"<<endl;
        if(*advance>=(*readychunks).size()){
            break;
        }
        //next job in the queue
        nextchunk=&((*readychunks).at(*advance));
        //if the core is idle
        if(*running==false){
            //find the time that we should remain idle until then to don't miss any deadline
            *mytlast=t;
            // vector<int> imminent=getImminentTasks(*tfin,tasks,releasetimes,t);
            // #if SORT_IMMINENT == 1
            //     imminent=sortImminents(&imminent,tasks,releasetimes,"PriorityRM"); 
            //     // for(auto &i: imminent)
            //     //     cout<<i<<",";
            //     // cout<<endl;
            // #endif

            // long idle_until2=checkPIBeforeScheduling_Notoptimized(readychunks,*advance,&max_agreed_prog,&min_tr,&min_api,&prev_prio,releasetimes,tasks,apis,t,EDF,tfin,&imminent,schedulingO);    

            idle_until=checkPIBeforeScheduling(readychunks,*advance,&max_agreed_prog,&min_tr,&prev_prio,releasetimes,tasks,apis,t,EDF,tfin,schedulingO);

            // if(idle_until2!=idle_until){
            //     cout<<"Complain"<<endl;
            // }
            // idle_until=t;
            // cout<<"idle_time: "<<idle_until<<endl;
            //if idle_until is bigger than current time we let the core to be idle until next job release (end_t) or until the end of idle_period (idle_until)
            if(idle_until>t){
                t=min(end_t,idle_until);
                continue;
                // cout<<"\n******************************* idle ***********************************\n";
                // cout<<endl<< "normal scheduling: "<<endl;
                // printTimeSlots(newslots);
                // printTimeSlots(worstcaseproj);
            }
        }
        elapse=(*nextchunk).aets[core];
        if(elapse>(end_t-t))
        {
            #if debug_com1==1
                cout<<"replica "<<core<<"not finished task "<<(*nextchunk).tid <<" (WCET"<<nextchunk->wcet<<") remaining:"<<(*nextchunk).aets[core]<<" available time: "<<end_t-t<<endl;
            #endif
            elapse=end_t-t;
            // cout<<endl<<"Preempting--> "<<"AET is: "<<(*nextchunk).aets[core]<<", end_t - t: "<<end_t-t<<", t: "<<t<<endl;
            (*nextchunk).aets[core]=(*nextchunk).aets[core]-elapse;
            *running=true;
            newslots.push_back(Timeslot(t,t+elapse,(*nextchunk),'r'));
            // printTimeSlot(*(newslots.end()-1));
            break;
        }
        else{
            // cout<<"advance: "<<*advance<<", queuesize: "<<readychunks.size()<<endl;
            // for(int i=0;i<readychunks.size();i++)
            //     printJob(&(readychunks.at(i)));
            // cout<<endl<<"AET is: "<<(*nextchunk).aets[core]<<", end_t - t: "<<end_t-t<<", t: "<<t<<endl;
            if((*nextchunk).cid+1==(*nextchunk).job->chunksnum)
                newslots.push_back(Timeslot(t,t+elapse,(*nextchunk),'e'));
            else
                newslots.push_back(Timeslot(t,t+elapse,(*nextchunk),'p'));
            // cout<<(*nextchunk).cid<<"*"<<(*nextchunk).job->chunksnum<<endl;
            // worstcaseproj.push_back(Timeslot(slow_tlast,slow_tlast+nextchunk->wcet,(*nextchunk)));
            (*nextchunk).aets[core]=0;
            //FOR DEBUG DEADLINE MISS   
            #if DM_DEBUG == 1   
            if(t+elapse>(*nextchunk).job->deadline){
                cout<<DM_count<<" Deadline Miss! RT="<<t+elapse<<" deadline:"<<(*nextchunk).job->deadline<<endl;
                DM_count++;
            }
            #endif
            // printTimeSlot(*(newslots.end()-1));
            ++(*advance);
            *running=false;
            t=t+elapse;
            #if debug_com1==1
                cout<<"replica "<<core<<"finished task "<<(*nextchunk).tid <<" (WCET"<<nextchunk->wcet<<") at:"<<t<<endl;
            #endif
            *mytlast=t;
        }
        
    }

    return newslots;
}





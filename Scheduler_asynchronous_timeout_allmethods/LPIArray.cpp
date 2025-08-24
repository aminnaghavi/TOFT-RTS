#include "common.h"
#include "release_common.h"

bool isPIFaulty(vector<ChunkData> *readychunks, int advance,long *releasetimes,Task *tasks,int* apis,long slow_tlast,long t, bool EDF){
    // return false;//FOR DEBUGING
    long wcpi;
    long rp;
    long t_fin=slow_tlast;
    long idle;
    long idle_until=t;
    int api;
    long tpri;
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

long checkPIBeforeScheduling(vector<ChunkData> *readychunks, int advance,long *releasetimes,Task *tasks,int* apis,long tlast,long t,bool EDF,long *tfin){
   //the function returns the time that the processor should remain idle until that time
    //readychunks: is the jobs in the queue
    //advance: the progress of the core; this number indicates the next task in the queue that need to be executed (or the executing task if running = true)
    //releasetimes: the time that the last job of each task has been released
    //tasks: all of the tasks
    //apis: the api of the tasks
    //tlast: the time that all of the cores have finished the last task before the agreement time
    //t: current time
    
    //for calculating the algorithm timeing overhead
    #if CALCULATE_OVERHEAD == 1
        system_clock::time_point start_t = system_clock::now();
    #endif
    //wcpi for each imminnent task for a task i is the maximum time that the task i may be delayed by the slowest core to execute the tasks that are already executed by this core
    long wcpi;
    ChunkData nextchunk=(*readychunks).at(advance);
    // if(nextchunk.tid==39 && nextchunk.jid==807)
    //     cout<<"THIS JOB SHOULD NOT BE EXECUTED"<<endl;
    long rp;
    long t_fin=tlast;
    long idle;
    long idle_until=t;
    long tpri;
    int imminentcount=0;
    if(advance==0){

        //for calculating the algorithm timeing overhead

        #if CALCULATE_OVERHEAD == 1

            system_clock::time_point current_t = system_clock::now();

            auto toverhead = duration_cast<std::chrono::nanoseconds>(current_t - start_t);

            ScheduleO.push_back(ScheduleOverhead(toverhead.count(),advance,0));

        #endif
        (*tfin)+=(nextchunk.wcet);
        return t;

    }
    //calculating t_fin which is the maximum time that it may take for the slowest core to finish the tasks that have been executed by this core
    for(int j=0;j<advance;j++)
        t_fin+=(*readychunks).at(j).wcet;
    //iterating to calculate the wcpi of each task and compare it to its api
    for(int i=0;i<tasknum;i++){
        //rp is the next possible releasetime of the imminent task i which is the maximum between the current time and next relesetime of the task
        rp=max(t,releasetimes[i]+tasks[i].period);
        if(EDF)
            tpri=rp+tasks[i].deadline;
        else
            tpri=tasks[i].priority;
        //if the task has less priority than the nextchunk in the queue or if t_fin is less than the next possible releasetime of the job then we don't need to check wcpi for the task
        if(tasks[i].id==nextchunk.job->tid || ((*tfin)+nextchunk.wcet)<rp || nextchunk.job->priority<= tpri)
            continue;
        //for calculating the algorithm timing overhead
        imminentcount+=1;
        //this for loop starts from the last executed task in the queue to the begining of the queue or until it reaches a task in the queue which its worst case starting time on the slowest core is less than rp
        wcpi=(*tfin)-rp;
        //adding wcet of the next task in the queue (or the portion of the next task that is executed after t_fin and rp) and then calculate how much delay do we need in order to not miss any deadlines
        idle=wcpi+nextchunk.wcet-apis[i];

        //if the amount of the idle time that we need is possitive we save that idle time and we keep searching until we find the maximum idle_time that we need
        if(idle>0){
            idle_until=max(rp+idle,idle_until);
        }
    }
    //for calculating the algorithm timeing overhead
    #if CALCULATE_OVERHEAD == 1
        system_clock::time_point current_t = system_clock::now();
        auto toverhead = duration_cast<std::chrono::nanoseconds>(current_t - start_t);
        ScheduleO.push_back(ScheduleOverhead(toverhead.count(),advance,imminentcount));
    #endif
    if (idle_until==t){
        (*tfin)+=(nextchunk.wcet);
        if(t_fin+nextchunk.wcet!=*tfin){
            cout<<"ERROR"<<endl;
            cout<<"correct t_fin is: "<<t_fin+nextchunk.wcet<<" my tfin is: "<<*tfin<<endl;
        }
    }
    return idle_until;
}


vector<Timeslot> scheduleUntilAmin(vector<ChunkData> *readychunks,bool *running,int *advance,long *releasetimes, Task* tasks, int *apis, long *mytlast,long slow_tlast,int core, long t,long end_t,bool EDF,long *tfin,int lockindex){
    vector<Timeslot> newslots;
    long idle_until=0;
    ChunkData *nextchunk;
    int elapse;
    // cout<<"core "<<core<<":"<<endl;
    while(t<end_t){
        if(t==448157)
            cout<<"HERE SCHEDULING"<<endl;
        //FOR DEBUG DEADLINE MISS      
        // if(t==403689600)
        //     cout<<"hey"<<endl;
        // if(t==403899966)
        //     cout<<"END"<<endl;
        if((*advance>=(*readychunks).size()) || (*advance>=lockindex)){
            break;
        }
        //next job in the queue
        nextchunk=&((*readychunks).at(*advance));
        //if the core is idle
        if(*running==false){
            //find the time that we should remain idle until then to don't miss any deadline
            *mytlast=t;
            idle_until=checkPIBeforeScheduling(readychunks,*advance,releasetimes,tasks,apis,slow_tlast,t,EDF,tfin);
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
            newslots.push_back(Timeslot(t,t+elapse,nextchunk->job->tid,nextchunk->job->jid,nextchunk->cid,'r'));
            // printTimeSlot(*(newslots.end()-1));
            break;
        }
        else{
            // cout<<"advance: "<<*advance<<", queuesize: "<<readychunks.size()<<endl;
            // for(int i=0;i<readychunks.size();i++)
            //     printJob(&(readychunks.at(i)));
            // cout<<endl<<"AET is: "<<(*nextchunk).aets[core]<<", end_t - t: "<<end_t-t<<", t: "<<t<<endl;
            if((*nextchunk).cid+1>=(*nextchunk).job->chunksnum)
                newslots.push_back(Timeslot(t,t+elapse,nextchunk->job->tid,nextchunk->job->jid,nextchunk->cid,'e'));
            else
                newslots.push_back(Timeslot(t,t+elapse,nextchunk->job->tid,nextchunk->job->jid,nextchunk->cid,'p'));
            // worstcaseproj.push_back(Timeslot(slow_tlast,slow_tlast+nextchunk->wcet,(*nextchunk)));
            (*nextchunk).aets[core]=0;
            //FOR DEBUG DEADLINE MISS   
            #if DM_DEBUG == 1   
            if(t+elapse>(*nextchunk).job->deadline){
                cout<<DM_count<<" Deadline Miss ON CORE"<<core<<"! Job "<<nextchunk->job->tid<<","<<nextchunk->job->jid<<" RT="<<t+elapse<<" deadline:"<<nextchunk->job->deadline<<endl;
                DM_count++;
                // exit(0);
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

int findSlowCoreAmin(int *advances,bool *running,long *tlasts){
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

int findFastNonFaultyCore(vector<ChunkData> *readychunks, int*advances, bool *running, long* releasetimes, Task *tasks, int* apis, long slow_tlast , long t,bool EDF){
    int *cadvances=new int[corenum];
    for(int i=0;i<corenum;i++)
        cadvances[i]=advances[i];
    int fc=findFastCore(cadvances,running);
    int max_prog=cadvances[fc]+int(running[fc]);
    //UNCOMMENT
    while(isPIFaulty(readychunks,max_prog,releasetimes,tasks,apis,slow_tlast,t,EDF)){
        cout<<"******************************************Faulty Core Found: "<<fc<<endl;
        cout<<"Faulty found*** at time:"<<t<<endl;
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

int findInsersionPointAmin(vector<ChunkData> *readychunks, long* releasetimes, Task *tasks, int* apis,int *prev_max_prog, long slow_tlast , long t,Job *job,bool EDF,int*advances=NULL,bool* running=NULL)
{
    int fnc=findFastNonFaultyCore(readychunks, advances, running, releasetimes, tasks, apis, slow_tlast , t,EDF);
    *prev_max_prog=max(advances[fnc]+int(running[fnc]),*prev_max_prog);
    int insersion_point=*prev_max_prog;
    while(insersion_point<readychunks->size()){
        if(readychunks->at(insersion_point).job->priority>job->priority)
            break;
        insersion_point++;
    }
    return insersion_point;
}


void releaseJobAmin(vector<ChunkData> *readychunks, long* releasetimes, Task *tasks, int* apis,int *prev_max_prog ,long *slow_tlast, long t,Job *job,bool EDF,int*advances=NULL,bool *running=NULL){
    

    // cout<<sc<<" ------ "<<advances[sc]<<endl;

    int insersion_point=findInsersionPointAmin(readychunks,releasetimes, tasks,  apis, prev_max_prog, *slow_tlast , t, job,EDF,advances,running);
    
    (*readychunks).insert((*readychunks).begin()+insersion_point, job->chunksdata->begin(), job->chunksdata->end());

    releasetimes[job->tid]=job->release;

}


void NormalizeByWCP(vector<ChunkData> *readychunks, int*advances,bool *running, long* tlasts, int *prev_max_prog, long *slow_tlast,long *tfin, long Qfin,long event_t){
    long wcp=*slow_tlast;
    int progwcp=readychunks->size();
    #if debug_com1==1
        cout<<"wcp before:"<<wcp<<endl;
    #endif
    for(int j=0;j<readychunks->size();j++){
        #if debug_com1==1
            cout<<"WCET"<<readychunks->at(j).wcet<<endl;
        #endif
        if(wcp+readychunks->at(j).wcet>event_t){
            progwcp=j;
            break;
        }
        wcp+=(readychunks->at(j).wcet);
    }
    #if debug_com1==1
    cout<<"wcp:"<<wcp<<" event_t:"<<event_t<<endl;
    cout<<"progwcp:"<<progwcp<<" size"<<readychunks->size()<<endl;
    #endif
    if(progwcp>0){
        *slow_tlast=wcp;
        normalizeProgresses(advances,progwcp,prev_max_prog);
        normalizeQueue(readychunks,progwcp);
        for(int i=0;i<corenum;i++){
            if(advances[i]<0){
                cout<<"ERROR: Negative advance!"<<endl;
                exit(0);
                }
        }
    }
    if(readychunks->size()==0){
        for(int i=0;i<corenum;i++)
            tlasts[i]=event_t;
        *slow_tlast=event_t;
    }
    for(int i=0;i<corenum;i++){
        tfin[i]=(*slow_tlast);
        for(int j=0;j<(advances[i]+int(running[i]));j++)
            tfin[i]+=readychunks->at(j).wcet;
    }


}


void NormalizeBySlowCore(vector<ChunkData> *readychunks, int*advances,bool *running, long* tlasts, int *prev_max_prog, long *slow_tlast,long *tfin,long event_t){
        int sc=findSlowCoreAmin(advances,running,tlasts);
        int min_prog=advances[sc];
        normalizeProgresses(advances,min_prog,prev_max_prog);
        normalizeQueue(readychunks,min_prog);

        // bool idle=true;
        // for(int i=0;i<corenum;i++){
        //     if(running[i]){
        //         idle=false;
        //         break;
        //     }
        // }
        // for(int i=0;i<corenum;i++){
        //     if(advances[i]==readychunks->size()){
        //         tlasts[i]=event_t;
        //     }
        // }
        if(running[sc]==false){
            for(int i=0;i<corenum;i++){
                tlasts[i]=event_t;
            }
            *slow_tlast=event_t;
        }
        else{
            #if debug_com1==1
            cout<<"sc: "<<sc<<" tlasts:"<<tlasts[0]<<","<<tlasts[1]<<","<<tlasts[2]<<endl;
            cout<<" runnings:"<<running[0]<<","<<running[1]<<","<<running[2]<<endl;
            if(readychunks->size()>0){
                cout<<"wcet of next:"<<readychunks->at(0).aets[0]<<","<<readychunks->at(0).aets[1]<<","<<readychunks->at(0).aets[2]<<endl;
            }
            #endif
            *slow_tlast=tlasts[sc];
        }
        for(int i=0;i<corenum;i++){
            tfin[i]=(*slow_tlast);
            for(int j=0;j<(advances[i]+int(running[i]));j++)
                tfin[i]+=readychunks->at(j).wcet;
        }
        //Computing slow_tlast when all cores are idle
}


int getLockIndex(vector<ChunkData> *readychunks,bool running,int advance,long slow_tlast, long end_t, int timeout){
    long t_fin=slow_tlast;
    // if(advance+running>=readychunks->size())
    //     return advance;
    for(int j=0;j<advance+running;j++)
        t_fin+=(*readychunks).at(j).wcet;
    if(t_fin>end_t+timeout)
        return advance+running;
    else{
        // cout<<"----------------------------------------HERE----------------------------------"<<endl;
        return advance+running+1;        
    }
}

long getQtfin(vector<ChunkData> *readychunks,long slow_tlast){
    long t_fin=slow_tlast;
    for(int j=0;j<readychunks->size();j++)
    {
        t_fin+=(*readychunks).at(j).wcet;
    }
    return t_fin;

}

vector<Timeslot>* schedulerAmin(Job *jobs,Task *tasks,int* apis,int schedulejobnum,int timeout,bool EDF){
    vector<Timeslot> *timeslots=new vector<Timeslot>[corenum];
    vector<Timeslot> newtimeslots;
    long end_t;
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
    vector<ChunkData> readychunks;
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
        if(jobs[pos].tid==11 && jobs[pos].jid==2)
            cout<<"HERE"<<endl;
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
            newtimeslots=scheduleUntilAmin(&readychunks,&(running[i]),&(advances[i]),releasetimes,tasks,apis,&(tlasts[i]),slow_tlast,i,t,next_t,EDF,&(tfin[i]),jobnum);

            // cout<<endl<<"advance after: "<<advances[i]<<endl;
        
            timeslots[i].insert(timeslots[i].end(), newtimeslots.begin(), newtimeslots.end());
            }
        }
        long Qtfin=getQtfin(&readychunks,slow_tlast);
        if(Qtfin<=next_t+timeout){
            // cout<<"HERE--------------- at time:"<<next_t<<endl;
            NormalizeByWCP(&readychunks,advances,running,tlasts,&prev_max_prog,&slow_tlast,tfin,Qtfin,next_t);
        }
        else{
            for(int i=0;i<corenum;i++){
                int lockindex=getLockIndex(&readychunks,running[i],advances[i],slow_tlast,next_t,timeout);
                if(readychunks.size()>advances[i]){
                    newtimeslots=scheduleUntilAmin(&readychunks,&(running[i]),&(advances[i]),releasetimes,tasks,apis,&(tlasts[i]),slow_tlast,i,next_t,next_t+timeout,EDF,&(tfin[i]),lockindex);       
                    timeslots[i].insert(timeslots[i].end(), newtimeslots.begin(), newtimeslots.end());
                }
            }
            next_t=next_t+timeout;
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
            NormalizeBySlowCore(&readychunks,advances,running,tlasts,&prev_max_prog,&slow_tlast,tfin,next_t);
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
        }
        if(jobs[pos].tid==11 && jobs[pos].jid==2)
            cout<<"HERE"<<endl;

        while(pos<jobnum && jobs[pos].release<=next_t)
        {
        // cout<<"time: "<<next_t<<endl;
        releaseJobAmin(&readychunks,releasetimes, tasks,  apis,&prev_max_prog,&slow_tlast , next_t, jobs[pos].copy(),EDF,advances,running);
        pos++;
        
        }

        t=min(end_t,next_t);
    }
    return timeslots;
}
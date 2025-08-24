#include "LPIIdleCom.h"
#include "LPINoCom.h"
#include "LPI.h"

vector<Timeslot> scheduleUntilLPI2(vector<Chunk> *readychunks,bool *running, bool *idle,int *advance,int max_agreed_prog,long *releasetimes, Task* tasks, int *apis, long *mytlast,long slow_tlast,int core, long *t,long *next_t,bool EDF,long *tfin){
    vector<Timeslot> newslots;
    long idle_until=0;
    Chunk *nextchunk;
    int elapse;
    // cout<<"core "<<core<<":"<<endl;
    while(*t<*next_t){
        //FOR DEBUG DEADLINE MISS      
        // if(t==403689600)
        //     cout<<"hey"<<endl;
        // if(t==403899966)
        //     cout<<"END"<<endl;
        if(*advance>=(*readychunks).size()){
            *t=*next_t;
            break;
        }
        //next job in the queue
        nextchunk=&((*readychunks).at(*advance));
        //if the core is idle
        if(*running==false){
            //find the time that we should remain idle until then to don't miss any deadline
            vector<int> imminent=getImminentTasks(*tfin,tasks,releasetimes,*t);
            idle_until=checkPIBeforeScheduling(readychunks,*advance,max_agreed_prog,releasetimes,tasks,apis,*t,EDF,tfin,&imminent);
            // idle_until=t;
            // cout<<"idle_time: "<<idle_until<<endl;
            //if idle_until is bigger than current time we let the core to be idle until next job release (*next_t) or until the end of idle_period (idle_until)
            if(idle_until>*t){
                *next_t=min(*next_t,idle_until);
                if(*idle==false){
                    *idle=true;
                }
                else
                {
                    *t=*next_t;
                }
                break;
                // continue;
                // cout<<"\n******************************* idle ***********************************\n";
                // cout<<endl<< "normal scheduling: "<<endl;
                // printTimeSlots(newslots);
                // printTimeSlots(worstcaseproj);
            }
        }
        elapse=(*nextchunk).aets[core];
        if(elapse>(*next_t-*t))
        {
            *idle=false;
            #if debug_com1==1
                cout<<"replica "<<core<<"not finished task "<<(*nextchunk).tid <<" (WCET"<<nextchunk->wcet<<") remaining:"<<(*nextchunk).aets[core]<<" available time: "<<*next_t-*t<<endl;
            #endif
            elapse=*next_t-*t;
            // cout<<endl<<"Preempting--> "<<"AET is: "<<(*nextchunk).aets[core]<<", *next_t - *t: "<<*next_t-*t<<", *t: "<<*t<<endl;
            (*nextchunk).aets[core]=(*nextchunk).aets[core]-elapse;
            *running=true;
            newslots.push_back(Timeslot(*t,*t+elapse,(*nextchunk),'r',slow_tlast));
            *t=*t+elapse;
            // printTimeSlot(*(newslots.end()-1));
            break;
        }
        else{
            // cout<<"advance: "<<*advance<<", queuesize: "<<readychunks.size()<<endl;
            // for(int i=0;i<readychunks.size();i++)
            //     printJob(&(readychunks.at(i)));
            // cout<<endl<<"AET is: "<<(*nextchunk).aets[core]<<", *next_t - *t: "<<*next_t-*t<<", *t: "<<*t<<endl;
            *idle=false;
            if((*nextchunk).cid+1==(*nextchunk).job->chunksnum)
                newslots.push_back(Timeslot(*t,*t+elapse,(*nextchunk),'e',slow_tlast));
            else
                newslots.push_back(Timeslot(*t,*t+elapse,(*nextchunk),'p',slow_tlast));
            // worstcaseproj.push_back(Timeslot(slow_tlast,slow_tlast+nextchunk->wcet,(*nextchunk)));
            (*nextchunk).aets[core]=0;
            //FOR DEBUG DEADLINE MISS   
            #if DM_DEBUG == 1   
            if(*t+elapse>(*nextchunk).job->deadline){
                cout<<DM_count<<" Deadline Miss! RT="<<*t+elapse<<" deadline:"<<(*nextchunk).job->deadline<<endl;
                DM_count++;
                // exit(0);
            }
            #endif
            // printTimeSlot(*(newslots.end()-1));
            ++(*advance);
            *running=false;
            *t=*t+elapse;
            #if debug_com1==1
                cout<<"replica "<<core<<"finished task "<<(*nextchunk).tid <<" (WCET"<<nextchunk->wcet<<") at:"<<*t<<endl;
            #endif
            *mytlast=*t;
        }
    }

    return newslots;
}

vector<Timeslot>* schedulerLPIIdleCom(Job *jobs,Task *tasks,int* apis,int schedulejobnum, bool EDF){
    vector<Timeslot> *timeslots=new vector<Timeslot>[corenum];
    vector<Timeslot> newtimeslots;
    long end_t;
    int prev_max_prog=0;
    long tfin_prev_max=0;
    int advance_prefix=0;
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
    bool* idle=new bool[corenum];
    long* t=new long[corenum];
    long* next_t=new long[corenum];
    long event_t=0;
    for(int i=0;i<corenum;i++){
        running[i]=false;
        idle[i]=false;
        advances[i]=0;
        tlasts[i]=0;
        tfin[i]=0;
        next_t[i]=0;
        t[i]=0;
    }
    for(int i=0;i<tasknum;i++){
        releasetimes[i]=LONG_MIN;
    }
    bool all_idle=true;//to count all_idle
    long idle_start=0;
    #if Calculate_Idle==1
        int num_idle=0;
        vector<IdleTime> idletimes;
    #endif
    bool done=false;
    while(t[0]<end_t){
        if(pos>=jobnum){
            event_t=end_t;
        }
        else{
            event_t=jobs[pos].release;
        }
        for(int i=0;i<corenum;i++){
            next_t[i]=event_t;
        }
        done=false;
        while(!done){
            done=true;
            all_idle=true;//to count all_idle
            idle_start=0;
            for(int i=0;i<corenum;i++){
                if(readychunks.size()>advances[i]){
                    #if debug_com1==1
                        cout<<endl<<"advance before: "<<advances[i]<<endl;
                        cout<<"t:"<<t<<" next_t:"<<next_t<<"wcet: "<<readychunks.at(0).wcet<<" aet["<<i<<"]="<<readychunks.at(0).aets[i]<<endl;
                    #endif
                    if(t[i]<next_t[i]){
                        newtimeslots=scheduleUntilLPI2(&readychunks,&(running[i]),&(idle[i]),&(advances[i]),prev_max_prog,releasetimes,tasks,apis,&(tlasts[i]),slow_tlast,i,&(t[i]),&(next_t[i]),EDF,&(tfin[i]));
                        timeslots[i].insert(timeslots[i].end(), newtimeslots.begin(), newtimeslots.end());
                    }
                    if(idle[i]==false /*|| running[i]==true || advances[i]==readychunks.size()*/){
                        all_idle=false;
                    }
                    else if(idle_start<t[i]){
                        idle_start=t[i];
                    }
                    // cout<<endl<<"advance after: "<<advances[i]<<endl;
                }
                else{
                    all_idle=false;
                }
            }
            if(all_idle==true){
                NormalizeBySlowCore(&readychunks,advances,running,tlasts,&advance_prefix,&prev_max_prog,&slow_tlast,tfin,idle_start);
                for(int i=0;i<corenum;i++){
                    idle[i]=false;
                    t[i]=idle_start;
                }
                #if Calculate_Idle==1
                    num_idle++;
                    cout<<num_idle<<" all idle- from time:"<<idle_start<<" to time:"<<idle_end<<endl;
                    idletimes.push_back(IdleTime(idle_start,idle_end));
                #endif
            }
            else{
                for(int i=0;i<corenum;i++){
                    t[i]=next_t[i];
                }
            }
            for(int i=0;i<corenum;i++){
                next_t[i]=event_t;
                if(t[i]<event_t)
                    done=false;
            }
        }
        //Computing slow_tlast for releaseJob
        #if debug_com1==1
        cout<<"before before at time:"<<t[0]<<" next_t is:"<<event_t<<" slowest tlast is:"<<slow_tlast<<endl;
        for(int i=0;i<corenum;i++){
            cout<<"advance "<<i<<": "<<advances[i]<<" running "<<i<<": "<<running[i]<<" idle "<<i<<": "<<idle[i]<<endl;
        }
        #endif
        NormalizeByWCP(&readychunks,advances,running,&advance_prefix,&prev_max_prog,&tfin_prev_max,tfin,event_t);
        #if debug_com1==1
        cout<<"before: size of readyqueue:"<<readychunks.size()<<endl;
        for(int i=0;i<corenum;i++){
            cout<<"advance "<<i<<" :"<<advances[i]<<" running "<<i<<": "<<running[i]<<endl;
        }
        #endif

        while(pos<jobnum && jobs[pos].release<=event_t)
        {

        releaseJobLPINoCom(&readychunks,releasetimes, tasks,  apis,&prev_max_prog,&tfin_prev_max,tfin , event_t, jobs[pos],EDF,advances,running);
        pos++;
        
        }
        for(int i=0;i<corenum;i++)
            t[i]=min(end_t,event_t);
    }
    #if Calculate_Idle==1
        printIdlesInFile(&idletimes,"idles");
    #endif
    return timeslots;
}
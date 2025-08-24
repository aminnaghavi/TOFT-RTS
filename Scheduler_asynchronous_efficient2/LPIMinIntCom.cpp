#include "LPIMinIntCom.h"
#include "LPINoCom.h"

vector<Timeslot>* schedulerLPIMinIntCom(Job *jobs,Task *tasks,int* apis,int schedulejobnum,long minint_com,bool EDF){
    vector<Timeslot> *timeslots=new vector<Timeslot>[corenum];
    vector<Timeslot> newtimeslots;
    long end_t;
    int prev_max_prog=0;
    int advance_prefix=0;
    long slow_tlast=0;
    long lastcom=-1000000000;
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
            newtimeslots=scheduleUntilLPI(&readychunks,&(running[i]),&(advances[i]),releasetimes,tasks,apis,&(tlasts[i]),slow_tlast,i,t,next_t,EDF,&(tfin[i]));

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
        NormalizeByWCP(&readychunks,advances,running,tlasts,&advance_prefix,&prev_max_prog,&slow_tlast,tfin,next_t);
        #if debug_com1==1
        cout<<"before: size of readyqueue:"<<readychunks.size()<<endl;
        for(int i=0;i<corenum;i++){
            cout<<"advance "<<i<<" :"<<advances[i]<<" running "<<i<<": "<<running[i]<<endl;
        }
        #endif
        if(next_t-lastcom>=minint_com){
            lastcom=next_t;
            NormalizeBySlowCore(&readychunks,advances,running,tlasts,&advance_prefix,&prev_max_prog,&slow_tlast,tfin,next_t);
            #if debug_com1==1
            cout<<"Normalize by SLOW"<<endl;
            #endif
            
        }
        #if debug_com1==1
        else{
            cout<<"next_t-lastcom: "<<next_t-lastcom<<" minint_com: "<<minint_com<<endl;
        }
        #endif
        #if debug_com1==1
        cout<<"after: size of readyqueue:"<<readychunks.size()<<endl;
        for(int i=0;i<corenum;i++){
            cout<<"advance "<<i<<" :"<<advances[i]<<" running "<<i<<": "<<running[i]<<endl;
        }
        #endif
        // for(int i=0;i<corenum;i++)
        //     cout<<"time "<< t<<" core "<<i<<" tlast="<<tlasts[i]<<endl;
        // cout<<endl;
        // sleep(1);

        while(pos<jobnum && jobs[pos].release<=next_t)
        {

        releaseJobLPINoCom(&readychunks,releasetimes, tasks,  apis,&prev_max_prog,&slow_tlast , next_t, jobs[pos],EDF,advances,running);
        pos++;
        
        }

        t=min(end_t,next_t);
    }
    return timeslots;
}
#include "LPIAttack.h"
#include "Rodrigues.h"
#include "LPI.h"

void NormalizeBySlowCoreAttack(vector<Chunk> *readychunkshealthy,vector<Chunk> *readychunksfaulty,int first_healthy,int last_healthy, int*advances,bool *running, long* tlasts,int *advance_prefix, int *prev_max_prog, long *slow_tlast,long *tfin,long event_t){
        int sc=findSlowCoreLPI(advances,running,tlasts);
        int min_prog=advances[sc];
        normalizeProgresses(advances,min_prog,prev_max_prog,advance_prefix);
        normalizeQueue(readychunkshealthy,min_prog);
        normalizeQueue(readychunksfaulty,min_prog);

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
            *slow_tlast=max(*slow_tlast,tlasts[sc]);
        }
        for(int i=first_healthy;i<=last_healthy;i++){
            tfin[i]=(*slow_tlast);
            for(int j=0;j<(advances[i]+int(running[i]));j++)
                tfin[i]+=readychunkshealthy->at(j).wcet;
        }
        //Computing slow_tlast when all cores are idle
}

vector<Timeslot>* schedulerLPIAttack(Job *fjobs,Task *tasks,int* apis,int schedulejobnum,bool EDF){
    vector<Timeslot> *timeslots=new vector<Timeslot>[corenum];
    vector<Timeslot> newtimeslots;
    int prev_max_prog=0;
    int advance_prefix=0;
    Job *jobs=copyJobs(fjobs);
    for (int i=0;i<schedulejobnum;i++){
        for (auto & chunk: *(jobs[i].chunks)){
            for(int j=0;j<corenum/2;j++){
                // cout<<"current aet: "<<jobs[i].aets[j]<<" bcet: "<<tasks[fjobs[i].tid].bcet<<endl;
                chunk.aets[j]=1;
            }
        }
    }
    long end_t;
    if (schedulejobnum<=jobnum)
        end_t=jobs[schedulejobnum-1].deadline;
    else
        end_t=jobs[jobnum-1].deadline;
    long *releasetimes=new long[tasknum];
    int pos=0;
    long *tfin=new long[corenum];
    int min_prog,sc;
    long slow_tlast=0;
    long *tlasts=new long[corenum];
    vector<Chunk> readychunksLPI;
    vector<Chunk> readychunksrodriguez;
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

        for(int i=0;i<corenum/2;i++){
            if(readychunksrodriguez.size()>advances[i]){
            // cout<<endl<<"advance before: "<<advances[i]<<endl;
            newtimeslots=scheduleUntilRodriguez(&readychunksrodriguez,&(running[i]),&(advances[i]),i,t,next_t);

            // cout<<endl<<"time t"<<t<<" advance after faulty: "<<advances[i]<<endl;
        
            timeslots[i].insert(timeslots[i].end(), newtimeslots.begin(), newtimeslots.end());
            }
        }

        for(int i=corenum/2;i<corenum;i++){
            if(readychunksLPI.size()>advances[i]){
            // cout<<endl<<"advance before: "<<advances[i]<<endl;
            newtimeslots=scheduleUntilLPI(&readychunksLPI,&(running[i]),&(advances[i]),releasetimes,tasks,apis,&(tlasts[i]),slow_tlast,i,t,next_t,EDF,&(tfin[i]));

            // cout<<endl<<"time t"<<t<<" advance after healthy: "<<advances[i]<<endl;
        
            timeslots[i].insert(timeslots[i].end(), newtimeslots.begin(), newtimeslots.end());
            }
        }
        
        // cout<<"slow_tlast:"<<slow_tlast<<endl;
        NormalizeBySlowCoreAttack(&readychunksLPI,&readychunksrodriguez,corenum/2,corenum-1,advances,running,tlasts,&advance_prefix,&prev_max_prog,&slow_tlast,tfin,next_t);

        while(pos<jobnum && jobs[pos].release<=next_t)
        {

        releaseJobLPI(&readychunksLPI,releasetimes, tasks,  apis,&prev_max_prog,&slow_tlast , next_t, jobs[pos],EDF,advances,running);
        releaseJobRodriguez(&readychunksrodriguez,advances,running, jobs[pos]);
        pos++;
        
        }

        t=min(end_t,next_t);
    }
    return timeslots;
}
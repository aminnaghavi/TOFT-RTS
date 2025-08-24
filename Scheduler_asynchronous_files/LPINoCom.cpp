#include "LPINoCom.h"
#include "LPI.h"

int findLastAllowedProgress(vector<Chunk> *readychunks, long* releasetimes, Task *tasks, int* apis, long slow_tlast , long t,bool EDF){
    long wcpi;
    long rp;
    long t_fin=slow_tlast;
    long idle;
    int api;
    long tpri;
    int inp=readychunks->size();
    bool slackviolation=false;
    if(readychunks->size()<=1)
        return readychunks->size(); //if it was just one task ahead of the slow core
    for(int j=0;j<readychunks->size();j++){
        slackviolation=false;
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
                slackviolation=true;
                break;
            }
        }
        if(slackviolation){
            inp=j;
            break;
        }
    }
return inp;
}

int findInsersionPointLPINoCom(vector<Chunk> *readychunks, long* releasetimes, Task *tasks, int* apis,int *prev_max_prog, long slow_tlast , long t,Job job,bool EDF,int*advances,bool* running)
{
    // int fc=findFastCore(advances,running);
    // int LAP=advances[fc]+int(running[fc]);
    // cout<<"LAP: "<<LAP<<endl;
    // cout<<"size: "<<readychunks->size()<<endl;
    int LAP=findLastAllowedProgress(readychunks,  releasetimes, tasks, apis, slow_tlast , t,EDF);
    *prev_max_prog=max(LAP,*prev_max_prog);
    int insersion_point=*prev_max_prog;
    while(insersion_point<readychunks->size()){
        if(readychunks->at(insersion_point).job->priority>job.priority)
            break;
        insersion_point++;
    }
    return insersion_point;
}




void releaseJobLPINoCom(vector<Chunk> *readychunks, long* releasetimes, Task *tasks, int* apis,int *prev_max_prog ,long *slow_tlast, long t,Job job,bool EDF,int*advances,bool *running){
    

    // cout<<sc<<" ------ "<<advances[sc]<<endl;

    int insersion_point=findInsersionPointLPINoCom(readychunks,releasetimes, tasks,  apis, prev_max_prog, *slow_tlast , t, job,EDF,advances,running);
    
    (*readychunks).insert((*readychunks).begin()+insersion_point, job.chunks->begin(), job.chunks->end());

    releasetimes[job.tid]=job.release;

}


void NormalizeByWCP(vector<Chunk> *readychunks, int*advances,bool *running, long* tlasts, int *advance_prefix, int *prev_max_prog, long *slow_tlast,long *tfin,long event_t){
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
        normalizeProgresses(advances,progwcp,prev_max_prog,advance_prefix);
        normalizeQueue(readychunks,progwcp);
        for(int i=0;i<corenum;i++){
            if(advances[i]<0){
                cout<<"ERROR: Negative advance!"<<endl;
                exit(0);
                }
        }
    }
    if(readychunks->size()==0){
        *slow_tlast=event_t;
    }
    for(int i=0;i<corenum;i++){
        tfin[i]=getWCP(readychunks,advances[i]+int(running[i]),*slow_tlast);
    }


}

vector<Timeslot>* schedulerLPINoCom(Job *jobs,Task *tasks,int* apis,int schedulejobnum,bool EDF){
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
            cout<<"advance "<<i<<" :"<<advances[i]<<endl;
        }
        #endif
        // NormalizeBySlowCore(&readychunks,advances,running,tlasts,&prev_max_prog,&slow_tlast,tfin,next_t);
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

        releaseJobLPINoCom(&readychunks,releasetimes, tasks,  apis,&prev_max_prog,&slow_tlast , next_t, jobs[pos],EDF,advances,running);
        pos++;
        
        }

        t=min(end_t,next_t);
    }
    return timeslots;
}
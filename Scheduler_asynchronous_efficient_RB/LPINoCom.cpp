#include "LPINoCom.h"
#include "LPI.h"


tuple<int,int> findLastAllowedProgress(ChunkBuffer *readychunks, JobQueue *readyjobs, long* releasetimes, Task *tasks, int* apis, long tfin, long t,int prev_max_prog, long* tfin_prev_max, bool EDF,int advance,bool running,vector<Overhead> *agreementO){
    int imminentcount=0;
    #if CALCULATE_OVERHEAD == 1
        int NumExploredTasks=0;
        system_clock::time_point start_t = system_clock::now();
    #endif
    long rp=0;
    long budget=0;
    long tpri;
    int NFBase=max(advance+int(running),prev_max_prog);
    int LNF=NFBase;

    if(readychunks->Qsize==0){
        #if CALCULATE_OVERHEAD == 1

            system_clock::time_point current_t = system_clock::now();

            auto toverhead = duration_cast<std::chrono::nanoseconds>(current_t - start_t);

            agreementO->push_back(Overhead(toverhead.count(),0,0,0));

        #endif
        return {0,0};
    }
    
    tfin=max(tfin,*tfin_prev_max);

    int nextWCET;
    long min_slack=99999999999999;
    int im=0;
    while(LNF<readychunks->Qsize){

        while(im<tasknum){
            rp=max(t,releasetimes[im]+tasks[im].period);
            tpri=tasks[im].priority;
            // if(EDF)
            //     tpri=rp+tasks[im].deadline;
            if(tpri<readychunks->getChunk(LNF)->job->priority){
                if(rp+apis[im]<min_slack){
                    min_slack=rp+apis[im];
                }
                im++;
                imminentcount++;
            }
            else{
                break;
            }
        }
        nextWCET=(readychunks->getChunk(LNF)->job->wcet-tasks[readychunks->getChunk(LNF)->job->tid].chunk_starts[readychunks->getChunk(LNF)->cid]);
        budget=min_slack-tfin;
        if(budget<nextWCET){
            break;
        }
        tfin+=nextWCET;
        LNF+=(readychunks->getChunk(LNF)->job->chunksnum-readychunks->getChunk(LNF)->cid);
        NumExploredTasks++;

    }
    int taskLNF=LNF;
    if(LNF<readychunks->Qsize){
        int endOfTask=LNF+(readychunks->getChunk(LNF)->job->chunksnum-readychunks->getChunk(LNF)->cid);
        budget=min_slack-tfin;
        while(budget>=readychunks->getChunk(LNF)->wcet && LNF<endOfTask){
            tfin+=readychunks->getChunk(LNF)->wcet;
            budget-=readychunks->getChunk(LNF)->wcet;
            LNF++;
        }
    }

    #if CALCULATE_OVERHEAD == 1

        system_clock::time_point current_t = system_clock::now();

        auto toverhead = duration_cast<std::chrono::nanoseconds>(current_t - start_t);

        agreementO->push_back(Overhead(toverhead.count(),imminentcount,NumExploredTasks,LNF-taskLNF));

    #endif
    *tfin_prev_max=tfin;
    return {NumExploredTasks,LNF};
}

// int findLastAllowedProgressNOTOPTIMIZED(Chunk *readychunks, long* releasetimes, Task *tasks, int* apis, long slow_tlast , long t,bool EDF){
//     long wcpi;
//     long rp;
//     long t_fin=slow_tlast;
//     long idle;
//     int api;
//     long tpri;
//     int inp=readychunks->size();
//     bool slackviolation=false;
//     if(readychunks->size()<=1)
//         return readychunks->size(); //if it was just one task ahead of the slow core
//     for(int j=0;j<readychunks->size();j++){
//         slackviolation=false;
//         t_fin+=(*readychunks).at(j).wcet;
//         for(int i=0;i<tasknum;i++){
//             rp=max(t,releasetimes[i]+tasks[i].period);
//             if(EDF)
//                 tpri=rp+tasks[i].deadline;
//             else
//                 tpri=tasks[i].priority;
//             if(readychunks->at(j).job->priority<=tpri)
//                 continue;
//             wcpi=t_fin-rp;           
//             idle=wcpi-apis[i];
//             if(idle>0){
//                 // cout<<"idle = "<<idle<<" tlast = "<<tlast<<endl;
//                 // cerr<<"ERROR: FAULTY CORE!"<<endl;
//                 // exit(0);
//                 slackviolation=true;
//                 break;
//             }
//         }
//         if(slackviolation){
//             inp=j;
//             break;
//         }
//     }
// return inp;
// }

int findInsersionPointLPINoCom(ChunkBuffer *readychunks, JobQueue *readyjobs, long* releasetimes, Task *tasks, int* apis,int *prev_max_prog,long *tfin_prev_max, long *tfin , long t,Job job,bool EDF,int*advances,bool* running,vector<Overhead> *agreementO)
{

    int LAP=0;
    int TasksNum=0;
    if(advances!=NULL && running!=NULL){

        tie(TasksNum,LAP)=findLastAllowedProgress(readychunks, readyjobs, releasetimes, tasks, apis, tfin[0],t,*prev_max_prog,tfin_prev_max, EDF,advances[0],running[0],agreementO);
    }
    else{
        tie(TasksNum,LAP)=findLastAllowedProgress(readychunks, readyjobs, releasetimes, tasks, apis, tfin[0],t,*prev_max_prog,tfin_prev_max, EDF);
    }
    *prev_max_prog=max(LAP,*prev_max_prog);
    readyjobs->pop(TasksNum);
    cout<<readyjobs->jobs.size()<<endl;
    int insersion_point=*prev_max_prog;
    while(insersion_point<readychunks->Qsize){
        if(readychunks->getChunk(insersion_point)->job->priority>job.priority)
            break;
        insersion_point++;
    }
    return insersion_point;
}




void releaseJobLPINoCom(ChunkBuffer *readychunks, JobQueue *readyjobs, long* releasetimes, Task *tasks, int* apis,int *prev_max_prog, long* tfin_prev_max ,long *tfin, long t,Job job,bool EDF,int*advances,bool *running,vector<Overhead> *agreementO){
    

    // cout<<sc<<" ------ "<<advances[sc]<<endl;

    int insersion_point=findInsersionPointLPINoCom(readychunks,readyjobs,releasetimes, tasks,  apis, prev_max_prog,tfin_prev_max, tfin , t, job,EDF,advances,running,agreementO);
    
    readychunks->insert(&job,insersion_point);
    readyjobs->insert(&job,readyjobs->jobs.size());

    releasetimes[job.tid]=job.release;

}


void NormalizeByWCP(ChunkBuffer *readychunks, int*advances,bool *running, int *advance_prefix, int *prev_max_prog,long *tfin_prev_max,long *tfin,long event_t){
    #if debug_com1==1
    cout<<"wcp:"<<wcp<<" event_t:"<<event_t<<endl;
    cout<<"progwcp:"<<progwcp<<" size"<<readychunks->size()<<endl;
    #endif
    if(advances[0]==readychunks->Qsize && tfin[0]<event_t){
        normalizeProgresses(advances,readychunks->Qsize,prev_max_prog,advance_prefix);
        readychunks->pop(readychunks->Qsize);
        for(int i=0;i<corenum;i++){
            tfin[i]=event_t;
        }
        *tfin_prev_max=event_t;
        for(int i=0;i<corenum;i++){
            if(advances[i]<0){
                cout<<"ERROR: Negative advance!"<<endl;
                exit(0);
            }
        }
    }

}

vector<Timeslot>* schedulerLPINoCom(Job *jobs,Task *tasks,int* apis,int schedulejobnum,bool EDF,vector<Overhead> *agreementO=NULL){
    vector<Timeslot> *timeslots=new vector<Timeslot>[corenum];
    vector<Timeslot> newtimeslots;
    long end_t;
    int advance_prefix=0;
    int prev_max_prog=0;
    if (schedulejobnum<=jobnum)
        end_t=jobs[schedulejobnum-1].deadline;
    else
        end_t=jobs[jobnum-1].deadline;
    long *releasetimes=new long[tasknum];
    int pos=0;
    long tfin_prev_max;
    long *tfin=new long[corenum];
    long *tlasts=new long[corenum];
    ChunkBuffer readychunks(chunknum);
    JobQueue readyjobs;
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
            if(readychunks.Qsize>advances[i]){
            #if debug_com1==1
                cout<<endl<<"advance before: "<<advances[i]<<endl;
                cout<<"t:"<<t<<" next_t:"<<next_t<<"wcet: "<<readychunks.at(0).wcet<<" aet["<<i<<"]="<<readychunks.at(0).aets[i]<<endl;
            #endif
            newtimeslots=scheduleUntilLPI(&readychunks, &readyjobs, &(running[i]),&(advances[i]),prev_max_prog,releasetimes,tasks,apis,&(tlasts[i]),i,t,next_t,EDF,&(tfin[i]));

            // cout<<endl<<"advance after: "<<advances[i]<<endl;
        
            timeslots[i].insert(timeslots[i].end(), newtimeslots.begin(), newtimeslots.end());
            }
        }
        #if debug_com1==1
        cout<<"before before at time:"<<t<<" next_t is:"<<next_t<<endl;
        for(int i=0;i<corenum;i++){
            cout<<"advance "<<i<<": "<<advances[i]<<" running "<<i<<": "<<running[i]<<endl;
        }
        #endif
        NormalizeByWCP(&readychunks,advances,running,&advance_prefix,&prev_max_prog,&tfin_prev_max,tfin,next_t);
        #if debug_com1==1
        cout<<"before: size of readyqueue:"<<readychunks.size()<<endl;
        for(int i=0;i<corenum;i++){
            cout<<"advance "<<i<<" :"<<advances[i]<<endl;
        }
        #endif
        #if debug_com1==1
        cout<<"after"<<endl;
        for(int i=0;i<corenum;i++){
            cout<<"advance "<<i<<" :"<<advances[i]<<endl;
        }
        #endif

        while(pos<jobnum && jobs[pos].release<=next_t)
        {
        releaseJobLPINoCom(&readychunks,&readyjobs, releasetimes, tasks,  apis,&prev_max_prog,&tfin_prev_max,tfin , next_t, jobs[pos],EDF,advances,running,agreementO);
        pos++;
        
        }

        t=min(end_t,next_t);
    }
    return timeslots;
}
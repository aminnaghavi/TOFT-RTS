#include "LPINoCom.h"
#include "LPI.h"


int findLastAllowedProgress_CORRECT(vector<Chunk> *readychunks, long* releasetimes, Task *tasks, int* apis, long tfin, long t,int prev_max_prog, bool EDF,vector<int> *imminent,int advance,bool running,vector<Overhead> *agreementO){
    #if CALCULATE_OVERHEAD == 1
        system_clock::time_point start_t = system_clock::now();
    #endif
    long rp=0;
    long idle =0;
    long tpri;
    long tfintemp;
    int NFBase=max(advance+int(running),prev_max_prog);
    int LNF=readychunks->size();

    if(readychunks->size()==0 || imminent->size()==0){
        #if CALCULATE_OVERHEAD == 1

            system_clock::time_point current_t = system_clock::now();

            auto toverhead = duration_cast<std::chrono::nanoseconds>(current_t - start_t);

            agreementO->push_back(Overhead(toverhead.count(),imminent->size(),advance,readychunks->size(),readychunks->size()-NFBase));

        #endif
        return 0;
    }
    int im=(*imminent)[0];
    
    for(int j=advance+int(running);j<NFBase;j++){
        tfin+=(*readychunks)[j].wcet;
    }
    rp=max(t,releasetimes[im]+tasks[im].period);
    if(EDF)
        tpri=rp+tasks[im].deadline;
    else
        tpri=tasks[im].priority;
    for(int j=NFBase;j<readychunks->size();j++){
        if((*readychunks)[j].job->priority<=tpri){
            tfin+=((*readychunks)[j].wcet);
            continue;
        }  
        idle=tfin+(*readychunks)[j].wcet-rp-apis[im];
        if(idle>0){
            LNF=j;
            break;
        }
        tfin+=((*readychunks)[j].wcet);
    }
    for(auto it = (*imminent).begin()+1;it!=(*imminent).end();++it){
    // for(int i=0;i<tasknum;i++){
        tfintemp=tfin;
        rp=max(t,releasetimes[*it]+tasks[*it].period);
        if(EDF)
            tpri=rp+tasks[*it].deadline;
        else
            tpri=tasks[*it].priority;
        if(tfintemp<rp){
            #if SORT_IMMINENT == 1
            break;
            #endif
            continue;
        }
        // (*imminentcount)++;
        for(int j=LNF-1;j>=NFBase;j--){
            if((*readychunks)[j].job->priority<=tpri){
                tfintemp-=(*readychunks)[j].wcet;
                continue;
            }    
            idle=tfintemp-rp-apis[*it];
            if(idle>0){
                tfintemp-=((*readychunks)[j].wcet);
                tfin=tfintemp;
                LNF=j;
            }
            else{
                break;
            }   
        }
        if(LNF==NFBase)
            break;
    }
    #if CALCULATE_OVERHEAD == 1

        system_clock::time_point current_t = system_clock::now();

        auto toverhead = duration_cast<std::chrono::nanoseconds>(current_t - start_t);

        agreementO->push_back(Overhead(toverhead.count(),imminent->size(),advance,readychunks->size(),readychunks->size()-NFBase));

    #endif
    return LNF;
}



int findLastAllowedProgress_Quadratic(vector<Chunk> *readychunks, long* releasetimes, Task *tasks, int* apis, long tfin, long t,int prev_max_prog, bool EDF,vector<int> *imminent,int advance,bool running,vector<Overhead> *agreementO){
    #if CALCULATE_OVERHEAD == 1
        system_clock::time_point start_t = system_clock::now();
    #endif
    long rp=0;
    long idle =0;
    long budget=0;
    long tpri;
    long tfintemp;
    long tfinLNF;
    int NFBase=max(advance+int(running),prev_max_prog);
    int LNF=readychunks->size();

    if(readychunks->size()==0 || imminent->size()==0){
        #if CALCULATE_OVERHEAD == 1

            system_clock::time_point current_t = system_clock::now();

            auto toverhead = duration_cast<std::chrono::nanoseconds>(current_t - start_t);

            agreementO->push_back(Overhead(toverhead.count(),imminent->size(),advance,readychunks->size(),readychunks->size()-NFBase));

        #endif
        return 0;
    }
    
    for(int j=advance+int(running);j<NFBase;j++){
        tfin+=(*readychunks)[j].wcet;
    }

    int j=NFBase;
    int nextWCET;
    long min_slack=99999999999999;

    for(int im: *imminent){
        j=NFBase;
        tfintemp=tfin;
        rp=max(t,releasetimes[im]+tasks[im].period);
        if(EDF)
            tpri=rp+tasks[im].deadline;
        else
            tpri=tasks[im].priority;
        while(j<=LNF && j<readychunks->size()){
            nextWCET=((*readychunks)[j].job->wcet-tasks[(*readychunks)[j].job->tid].chunk_starts[(*readychunks)[j].cid]);
            if((*readychunks)[j].job->priority<=tpri){
                tfintemp+=nextWCET;
                j+=((*readychunks)[j].job->chunksnum-(*readychunks)[j].cid);
                continue;
            }  
            budget=rp+apis[im]-tfintemp;
            if(budget<nextWCET){
                // while(budget>=(*readychunks)[j].wcet && j<LNF){
                //     tfintemp+=(*readychunks)[j].wcet;
                //     budget-=(*readychunks)[j].wcet;
                //     j++;
                // }
                if(rp+apis[im]<min_slack){
                    min_slack=rp+apis[im];
                }
                LNF=j;
                tfinLNF=tfintemp;
                break;
            }
            tfintemp+=nextWCET;
            j+=((*readychunks)[j].job->chunksnum-(*readychunks)[j].cid);
        }
    }
    
    
    if(LNF<readychunks->size()){
        int taskLNF=LNF;
        LNF=taskLNF+((*readychunks)[taskLNF].job->chunksnum-(*readychunks)[taskLNF].cid);
        tfintemp=tfinLNF;
        j=taskLNF;
        budget=min_slack-tfintemp;
        while(budget>=(*readychunks)[j].wcet && j<LNF){
            tfintemp+=(*readychunks)[j].wcet;
            budget-=(*readychunks)[j].wcet;
            j++;
        }
        LNF=j;
    }

    #if CALCULATE_OVERHEAD == 1

        system_clock::time_point current_t = system_clock::now();

        auto toverhead = duration_cast<std::chrono::nanoseconds>(current_t - start_t);

        agreementO->push_back(Overhead(toverhead.count(),imminent->size(),advance,readychunks->size(),readychunks->size()-NFBase));

    #endif
    return LNF;
}


int findLastAllowedProgress(vector<Chunk> *readychunks, long* releasetimes, Task *tasks, int* apis, long tfin, long t,int prev_max_prog, long* tfin_prev_max, bool EDF,vector<int> *imminent,int advance,bool running,vector<Overhead> *agreementO){
    #if CALCULATE_OVERHEAD == 1
        system_clock::time_point start_t = system_clock::now();
    #endif
    long rp=0;
    long budget=0;
    long tpri;
    int NFBase=max(advance+int(running),prev_max_prog);
    int LNF=NFBase;

    if(readychunks->size()==0 || imminent->size()==0){
        #if CALCULATE_OVERHEAD == 1

            system_clock::time_point current_t = system_clock::now();

            auto toverhead = duration_cast<std::chrono::nanoseconds>(current_t - start_t);

            agreementO->push_back(Overhead(toverhead.count(),imminent->size(),advance,readychunks->size(),readychunks->size()-NFBase));

        #endif
        return 0;
    }
    
    tfin=max(tfin,*tfin_prev_max);

    int nextWCET;
    long min_slack=99999999999999;
    int i=0;
    int im=0;

    while(LNF<readychunks->size()){

        while(i<imminent->size()){
            im=(*imminent)[i];
            rp=max(t,releasetimes[im]+tasks[im].period);
            if(EDF)
                tpri=rp+tasks[im].deadline;
            else
                tpri=tasks[im].priority;
            if(tpri<(*readychunks)[LNF].job->priority){
                if(rp+apis[im]<min_slack){
                    min_slack=rp+apis[im];
                }
                i++;
            }
            else{
                break;
            }
        }
        nextWCET=((*readychunks)[LNF].job->wcet-tasks[(*readychunks)[LNF].job->tid].chunk_starts[(*readychunks)[LNF].cid]);
        budget=min_slack-tfin;
        if(budget<nextWCET){
            break;
        }
        tfin+=nextWCET;
        LNF+=((*readychunks)[LNF].job->chunksnum-(*readychunks)[LNF].cid);
    }
    
    if(LNF<readychunks->size()){
        int endOfTask=LNF+((*readychunks)[LNF].job->chunksnum-(*readychunks)[LNF].cid);
        budget=min_slack-tfin;
        while(budget>=(*readychunks)[LNF].wcet && LNF<endOfTask){
            tfin+=(*readychunks)[LNF].wcet;
            budget-=(*readychunks)[LNF].wcet;
            LNF++;
        }
    }

    #if CALCULATE_OVERHEAD == 1

        system_clock::time_point current_t = system_clock::now();

        auto toverhead = duration_cast<std::chrono::nanoseconds>(current_t - start_t);

        agreementO->push_back(Overhead(toverhead.count(),imminent->size(),advance,readychunks->size(),readychunks->size()-NFBase));

    #endif
    *tfin_prev_max=tfin;
    return LNF;
}

int findLastAllowedProgressNOTOPTIMIZED(vector<Chunk> *readychunks, long* releasetimes, Task *tasks, int* apis, long slow_tlast , long t,bool EDF){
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

int findInsersionPointLPINoCom(vector<Chunk> *readychunks, long* releasetimes, Task *tasks, int* apis,int *prev_max_prog,long *tfin_prev_max, long *tfin , long t,Job job,bool EDF,int*advances,bool* running,vector<Overhead> *agreementO)
{
    // int fc=findFastCore(advances,running);
    // int LAP=advances[fc]+int(running[fc]);
    // cout<<"LAP: "<<LAP<<endl;
    // cout<<"size: "<<readychunks->size()<<endl;
    int LAP=0;
    long t_fin=tfin[0];
    for(int j=advances[0]+int(running[0]);j<readychunks->size();j++)
        t_fin+=(*readychunks)[j].wcet;
    vector<int> imminent=getImminentTasks(t_fin,tasks,releasetimes,t);
    // cout<<"before"<<endl;
    // for(auto &i: imminent)
    //     cout<<i<<",";
    // cout<<endl;
    // cout<<"after"<<endl;
    #if SORT_IMMINENT == 1
    imminent=sortImminents(&imminent,tasks,releasetimes,"PriorityRM"); 
    // for(auto &i: imminent)
    //     cout<<i<<",";
    // cout<<endl;
    #endif
    if(advances!=NULL && running!=NULL){
        LAP=findLastAllowedProgress(readychunks, releasetimes, tasks, apis, tfin[0],t,*prev_max_prog,tfin_prev_max, EDF,&imminent,advances[0],running[0],agreementO);
    }
    else{
        LAP=findLastAllowedProgress(readychunks, releasetimes, tasks, apis, tfin[0],t,*prev_max_prog,tfin_prev_max, EDF,&imminent);
    }
    *prev_max_prog=max(LAP,*prev_max_prog);
    int insersion_point=*prev_max_prog;
    while(insersion_point<readychunks->size()){
        if(readychunks->at(insersion_point).job->priority>job.priority)
            break;
        insersion_point++;
    }
    return insersion_point;
}




void releaseJobLPINoCom(vector<Chunk> *readychunks, long* releasetimes, Task *tasks, int* apis,int *prev_max_prog, long* tfin_prev_max ,long *tfin, long t,Job job,bool EDF,int*advances,bool *running,vector<Overhead> *agreementO){
    

    // cout<<sc<<" ------ "<<advances[sc]<<endl;

    int insersion_point=findInsersionPointLPINoCom(readychunks,releasetimes, tasks,  apis, prev_max_prog,tfin_prev_max, tfin , t, job,EDF,advances,running,agreementO);
    
    (*readychunks).insert((*readychunks).begin()+insersion_point, job.chunks->begin(), job.chunks->end());

    releasetimes[job.tid]=job.release;

}


void NormalizeByWCP(vector<Chunk> *readychunks, int*advances,bool *running, int *advance_prefix, int *prev_max_prog,long *tfin_prev_max,long *tfin,long event_t){
    #if debug_com1==1
    cout<<"wcp:"<<wcp<<" event_t:"<<event_t<<endl;
    cout<<"progwcp:"<<progwcp<<" size"<<readychunks->size()<<endl;
    #endif
    if(advances[0]==readychunks->size() && tfin[0]<event_t){
        normalizeProgresses(advances,readychunks->size(),prev_max_prog,advance_prefix);
        normalizeQueue(readychunks,readychunks->size());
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
        // for(int i=0;i<corenum;i++)
        //     cout<<"time "<< t<<" core "<<i<<" tlast="<<tlasts[i]<<endl;
        // cout<<endl;
        // sleep(1);

        while(pos<jobnum && jobs[pos].release<=next_t)
        {

        releaseJobLPINoCom(&readychunks,releasetimes, tasks,  apis,&prev_max_prog,&tfin_prev_max,tfin , next_t, jobs[pos],EDF,advances,running,agreementO);
        pos++;
        
        }

        t=min(end_t,next_t);
    }
    return timeslots;
}
#include "LPITimeout.h"
#include "LPI.h"

vector<Timeslot>* schedulerLPITimeout(Job *jobs,Task *tasks,int* apis,int schedulejobnum,int timeout,bool EDF){
    vector<Timeslot> *timeslots=new vector<Timeslot>[corenum];
    vector<Timeslot> newtimeslots;
    long end_t;
    int prev_max_prog=0;
    int advance_prefix=0;
    long slow_tlast=0;
    if (schedulejobnum<=jobnum)
        end_t=jobs[schedulejobnum-1].deadline;
    else
        end_t=jobs[jobnum-1].deadline;
    long *releasetimes=new long[tasknum];
    int inserted_pos=0;
    int released_pos=0;
    long *tfin=new long[corenum];
    long *ptfin=new long[corenum];
    long *tlasts=new long[corenum];
    long *ptlasts=new long[corenum];
    vector<Chunk> readychunks;
    int* advances=new int[corenum];
    bool* running=new bool[corenum];
    int* padvances=new int[corenum];
    bool* prunning=new bool[corenum];
    vector<Packet> received_buffer;
    Packet *next_packet=NULL;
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
    long next_t=0;
    long next_rec=0;

    next_t=jobs[0].release;
    received_buffer.push_back(Packet(advances,advance_prefix,running,tlasts,next_t,next_t+timeout));
    while(released_pos<jobnum && jobs[released_pos].release==next_t){
        released_pos++;
    }
    next_packet=&received_buffer[0];

    while(t<end_t){
        if(inserted_pos>=jobnum)
            next_rec=end_t;
        else
            next_rec=jobs[inserted_pos].release+timeout;
        while(t<next_rec){
            if(released_pos<jobnum)
                next_t=min(jobs[released_pos].release,next_rec);
            else
                next_t=next_rec;
            for(int i=0;i<corenum;i++){
                if(readychunks.size()>advances[i]){
                    #if debug_com1==1
                        cout<<endl<<"advance before: "<<advances[i]<<endl;
                        cout<<"t:"<<t<<" next_t:"<<next_t<<"wcet: "<<readychunks.at(0).wcet<<" aet["<<i<<"]="<<readychunks.at(0).aets[i]<<endl;
                    #endif

                    newtimeslots=scheduleUntilLPITimeout(&readychunks,&(running[i]),&(advances[i]),prev_max_prog,releasetimes,tasks,apis,&(tlasts[i]),slow_tlast,i,t,next_t,EDF,&(tfin[i]),advance_prefix,next_packet);

                    // cout<<endl<<"advance after: "<<advances[i]<<endl;
                
                    timeslots[i].insert(timeslots[i].end(), newtimeslots.begin(), newtimeslots.end());
                }
            }
            if(released_pos<jobnum && jobs[released_pos].release==next_t){
                for(int i=0;i<corenum;i++){
                    padvances[i]=advances[i];
                    prunning[i]=running[i];
                    ptlasts[i]=tlasts[i];
                    ptfin[i]=tfin[i];
                }
                filterByWCP(&readychunks,padvances,prunning,ptlasts,ptfin,next_t+timeout);
                received_buffer.push_back(Packet(padvances,advance_prefix,prunning,ptlasts,next_t,next_t+timeout));
                next_packet=&(received_buffer[0]);
                while(released_pos<jobnum && jobs[released_pos].release==next_t){
                    released_pos++;
                }
            }
            t=next_t;
        }
        if(received_buffer.size()>0){
            NormalizeBySlowCoreTimeout(&readychunks,advances,running,tlasts,&advance_prefix,&prev_max_prog,&slow_tlast,tfin,next_packet);
            if(next_rec!=next_packet->delivery_time)
                cout<<"WHAT!"<<endl;
            while(inserted_pos<jobnum && jobs[inserted_pos].release+timeout==next_rec)
            {
            releaseJobLPITimeout(&readychunks,releasetimes, tasks,  apis,&prev_max_prog,slow_tlast , next_rec, jobs[inserted_pos],EDF,next_packet->advances,next_packet->running);
            inserted_pos++;
            }
            // cout<<"wcets after:"<<endl;
            // for(int j=0;j<advances[1]+int(running[1]);j++)
            //     cout<<readychunks.at(j).wcet<<",";
            // cout<<endl;
            // cout<<"size before: "<<received_buffer.size()<<endl;
            received_buffer.erase(received_buffer.begin(),received_buffer.begin()+1);
            // cout<<"size: "<<received_buffer.size()<<endl;
            if(received_buffer.size()>0){
                next_packet=&received_buffer[0];
            }
            else{
                next_packet=NULL;
            }
        }
        // cout<<"t: "<<t<<endl;
        t=min(end_t,next_rec);
    }

    return timeslots;
}

void NormalizeBySlowCoreTimeout(vector<Chunk> *readychunks, int*advances,bool *running, long* tlasts,int *advance_prefix, int *prev_max_prog, long *slow_tlast,long *tfin, Packet *packet){
    int sc=findSlowCoreLPI(packet->advances,packet->running,packet->tlasts);
    int min_prog=(packet->advances[sc]+packet->advances_prefix)-(*advance_prefix);
    #if debug_com1==2
    cout<<"######################################"<<endl;
    cout<<"advance prefix: "<<*advance_prefix<<endl;
    cout<<"tlast before: "<<*slow_tlast<<endl;
    cout<<"advacnes before"<<endl;
    for(int i=0;i<corenum;i++){
        cout<<advances[i]<<", ";
    }
    cout<<endl;
    for(int i=0;i<corenum;i++){
        cout<<running[i]<<", ";
    }
    cout<<endl;
    cout<<"packet prefix: "<<packet->advances_prefix<<endl;
    cout<<"packet advacnes"<<endl;
    for(int i=0;i<corenum;i++){
        cout<<packet->advances[i]<<", ";
    }
    cout<<endl;
    for(int i=0;i<corenum;i++){
        cout<<packet->running[i]<<", ";
    }
    cout<<endl;
    cout<<"wcets:"<<endl;
    for(int i=0;i<packet->advances[sc];i++){
        cout<<readychunks->at(i).wcet<<", ";
    }
    cout<<endl;
    #endif

    if(min_prog>0){
        normalizeProgresses(advances,min_prog,prev_max_prog,advance_prefix);
        normalizeQueue(readychunks,min_prog);
        //Computing slow_tlast when all cores are idle
    }

    normalizeProgresses(packet->advances,packet->advances[sc],NULL,&(packet->advances_prefix));
    #if debug_com1==2
    cout<<"packet prefix after: "<<packet->advances_prefix<<endl;
    cout<<"packet advacnes after: "<<endl;
    for(int i=0;i<corenum;i++){
        cout<<packet->advances[i]<<", ";
    }
    cout<<endl;
    for(int i=0;i<corenum;i++){
        cout<<packet->running[i]<<", ";
    }
    cout<<endl;
    #endif
    if(packet->running[sc]==false){
        *slow_tlast=packet->delivery_time;
        #if debug_com1==1
        cout<<"tlast = delivery"<<endl;
        #endif
    }
    // else if(packet->delivery_time > packet->tlasts[sc]+readychunks->at(0).wcet)
    //     *slow_tlast=packet->delivery_time;
    else{
        *slow_tlast=max(*slow_tlast,packet->tlasts[sc]);
        // *slow_tlast=packet->delivery_time;
        #if debug_com1==1
        cout<<"tlast = tlast of slow:"<<packet->tlasts[sc]<<endl;  
        #endif  
    }
    // cout<<"STL"<<*slow_tlast<<endl;
    #if debug_com1==1
    cout<<"Queue task: "<<advances[sc]<<" Packet task"<<packet->advances[sc]<<endl;
    #endif
    for(int i=0;i<corenum;i++){
        // cout<<"advance"<<i<<":"<<advances[i]<<" running"<<i<<":"<<running[i]<<endl;
        tfin[i]=getWCP(readychunks,advances[i]+int(running[i]),*slow_tlast);
        // cout<<"tfin["<<i<<"]: "<<tfin[i]<<endl;
    }
    #if debug_com1==2
    cout<<"tlast after: "<<*slow_tlast<<endl;
    cout<<"advacnes after"<<endl;
    for(int i=0;i<corenum;i++){
        cout<<advances[i]<<", ";
        if(advances[i]<0){
            cout<<endl;
            exit(0);
        }
    }
    cout<<endl;
    #endif
    // cout<<"wcets:"<<endl;
    // for(int j=0;j<advances[1]+int(running[1]);j++)
    //     cout<<readychunks->at(j).wcet<<",";
    // cout<<endl;
}


vector<Timeslot> scheduleUntilLPITimeout(vector<Chunk> *readychunks,bool *running,int *advance, int prev_max_prog,long *releasetimes, Task* tasks, int *apis, long *mytlast,long slow_tlast,int core, long t,long end_t,bool EDF,long *tfin,int advance_prefix, Packet *packet){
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
            if(packet->delivery_time>t && advance_prefix>=0 && ((*advance)+advance_prefix > packet->advances[core]+packet->advances_prefix)){
                #if debug_com1==2
                cout<<"idle from "<<t<<" till "<<packet->delivery_time<<endl;
                #endif
                break;
            }
            #if debug_com1==2
            cout<<"@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@"<<endl;
            cout<<"advance c"<<core<<": "<<*advance<<endl;
            cout<<"t: "<<t<<",t_fin: "<<*tfin<<endl;
            #endif
            *mytlast=t;
            // #if debug_com1==1
            // cout<<"core "<<core<<" advance"<<*advance<<" tlast first"<<*mytlast<<" t:"<<t<<endl;
            // #endif
            //find the time that we should remain idle until then to don't miss any deadline
            // cout<<"core: "<<core<<endl;
            vector<int> imminent=getImminentTasks(*tfin,tasks,releasetimes,t);
            idle_until=checkPIBeforeScheduling(readychunks,*advance,prev_max_prog,releasetimes,tasks,apis,slow_tlast,t,EDF,tfin,&imminent);
            // idle_until=t;
            // cout<<"idle_time: "<<idle_until<<endl;
            //if idle_until is bigger than current time we let the core to be idle until next job release (end_t) or until the end of idle_period (idle_until)
            if(idle_until>t){
                #if debug_com1==1
                cout<<"DONT RUN"<<endl;
                #endif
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
            newslots.push_back(Timeslot(t,t+elapse,(*nextchunk),'r',slow_tlast));
            // printTimeSlot(*(newslots.end()-1));
            break;
        }
        else{
            // cout<<"advance: "<<*advance<<", queuesize: "<<readychunks.size()<<endl;
            // for(int i=0;i<readychunks.size();i++)
            //     printJob(&(readychunks.at(i)));
            // cout<<endl<<"AET is: "<<(*nextchunk).aets[core]<<", end_t - t: "<<end_t-t<<", t: "<<t<<endl;
            if((*nextchunk).cid+1==(*nextchunk).job->chunksnum)
                newslots.push_back(Timeslot(t,t+elapse,(*nextchunk),'e',slow_tlast));
            else
                newslots.push_back(Timeslot(t,t+elapse,(*nextchunk),'p',slow_tlast));
            // cout<<(*nextchunk).cid<<"*"<<(*nextchunk).job->chunksnum<<endl;
            // worstcaseproj.push_back(Timeslot(slow_tlast,slow_tlast+nextchunk->wcet,(*nextchunk)));
            (*nextchunk).aets[core]=0;
            //FOR DEBUG DEADLINE MISS   
            #if DM_DEBUG == 1   
            if(t+elapse>(*nextchunk).job->deadline){
                cout<<DM_count<<" Deadline Miss! RT="<<t+elapse<<" deadline:"<<(*nextchunk).job->deadline<<endl;
                DM_count++;
                exit(0);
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
            #if debug_com1==1
                cout<<"core "<<core<<" advance"<<*advance<<" tlast second"<<*mytlast<<endl;
            #endif
        }
        
    }

    return newslots;
}

void filterByWCP(vector<Chunk> *readychunks, int*advances,bool *running,long *tlast ,long *tfin,long event_t){
    #if debug_com1==2
    cout<<"***********************************"<<endl;
    cout<<"event_t: "<<event_t<<endl;
    #endif
    for(int i=0;i<corenum;i++){
        #if debug_com1==2
        cout<<"core "<<i<<" advance before"<<advances[i]<<" running before"<<running[i]<<"t_last before: "<<tlast[i]<<"t_fin before: "<<tfin[i]<<endl;
        #endif
        if(running[i]==true && tlast[i]+readychunks->at(advances[i]).wcet<event_t)
        {
            tlast[i]+=readychunks->at(advances[i]).wcet;
            running[i]=false;
            advances[i]++;
        }
        while(advances[i]<readychunks->size() && tfin[i]+readychunks->at(advances[i]).wcet<event_t){
            tfin[i]+=readychunks->at(advances[i]).wcet;
            tlast[i]+=readychunks->at(advances[i]).wcet;
            advances[i]++;
        }
        if(tfin[i]<event_t){
            // cout<<"ADVANCE & RUNNING: "<<advances[i]+int(running[i])<<endl;
            if(advances[i]<readychunks->size()){
                running[i]=true;
                tfin[i]+=readychunks->at(advances[i]).wcet;
            }
        }
        #if debug_com1==2
        cout<<"core "<<i<<" advance after"<<advances[i]<<" running after"<<running[i]<<"t_last after: "<<tlast[i]<<"t_fin after: "<<tfin[i]<<endl;
        #endif
    }
}

// vector<Timeslot> scheduleUntilTimeoutLPI(vector<Chunk> *readychunks,bool *running,int *advance,long *releasetimes, Task* tasks, int *apis, long *mytlast,int core, long t,long end_t,long tfin){
//     vector<Timeslot> newslots;
//     Chunk *nextchunk;
//     int elapse;
//     // cout<<"core "<<core<<":"<<endl;
//     while(t<end_t){
//         //FOR DEBUG DEADLINE MISS      
//         // if(t==403689600)
//         //     cout<<"hey"<<endl;
//         // if(t==403899966)
//         //     cout<<"END"<<endl;
//         if(*advance>=(*readychunks).size()){
//             break;
//         }
//         //next job in the queue
//         nextchunk=&((*readychunks).at(*advance));
//         if(*running==false){
//             //find the time that we should remain idle until then to don't miss any deadline
//             if(end_t<tfin+nextchunk->wcet)
//             {
//                 break;
//             }
//             tfin+=(nextchunk->wcet);
//         }
//         //if the core is idle
//         elapse=(*nextchunk).aets[core];
//         if(elapse>(end_t-t))
//         {
//             #if debug_com1==1
//                 cout<<"replica "<<core<<"not finished task "<<(*nextchunk).tid <<" (WCET"<<nextchunk->wcet<<") remaining:"<<(*nextchunk).aets[core]<<" available time: "<<end_t-t<<endl;
//             #endif
//             elapse=end_t-t;
//             // cout<<endl<<"Preempting--> "<<"AET is: "<<(*nextchunk).aets[core]<<", end_t - t: "<<end_t-t<<", t: "<<t<<endl;
//             (*nextchunk).aets[core]=(*nextchunk).aets[core]-elapse;
//             *running=true;
//             newslots.push_back(Timeslot(t,t+elapse,(*nextchunk),'r'));
//             // printTimeSlot(*(newslots.end()-1));
//             break;
//         }
//         else{
//             // cout<<"advance: "<<*advance<<", queuesize: "<<readychunks.size()<<endl;
//             // for(int i=0;i<readychunks.size();i++)
//             //     printJob(&(readychunks.at(i)));
//             // cout<<endl<<"AET is: "<<(*nextchunk).aets[core]<<", end_t - t: "<<end_t-t<<", t: "<<t<<endl;
//             if((*nextchunk).cid+1==(*nextchunk).job->chunksnum)
//                 newslots.push_back(Timeslot(t,t+elapse,(*nextchunk),'e'));
//             else
//                 newslots.push_back(Timeslot(t,t+elapse,(*nextchunk),'p'));
//             // cout<<(*nextchunk).cid<<"*"<<(*nextchunk).job->chunksnum<<endl;
//             // worstcaseproj.push_back(Timeslot(slow_tlast,slow_tlast+nextchunk->wcet,(*nextchunk)));
//             (*nextchunk).aets[core]=0;
//             //FOR DEBUG DEADLINE MISS   
//             #if DM_DEBUG == 1   
//             if(t+elapse>(*nextchunk).job->deadline){
//                 cout<<DM_count<<" Deadline Miss! RT="<<t+elapse<<" deadline:"<<(*nextchunk).job->deadline<<endl;
//                 DM_count++;
//                 // exit(0);
//             }
//             #endif
//             // printTimeSlot(*(newslots.end()-1));
//             ++(*advance);
//             *running=false;
//             t=t+elapse;
//             #if debug_com1==1
//                 cout<<"replica "<<core<<"finished task "<<(*nextchunk).tid <<" (WCET"<<nextchunk->wcet<<") at:"<<t<<endl;
//             #endif
//             *mytlast=t;
//         }
        
//     }

//     return newslots;
// }


int findInsersionPointLPITimeout(vector<Chunk> *readychunks, long* releasetimes, Task *tasks, int* apis,int *prev_max_prog, long slow_tlast , long t,Job job,bool EDF,int*advances,bool* running)
{
    int fnc=findFastCore(advances,running);
    *prev_max_prog=max(advances[fnc]+int(running[fnc]),*prev_max_prog);
    int insersion_point=*prev_max_prog;
    while(insersion_point<readychunks->size()){
        if(readychunks->at(insersion_point).job->priority > job.priority)
            break;
        insersion_point++;
    }
    return insersion_point;
}

void releaseJobLPITimeout(vector<Chunk> *readychunks, long* releasetimes, Task *tasks, int* apis,int *prev_max_prog ,long slow_tlast, long t,Job job,bool EDF,int* advances,bool *running){
    

    // cout<<sc<<" ------ "<<advances[sc]<<endl;
    #if debug_com1==2
    cout<<"slow_tlast"<<slow_tlast<<endl;
    #endif
    int insersion_point=findInsersionPointLPITimeout(readychunks,releasetimes, tasks,  apis, prev_max_prog, slow_tlast , t, job,EDF,advances,running);

    (*readychunks).insert((*readychunks).begin()+insersion_point, job.chunks->begin(), job.chunks->end());

    releasetimes[job.tid]=job.release;

}
#include "LPITimeout.h"
#include "LPI.h"

vector<Timeslot>* schedulerLPIBlocking(Job *jobs,Task *tasks,int* apis,int schedulejobnum,int timeout,bool EDF){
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
    Packet packet=Packet(advances,advance_prefix,running,tlasts,next_t,next_t+timeout);
    while(released_pos<jobnum && jobs[released_pos].release==next_t){
        released_pos++;
    }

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

                    newtimeslots=scheduleUntilLPITimeout(&readychunks,&(running[i]),&(advances[i]),prev_max_prog,releasetimes,tasks,apis,&(tlasts[i]),slow_tlast,i,t,next_t,EDF,&(tfin[i]),advance_prefix,&packet);

                    // cout<<endl<<"advance after: "<<advances[i]<<endl;
                
                    timeslots[i].insert(timeslots[i].end(), newtimeslots.begin(), newtimeslots.end());
                }
            }
            if(released_pos<jobnum && jobs[released_pos].release==next_t){
                if(packet.delivery_time<next_t){
                    for(int i=0;i<corenum;i++){
                        padvances[i]=advances[i];
                        prunning[i]=running[i];
                        ptlasts[i]=tlasts[i];
                        ptfin[i]=tfin[i];
                    }
                    #if debug_com1==2
                    cout<<"t is "<<next_t;
                    #endif
                    filterByWCP(&readychunks,padvances,prunning,ptlasts,ptfin,next_t+timeout);
                    packet.update(padvances,advance_prefix,prunning,ptlasts,next_t,next_t+timeout);
                }
                while(released_pos<jobnum && jobs[released_pos].release==next_t){
                    released_pos++;
                }
            }
            t=next_t;
        }
        if(packet.delivery_time<=next_t){
            NormalizeBySlowCoreTimeout(&readychunks,advances,running,tlasts,&advance_prefix,&prev_max_prog,&slow_tlast,tfin,&packet);
            if(next_rec!=packet.delivery_time && next_rec!=end_t)
                cout<<"WHAT!"<<endl;
            while(inserted_pos<jobnum && jobs[inserted_pos].release<=next_rec)
            {
            releaseJobLPI(&readychunks,releasetimes, tasks,  apis,&prev_max_prog,slow_tlast , next_rec, jobs[inserted_pos],EDF,packet.advances,packet.running);
            inserted_pos++;
            }
        }
        t=min(end_t,next_rec);
    }

    return timeslots;
}
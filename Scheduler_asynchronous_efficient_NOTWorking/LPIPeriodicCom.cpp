#include "LPIPeriodicCom.h"
#include "LPIAsync.h"
#include "LPINoCom.h"
#include "LPI.h"

vector<Timeslot>* schedulerLPIPeriodicCom(Job *jobs,Task *tasks,int* apis,int schedulejobnum,int timeout,int comperiod,bool EDF){
    vector<Timeslot> *timeslots=new vector<Timeslot>[corenum];
    vector<Timeslot> newtimeslots;
    long end_t;
    int prev_max_prog=0;
    long tfin_prev_max=0;
    int advance_prefix=0;
    long slow_tlast=0;
    long nextcom=comperiod;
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
    vector<Packet> received_buffer;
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
    long next_eve=0;
    while(t<end_t){
        if(pos>=jobnum)
            next_eve=end_t;
        else
            next_eve=jobs[pos].release;
        while(t<next_eve){
            next_t=min(nextcom,next_eve);
            if(received_buffer.size()>0 && received_buffer[0].delivery_time<next_t) 
                next_t=received_buffer[0].delivery_time;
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
            if(next_t==nextcom){
                // if(received_buffer.size()<1000){
                received_buffer.push_back(Packet(advances,advance_prefix,running,tlasts,nextcom,nextcom+timeout));
                // }
                nextcom=nextcom+comperiod;
            }
            if(received_buffer.size()>0 && next_t==received_buffer[0].delivery_time){
                NormalizeBySlowCoreAsync(&readychunks,advances,running,&advance_prefix,&prev_max_prog,&tfin_prev_max,tfin,&(received_buffer[0]));
                received_buffer.erase(received_buffer.begin(),received_buffer.begin()+1);
            }
            t=next_t;
        }
        //Computing slow_tlast for releaseJob
        #if debug_com1==1
        cout<<"before before at time:"<<t<<" next_t is:"<<next_t<<" slowest tlast is:"<<slow_tlast<<endl;
        for(int i=0;i<corenum;i++){
            cout<<"advance "<<i<<": "<<advances[i]<<" running "<<i<<": "<<running[i]<<endl;
        }
        #endif
        NormalizeByWCP(&readychunks,advances,running,&advance_prefix,&prev_max_prog,&tfin_prev_max,tfin,next_eve);
        #if debug_com1==1
        cout<<"before: size of readyqueue:"<<readychunks.size()<<endl;
        for(int i=0;i<corenum;i++){
            cout<<"advance "<<i<<" :"<<advances[i]<<" running "<<i<<": "<<running[i]<<endl;
        }
        #endif
        #if debug_com1==1
        else{
            cout<<"next_eve-lastcom: "<<next_eve-lastcom<<" minint_com: "<<minint_com<<endl;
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

        while(pos<jobnum && jobs[pos].release<=next_eve)
        {

        releaseJobLPINoCom(&readychunks,releasetimes, tasks,  apis,&prev_max_prog,&tfin_prev_max,tfin , next_eve, jobs[pos],EDF,advances,running);
        pos++;
        
        }

        t=min(end_t,next_eve);
    }
    received_buffer.clear();
    readychunks.clear();
    return timeslots;
}
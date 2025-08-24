#include "LPIAsync.h"
#include "LPINoCom.h"
#include "release_common.h"
#include "LPI.h"

void NormalizeBySlowCoreAsync(vector<Chunk> *readychunks, int*advances,bool *running, long* tlasts,int *advance_prefix, int *prev_max_prog, long *slow_tlast,long *tfin, Packet *packet){
    int sc=findSlowCoreLPI(packet->advances,packet->running,packet->tlasts);
    int min_prog=(packet->advances[sc]+packet->advances_prefix)-(*advance_prefix);
    if(min_prog>0){
        long wcp=getWCP(readychunks,min_prog,*slow_tlast);
        normalizeProgresses(advances,min_prog,prev_max_prog,advance_prefix);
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

        *slow_tlast=min(wcp,packet->delivery_time);
        
        for(int i=0;i<corenum;i++){
            tfin[i]=getWCP(readychunks,advances[i]+int(running[i]),*slow_tlast);
        }
        //Computing slow_tlast when all cores are idle
    }
}


vector<Timeslot>* schedulerLPIAsyncCom(Job *jobs,Task *tasks,int* apis,int schedulejobnum,int timeout,bool EDF){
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
            if(received_buffer.size()>0)
                next_t=min(received_buffer[0].delivery_time,next_eve);
            else
                next_t=next_eve;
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
            if(received_buffer.size()>0 && next_t==received_buffer[0].delivery_time){
                #if debug_com1==1
                cout<<"******************************************************"<<endl;
                cout<<"before before, before slow normalization at time:"<<next_t<<" slowest tlast is:"<<slow_tlast<<endl;
                for(int i=0;i<corenum;i++){
                    cout<<"advance "<<i<<": "<<advance_prefix<<"+"<<advances[i]<<" running "<<i<<": "<<running[i]<<" tlast "<<i<<": "<<tlasts[i]<<endl;
                }
                #endif
                NormalizeBySlowCoreAsync(&readychunks,advances,running,tlasts,&advance_prefix,&prev_max_prog,&slow_tlast,tfin,&(received_buffer[0]));
                #if debug_com1==1
                cout<<"before before, after slow normalization at time:"<<next_t<<" slowest tlast is:"<<slow_tlast<<endl;
                for(int i=0;i<corenum;i++){
                    cout<<"advance "<<i<<": "<<advance_prefix<<"+"<<advances[i]<<" running "<<i<<": "<<running[i]<<" tlast "<<i<<": "<<tlasts[i]<<endl;
                }
                cout<<"****PACKET*****: "<<"time: "<<received_buffer[0].submission_time<<endl;
                for(int i=0;i<corenum;i++){
                    cout<<"packet advance "<<i<<": "<<received_buffer[0].advances[i]<<" packet running "<<i<<": "<<received_buffer[0].running[i]<<" packet tlasts "<<i<<": "<<received_buffer[0].tlasts[i]<<endl;
                }
                #endif
                received_buffer.erase(received_buffer.begin(),received_buffer.begin()+1);
            }
            t=next_t;
        }
        //Computing slow_tlast for releaseJob
        #if debug_com1==1
        cout<<"##############################################"<<endl;
        cout<<"before at time:"<<t<<" next_t is:"<<next_t<<" slowest tlast is:"<<slow_tlast<<endl;
        for(int i=0;i<corenum;i++){
            cout<<"advance "<<i<<": "<<advance_prefix<<"+"<<advances[i]<<" running "<<i<<": "<<running[i]<<endl;
        }
        #endif
        NormalizeByWCP(&readychunks,advances,running,tlasts,&advance_prefix,&prev_max_prog,&slow_tlast,tfin,next_eve);
        #if debug_com1==1
        cout<<"after: size of readyqueue:"<<readychunks.size()<<" slowest tlast is:"<<slow_tlast<<endl;
        for(int i=0;i<corenum;i++){
            cout<<"advance "<<i<<" :"<<advance_prefix<<"+"<<advances[i]<<" running "<<i<<": "<<running[i]<<endl;
        }
        #endif
        // for(int i=0;i<corenum;i++)
        //     cout<<"time "<< t<<" core "<<i<<" tlast="<<tlasts[i]<<endl;
        // cout<<endl;
        // sleep(1);
        if(received_buffer.size()<10000){
        received_buffer.push_back(Packet(advances,advance_prefix,running,tlasts,next_eve,next_eve+timeout));
        }
        // cout<<"queue size: "<<readychunks.size()<<" packet size:"<<received_buffer.size()<<endl;
        while(pos<jobnum && jobs[pos].release<=next_eve)
        {
        releaseJobLPINoCom(&readychunks,releasetimes, tasks,  apis,&prev_max_prog,&slow_tlast , next_eve, jobs[pos],EDF,advances,running);
        pos++;
        
        }

        t=min(end_t,next_eve);
    }
    return timeslots;
}

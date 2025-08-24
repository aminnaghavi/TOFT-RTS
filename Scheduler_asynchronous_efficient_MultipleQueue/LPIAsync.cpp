#include "LPIAsync.h"
#include "LPINoCom.h"
#include "release_common.h"
#include "LPI.h"


void NormalizeBySlowCoreAsync(ChunkBuffer *readychunks, int*advances,bool *running,int *advance_prefix, long *tfin_prev_max,long *tfin, Packet *packet){
    int sc=findSlowCore(packet->advances,packet->running);
    int min_prog=(packet->advances[sc]+packet->advances_prefix[sc])-(*advance_prefix);
    if(min_prog>0){
        long tbw=0;
        for (int i=min_prog;i<*advances+int(*running);i++){
            tbw+=readychunks->getChunk(i)->wcet;
        }
        if(packet->delivery_time+tbw<*tfin){
            *tfin=packet->delivery_time+tbw;
        }
        tbw=0;
        for (int i=min_prog;i<readychunks->Qsize;i++){
            tbw+=readychunks->getChunk(i)->wcet;
        }
        if(packet->delivery_time+tbw<*tfin_prev_max){
            *tfin_prev_max=packet->delivery_time+tbw;
        }

        normalizeProgress(advances,min_prog,advance_prefix);
        readychunks->pop(min_prog);
    }

}


vector<Timeslot>* schedulerLPIAsyncCom(Job *jobs,Task *tasks,int* apis,int schedulejobnum,int timeout,bool EDF,vector<Overhead> *schedulingO, vector<Overhead> *agreementO){
    vector<Timeslot> *timeslots=new vector<Timeslot>[corenum];
    vector<Timeslot> newtimeslots;
    long end_t;
    long *tfin_prev_max=new long[corenum];
    int *advance_prefix=new int[corenum];
    if (schedulejobnum<=jobnum)
        end_t=jobs[schedulejobnum-1].deadline;
    else
        end_t=jobs[jobnum-1].deadline;
    long *releasetimes=new long[tasknum];
    int pos=0;
    long *tfin=new long[corenum];
    long *tlasts=new long[corenum];
    ChunkBuffer *readychunks=new ChunkBuffer[corenum];
    JobQueue *readyjobs=new JobQueue[corenum];
    int start_chunk; 
    int* advances=new int[corenum];
    bool* running=new bool[corenum];
    vector<Packet> received_buffer;
    for(int i=0;i<corenum;i++){
        advance_prefix[i]=0;
        tfin_prev_max[i]=0;
        readychunks[i].constract(chunknum,i);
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
        // if(t==3772)
        //     cout<<"HERE"<<endl;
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
                if(readychunks[i].Qsize>advances[i] || readyjobs[i].Qsize>0){
                    #if debug_com1==1
                        cout<<endl<<"advance before: "<<advances[i]<<endl;
                        cout<<"t:"<<t<<" next_t:"<<next_t<<"wcet: "<<readychunks.at(0).wcet<<" aet["<<i<<"]="<<readychunks.at(0).aets[i]<<endl;
                    #endif
                    newtimeslots=scheduleUntilLPI(&(readychunks[i]),&(readyjobs[i]),&(running[i]),&(advances[i]),releasetimes,tasks,apis,&(tlasts[i]),i,t,next_t,EDF,&(tfin[i]),&(tfin_prev_max[i]),schedulingO);
                    // cout<<endl<<"advance after: "<<advances[i]<<endl;
                
                    timeslots[i].insert(timeslots[i].end(), newtimeslots.begin(), newtimeslots.end());
                }
            }
            if(received_buffer.size()>0 && next_t==received_buffer[0].delivery_time){
                #if debug_com1==1
                cout<<"******************************************************"<<endl;
                cout<<"before before, before slow normalization at time:"<<next_t<<endl;
                for(int i=0;i<corenum;i++){
                    cout<<"advance "<<i<<": "<<advance_prefix<<"+"<<advances[i]<<" running "<<i<<": "<<running[i]<<" tlast "<<i<<": "<<tlasts[i]<<endl;
                }
                #endif
                for(int i=0;i<corenum;i++){
                    NormalizeBySlowCoreAsync(&(readychunks[i]),&(advances[i]),&(running[i]),&(advance_prefix[i]),&(tfin_prev_max[i]), &(tfin[i]),&(received_buffer[0]));
                }
                #if debug_com1==1
                cout<<"before before, after slow normalization at time:"<<next_t<<endl;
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
        #if debug_com1==1
        cout<<"##############################################"<<endl;
        cout<<"before at time:"<<t<<" next_t is:"<<next_t<<endl;
        for(int i=0;i<corenum;i++){
            cout<<"advance "<<i<<": "<<advance_prefix<<"+"<<advances[i]<<" running "<<i<<": "<<running[i]<<endl;
        }
        #endif
        for(int i=0; i<corenum;i++){
            NormalizeByWCP(&(readychunks[i]),&(advances[i]),&(running[i]),&(advance_prefix[i]),&(tfin_prev_max[i]),&(tfin[i]),next_eve);
        }
        #if debug_com1==1
        cout<<"after: size of readyqueue:"<<readychunks.size()<<endl;
        for(int i=0;i<corenum;i++){
            cout<<"advance "<<i<<" :"<<advance_prefix<<"+"<<advances[i]<<" running "<<i<<": "<<running[i]<<endl;
        }
        #endif
        // for(int i=0;i<corenum;i++)
        //     cout<<"time "<< t<<" core "<<i<<" tlast="<<tlasts[i]<<endl;
        // cout<<endl;
        // sleep(1);
        // if(received_buffer.size()<1000){
        received_buffer.push_back(Packet(advances,advance_prefix,running,next_eve,next_eve+timeout));
        // }
        // cout<<"queue size: "<<readychunks.size()<<" packet size:"<<received_buffer.size()<<endl;
        // cout<<t<<endl;
        // for(int i=0;i<corenum;i++){
        //     if(readychunks[0].Qsize>0)
        //         if(readychunks[0].Qsize!=readychunks[i].Qsize || readychunks[0].Qstart!=readychunks[i].Qstart || readychunks[0].chunks[readychunks[0].Qstart].job->jid!=readychunks[i].chunks[readychunks[0].Qstart].job->jid){
        //             cout<<"WHAT core "<<i<<endl;
        //         }
        // }
        while(pos<jobnum && jobs[pos].release<=next_eve)
        {
        for(int i=0;i<corenum;i++){
            releaseJobLPINoCom(&(readychunks[i]),&(readyjobs[i]),releasetimes, tasks,  apis ,&(tfin_prev_max[i]),&(tfin[i]) , next_eve, jobs[pos],EDF,&(advances[i]),&(running[i]),agreementO);
        }
        releasetimes[jobs[pos].tid]=jobs[pos].release;
        pos++;
        
        }
        t=min(end_t,next_eve);
    }
    return timeslots;
}

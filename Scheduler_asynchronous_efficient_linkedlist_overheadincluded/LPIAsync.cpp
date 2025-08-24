#include "LPIAsync.h"
#include "LPINoCom.h"
#include "release_common.h"
#include "LPI.h"


void NormalizeBySlowCoreAsync(Task* tasks, ExeQueue *exequeue, int*advances,bool *running,int *advance_prefix, long *tfin_prev_max,long *tfin, Packet *packet,int t){

    int sc=findSlowCore(packet->advances,packet->running);
    int min_prog=(packet->advances[sc]+packet->advances_prefix[sc])-(*advance_prefix);
    if(min_prog>0){
        // cout<<"min_prog: "<<min_prog<<endl;
        long tbw=exequeue->safejobs->get_wcp_progress(tasks,*advances+int(*running))-exequeue->safejobs->get_wcp_progress(tasks,min_prog);
        if(t+tbw<*tfin){
            *tfin=t+tbw;
        }
        tbw=exequeue->safejobs->get_wcp(tasks)-exequeue->safejobs->get_wcp_progress(tasks,min_prog);
        if(t+tbw<*tfin_prev_max){
            *tfin_prev_max=t+tbw;
        }
        normalizeProgress(advances,min_prog,advance_prefix);
        exequeue->normalize(min_prog);
    }

}


vector<Timeslot>* schedulerLPIAsyncCom(Job *jobs,Task *tasks,int* apis,int schedulejobnum,int timeout,bool EDF,int *schedulingoverhead,int *agreementoverhead,vector<Overhead> *schedulingO, vector<Overhead> *agreementO){
    vector<Timeslot> *timeslots=new vector<Timeslot>[corenum];
    vector<Timeslot> newtimeslots;
    int scheduling_cal_threashold=*max_element(schedulingoverhead, schedulingoverhead + tasknum);
    int max_agreement_overhead=*max_element(agreementoverhead, agreementoverhead + tasknum);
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
    JobQueue *readyjobs=new JobQueue[corenum];
    ExeQueue *exequeues=new ExeQueue[corenum];
    int start_chunk; 
    int* advances=new int[corenum];
    bool* running=new bool[corenum];
    vector<Packet> received_buffer;
    long *t=new long[corenum];
    for(int i=0;i<corenum;i++){
        t[i]=0;
        advance_prefix[i]=0;
        tfin_prev_max[i]=0;
        running[i]=false;
        advances[i]=0;
        tlasts[i]=0;
        tfin[i]=0;
    }
    for(int i=0;i<tasknum;i++){
        releasetimes[i]=LONG_MIN;
    }
    
    long next_t=0;
    long next_eve=0;
    while(next_t<end_t){
        if(pos>=jobnum)
            next_eve=end_t;
        else
            next_eve=jobs[pos].release;
        while(next_t<next_eve){
            if(received_buffer.size()>0){
                next_t=min(received_buffer[0].delivery_time,next_eve);}
            else{
                next_t=next_eve;
            }
            // cout<<next_t<<endl;
            // if(next_t==1356297)
            //     cout<<"HERE"<<endl;
            for(int i=0;i<corenum;i++){
                if(t[i]<next_t && (exequeues[i].getChunk()!=NULL || readyjobs[i].Qsize>0)){
                    #if debug_com1==1
                        cout<<endl<<"advance before: "<<advances[i]<<endl;
                        cout<<"t:"<<t<<" next_t:"<<next_t<<"wcet: "<<readychunks.at(0).wcet<<" aet["<<i<<"]="<<readychunks.at(0).aets[i]<<endl;
                    #endif
                    newtimeslots=scheduleUntilLPI(&(exequeues[i]),&(readyjobs[i]),&(running[i]),&(advances[i]),releasetimes,tasks,apis,&(tlasts[i]),i,&(t[i]),next_t,EDF,&(tfin[i]),&(tfin_prev_max[i]),scheduling_cal_threashold,schedulingoverhead,schedulingO);
                    // cout<<endl<<"advance after: "<<advances[i]<<endl;
                
                    timeslots[i].insert(timeslots[i].end(), newtimeslots.begin(), newtimeslots.end());
                }
            }
            if(received_buffer.size()>0 && next_t>=received_buffer[0].delivery_time){
                #if debug_com1==1
                cout<<"******************************************************"<<endl;
                cout<<"before before, before slow normalization at time:"<<next_t<<endl;
                for(int i=0;i<corenum;i++){
                    cout<<"advance "<<i<<": "<<advance_prefix<<"+"<<advances[i]<<" running "<<i<<": "<<running[i]<<" tlast "<<i<<": "<<tlasts[i]<<endl;
                }
                #endif
                for(int i=0;i<corenum;i++){
                    NormalizeBySlowCoreAsync(tasks, &(exequeues[i]),&(advances[i]),&(running[i]),&(advance_prefix[i]),&(tfin_prev_max[i]), &(tfin[i]),&(received_buffer[0]),next_t);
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
            for(int i=0;i<corenum;i++){
                t[i]=max(t[i],next_t);
            }
        }
        #if debug_com1==1
        cout<<"##############################################"<<endl;
        cout<<"before at time:"<<t<<" next_t is:"<<next_t<<endl;
        for(int i=0;i<corenum;i++){
            cout<<"advance "<<i<<": "<<advance_prefix<<"+"<<advances[i]<<" running "<<i<<": "<<running[i]<<endl;
        }
        #endif
        for(int i=0; i<corenum;i++){
            NormalizeByWCP(&(exequeues[i]),&(advances[i]),&(running[i]),&(advance_prefix[i]),&(tfin_prev_max[i]),&(tfin[i]),next_eve);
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
            // cout<<"Release! J("<<jobs[pos].tid<<","<<jobs[pos].jid<<")"<<endl;
            for(int i=0;i<corenum;i++){
                // tfin_prev_max[i]+=max_agreement_overhead;
                tfin[i]+=max_agreement_overhead;
                releaseJobLPINoCom(&(exequeues[i]),&(readyjobs[i]),releasetimes, tasks,  apis ,&(tfin_prev_max[i]),&(tfin[i]) , &(t[i]), jobs[pos],EDF,&(advances[i]),&(running[i]),agreementoverhead,agreementO);
                // if(tfin_prev_max[0]!=tfin_prev_max[i]){
                //     cout<<"WHAT at t:"<<t[0]<<"! different tfin_max! "<<"tfin0: "<<tfin_prev_max[0]<<" tfin"<<i<<":"<<tfin_prev_max[i]<<endl;
                // }
            }
            releasetimes[jobs[pos].tid]=jobs[pos].release;
            pos++;
        
        }
        next_t=min(end_t,next_eve);
        for(int i=0;i<corenum;i++)
            t[i]=max(t[i],min(end_t,next_eve));
    }
    return timeslots;
}

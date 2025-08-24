#include "RodriguesNP.h"

vector<Timeslot>* schedulerRodriguezNP(Job *jobs, Task *tasks, int schedulejobnum,int timeout){
    vector<Timeslot> *timeslots=new vector<Timeslot>[corenum];
    vector<Timeslot> newtimeslots;
    long infinit=numeric_limits<long>::max();
    int pos=0;
    vector<Job> readyjobs;
    int* advances=new int[corenum];
    bool* running=new bool[corenum];
    for(int i=0;i<corenum;i++){
        running[i]=false;
        advances[i]=0;
    }
    long t=0;
    long next_t=0;
    
    Packet packet(advances,running,-1,-1);
    while(pos<=schedulejobnum){
        if(pos>=schedulejobnum)
            next_t=infinit;
        else
            next_t=jobs[pos].release;

        for(int i=0;i<corenum;i++){
            if(readyjobs.size()>advances[i]){
            // cout<<endl<<"advance before: "<<advances[i]<<endl;
            newtimeslots=scheduleUntilRodriguezNP(&readyjobs,&(running[i]),&(advances[i]),i,t,next_t,jobnum);
            // cout<<endl<<"advance after: "<<advances[i]<<endl;
            timeslots[i].insert(timeslots[i].end(), newtimeslots.begin(), newtimeslots.end());
            }
        }

        if(pos>=schedulejobnum)
            break;
            
         for(int i=0;i<corenum;i++){
            if(readyjobs.size()>advances[i]){
            // cout<<endl<<"advance before: "<<advances[i]<<endl;
            newtimeslots=scheduleUntilRodriguezNP(&readyjobs,&(running[i]),&(advances[i]),i,next_t,next_t+timeout,advances[i]+running[i]);
            // cout<<endl<<"advance after: "<<advances[i]<<endl;
            timeslots[i].insert(timeslots[i].end(), newtimeslots.begin(), newtimeslots.end());
            }
        }
        packet.update(advances,running,next_t,next_t+timeout);
        next_t=next_t+timeout;

        int sc=findSlowCore(packet.advances,packet.running);
        int min_prog=packet.advances[sc];
        normalizeQueueNP(&readyjobs,min_prog);
        normalizeProgressesNP(advances,min_prog);
        normalizeProgressesNP(packet.advances,min_prog);
    
        while(pos<schedulejobnum && jobs[pos].release<=next_t){
            releaseJobRodriguezNP(&readyjobs,packet.advances,packet.running,jobs[pos].copy());
            pos++;
        }
        t=next_t;
    }
    return timeslots;
}





/*
Schedule released jobs on a core in the time between two consequtive interrupts (job releases) using rodrigues method
*/
vector<Timeslot> scheduleUntilRodriguezNP(vector<Job> *readyjobs,bool *running,int *advance,int core, long t,long end_t, int lockindex){
    vector<Timeslot> newslots;
    Job *nextjob;
    int elapse;
    // cout<<"core "<<core<<":"<<endl;
    while(t<end_t){
        if(*advance>=(*readyjobs).size() || *advance>=lockindex){
            break;
        }
        nextjob=&((*readyjobs).at(*advance));
        elapse=(*nextjob).AETs[core];
        if(elapse>(end_t-t))
        {
            elapse=end_t-t;
            // cout<<endl<<"Preempting--> "<<"AET is: "<<(*nextjob).AETs[core]<<", end_t - t: "<<end_t-t<<", t: "<<t<<endl;
            (*nextjob).AETs[core]=(*nextjob).AETs[core]-elapse;
            newslots.push_back(Timeslot(t,t+elapse,nextjob->tid,nextjob->jid,'r'));
            // printTimeSlot(*(newslots.end()-1));
            *running=true;
            break;
        }
        else{
            newslots.push_back(Timeslot(t,t+elapse,nextjob->tid,nextjob->jid,'e'));
            (*nextjob).AETs[core]=0;
            // printTimeSlot(*(newslots.end()-1));
            ++(*advance);
            *running=false;
        }
        t=t+elapse;
    }
    return newslots;
}

int findInsersionPointRodriguezNP(vector<Job> *readyjobs, int*advances, bool *running, Job *job)
{
    int fc=findFastCore(advances,running);
    int insersion_point=advances[fc]+int(running[fc]);
    while(insersion_point<(*readyjobs).size()){
        if((*readyjobs).at(insersion_point).priority>job->priority)
            break;
        insersion_point++;
    }
    return insersion_point;
}

int releaseJobRodriguezNP(vector<Job> *readyjobs,int *advances,bool* running,Job *job){
    // cout<<"size after erase: "<<readyjobs->size()<<endl;

    int insersion_point=findInsersionPointRodriguezNP(readyjobs,advances,running,job);
    
    (*readyjobs).insert((*readyjobs).begin()+insersion_point, *job);

    return insersion_point;

    // cout<<"insersion_point: "<<insersion_point<<endl;
}

// vector<Timeslot>* schedulerRodriguezNP(Job *jobs, Task *tasks, int schedulejobnum){
//     vector<Timeslot> *timeslots=new vector<Timeslot>[corenum];
//     vector<Timeslot> newtimeslots;
//     long end_t;
//     if (schedulejobnum<=jobnum)
//         end_t=jobs[schedulejobnum-1].deadline;
//     else
//         end_t=jobs[jobnum-1].deadline;
//     int pos=0;
//     vector<Job> readyjobs;
//     int* advances=new int[corenum];
//     bool* running=new bool[corenum];
//     for(int i=0;i<corenum;i++){
//         running[i]=false;
//         advances[i]=0;
//     }
//     long t=0;
//     long next_t;
//     while(t<end_t){
//         if(pos>=jobnum)
//             next_t=end_t;
//         else
//             next_t=jobs[pos].release;
//         for(int i=0;i<corenum;i++){
//             if(readyjobs.size()>advances[i]){
//             // cout<<endl<<"advance before: "<<advances[i]<<endl;
//             newtimeslots=scheduleUntilRodriguezNP(&readyjobs,&(running[i]),&(advances[i]),i,t,next_t);
//             // cout<<endl<<"advance after: "<<advances[i]<<endl;
//             timeslots[i].insert(timeslots[i].end(), newtimeslots.begin(), newtimeslots.end());
//             }
//         }
//         int sc=findSlowCore(advances,running);
//         int min_prog=advances[sc];
//         normalizeQueueNP(&readyjobs,min_prog);
//         normalizeProgressesNP(advances,min_prog);
//         while(pos<jobnum && jobs[pos].release<=next_t)
//         {
//         releaseJobRodriguezNP(&readyjobs,advances,running,jobs[pos].copy());
//         // cout<<"readyjobs at time "<<next_t<<" are: "<<endl;
//         // for(int i=0;i<readyjobs.size();i++){
//         //     printJob(&(readyjobs.at(i)));
//         //     cout<<", ";
//         // }
//         // cout<<"Advances are: "<<endl;
//         // for(int i=0;i<corenum;i++)
//         //     cout<<advances[i]<<", ";
//         // cout<<endl;
//         pos++;
//         }
//         t=min(end_t,next_t);
//     }
//     return timeslots;
// }

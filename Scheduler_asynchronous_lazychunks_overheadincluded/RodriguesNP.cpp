#include "RodriguesNP.h"

vector<Timeslot>* schedulerRodriguezNP(Job *jobs, Task *tasks, int schedulejobnum,int timeout){
    vector<Timeslot> *timeslots=new vector<Timeslot>[corenum];
    vector<Timeslot> newtimeslots;
    long end_t;
    if (schedulejobnum<=jobnum)
        end_t=jobs[schedulejobnum-1].deadline;
    else
        end_t=jobs[jobnum-1].deadline;
    int released_pos=0;
    int inserted_pos=0;
    vector<Job> readyjobs;
    int* advances=new int[corenum];
    bool* running=new bool[corenum];
    for(int i=0;i<corenum;i++){
        running[i]=false;
        advances[i]=0;
    }
    long t=0;
    long next_t=0;
    long next_rec=end_t;
    
    Packet packet(advances,running,-1,-1);
    while(t<end_t){
        if(inserted_pos>=jobnum || !packet.isValid())
            next_rec=end_t;
        while(t<next_rec){
            if(released_pos<jobnum && jobs[released_pos].release<=t){
                if(packet.delivery_time<t){
                    packet.update(advances,running,t,t+timeout);
                    next_rec=packet.delivery_time;
                }
                while(released_pos<jobnum && jobs[released_pos].release<=t){
                    released_pos++;
                }
            }
            if(released_pos<jobnum)
                next_t=min(jobs[released_pos].release,next_rec);
            else
                next_t=next_rec;
            for(int i=0;i<corenum;i++){
                if(readyjobs.size()>advances[i]){
                // cout<<endl<<"advance before: "<<advances[i]<<endl;
                newtimeslots=scheduleUntilRodriguezNP(&readyjobs,&(running[i]),&(advances[i]),i,t,next_t,&packet);
                // cout<<endl<<"advance after: "<<advances[i]<<endl;
                timeslots[i].insert(timeslots[i].end(), newtimeslots.begin(), newtimeslots.end());
                }
            }
            t=next_t;
        }
        if(packet.delivery_time<=next_t){
            int sc=findSlowCore(packet.advances,packet.running);
            int min_prog=packet.advances[sc];
            normalizeQueueNP(&readyjobs,min_prog);
            normalizeProgressesNP(advances,min_prog);
            normalizeProgressesNP(packet.advances,min_prog);
            while(inserted_pos<jobnum && jobs[inserted_pos].release+timeout<=next_t)
            {
            releaseJobRodriguezNP(&readyjobs,packet.advances,packet.running,jobs[inserted_pos].copy());
            inserted_pos++;
            }
            packet.invalidate();
        }
        t=min(end_t,next_t);
    }
    return timeslots;
}





/*
Schedule released jobs on a core in the time between two consequtive interrupts (job releases) using rodrigues method
*/
vector<Timeslot> scheduleUntilRodriguezNP(vector<Job> *readyjobs,bool *running,int *advance,int core, long t,long end_t, Packet *packet){
    vector<Timeslot> newslots;
    Job *nextjob;
    int elapse;
    // cout<<"core "<<core<<":"<<endl;
    while(t<end_t){
        if(*advance>=(*readyjobs).size()){
            break;
        }
        nextjob=&((*readyjobs).at(*advance));
        elapse=(*nextjob).AETs[core];
        if(packet!=NULL && *running==false && packet->delivery_time>t && ((*advance) > packet->advances[core])){
            break;
        }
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
            // cout<<"advance: "<<*advance<<", queuesize: "<<(*readyjobs).size()<<endl;
            // for(int i=0;i<readyjobs.size();i++)
            //     printJob(&(readyjobs.at(i)));
            // cout<<endl<<"AET is: "<<(*nextjob).AETs[core]<<", end_t - t: "<<end_t-t<<", t: "<<t<<endl;
            if((*nextjob).AETs[core]>0){
            newslots.push_back(Timeslot(t,t+elapse,nextjob->tid,nextjob->jid,'e'));
            (*nextjob).AETs[core]=0;
            }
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

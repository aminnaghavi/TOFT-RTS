#include "WangNP.h"
#include "RodriguesNP.h"


vector<Timeslot>* schedulerWangNP(Job *jobs, Task *tasks, int schedulejobnum,int timeout){
    vector<Timeslot> *timeslots=new vector<Timeslot>[corenum];
    vector<Timeslot> newtimeslots;
    long infinit=numeric_limits<long>::max();
    int release_pos=0;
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
            
        release_pos=pos;
            
        for(int i=0;i<corenum;i++){
            if(readyjobs.size()>advances[i]){
            // cout<<endl<<"advance before: "<<advances[i]<<endl;
            newtimeslots=scheduleUntilRodriguezNP(&readyjobs,&(running[i]),&(advances[i]),i,next_t,next_t+timeout,jobnum);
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

        int inspoint=readyjobs.size();

        while(pos<schedulejobnum && jobs[pos].release<=next_t){
            inspoint=releaseJobWangNP(&readyjobs,packet.advances,packet.running,jobs[pos].copy());
            rollbackWangNP(&readyjobs,advances,running,tasks,inspoint);
            pos++;
        }
        t=next_t;
    }
    return timeslots;
}



void releaseJobWorstCase(vector<Job> *readyjobs,int *advance,bool running,Job job){
    // cout<<"size before erase: "<<readyjobs->size()<<endl;
    (*readyjobs).erase((*readyjobs).begin(),(*readyjobs).begin()+*advance);
    *advance=0;

    int insersion_point=*advance+int(running);
    while(insersion_point<(*readyjobs).size()){
        if((*readyjobs).at(insersion_point).priority>job.priority)
            break;
        insersion_point++;
    }

    (*readyjobs).insert((*readyjobs).begin()+insersion_point, job);

    // cout<<"insersion_point: "<<insersion_point<<endl;
}

int findInsersionPointWangNP(vector<Job> *readyjobs, int*advances, bool *running, Job *job)
{
    int insersion_point=findAverageProgress(advances,running);
    while(insersion_point<(*readyjobs).size()){
        if((*readyjobs).at(insersion_point).priority>job->priority)
            break;
        insersion_point++;
    }
    return insersion_point;
}

int releaseJobWangNP(vector<Job> *readyjobs,int *advances,bool* running,Job *job){
    // cout<<"size after erase: "<<readyjobs->size()<<endl;

    int insersion_point=findInsersionPointWangNP(readyjobs,advances,running,job);
    // Rollback
    
    (*readyjobs).insert((*readyjobs).begin()+insersion_point, *job);

    return insersion_point;

}

void rollbackWangNP(vector<Job> *readyjobs,int *advances,bool* running,Task *tasks, int min_inspoint){
    for(int c=0;c<corenum;c++){
    if(advances[c]>=min_inspoint){
        for(int p=min_inspoint;p<=advances[c];p++){
            int taskid=(*readyjobs).at(p).tid;
            int jobid=(*readyjobs).at(p).jid;
            (*readyjobs).at(p).AETs[c]=tasks[taskid].jobs.at(jobid).AETs[c];
        }
        advances[c]=min_inspoint;
        running[c]=false;
        }
    }
}

// vector<Timeslot>* schedulerWangNP(Job *jobs,Task *tasks, int schedulejobnum,int timeout){
//     vector<Timeslot> *timeslots=new vector<Timeslot>[corenum];
//     vector<Timeslot> newtimeslots;
//     long end_t;
//     if (schedulejobnum<=schedulejobnum)
//         end_t=jobs[schedulejobnum-1].deadline;
//     else
//         end_t=jobs[schedulejobnum-1].deadline;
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
//         if(pos>=schedulejobnum)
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
//         while(pos<schedulejobnum && jobs[pos].release<=next_t)
//         {
//         releaseJobWangNP(&readyjobs,advances,running,jobs[pos].copy(),tasks);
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

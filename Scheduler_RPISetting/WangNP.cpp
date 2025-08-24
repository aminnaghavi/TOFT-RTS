#include "WangNP.h"
#include "RodriguesNP.h"


vector<Timeslot>* schedulerWangNP(Job *jobs, Task *tasks, int schedulejobnum,int timeout){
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
            releaseJobWangNP(&readyjobs,packet.advances,packet.running,jobs[inserted_pos].copy(),tasks);
            inserted_pos++;
            }
            packet.invalidate();
        }
        t=min(end_t,next_t);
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

void releaseJobWangNP(vector<Job> *readyjobs,int *advances,bool* running,Job *job,Task *tasks){
    // cout<<"size after erase: "<<readyjobs->size()<<endl;

    int insersion_point=findInsersionPointWangNP(readyjobs,advances,running,job);
    // Rollback
    
    (*readyjobs).insert((*readyjobs).begin()+insersion_point, *job);

    for(int i=0;i<corenum;i++)
        if(advances[i]>=insersion_point){
            for(advances[i];advances[i]>=insersion_point;advances[i]--){
                int taskid=(*readyjobs).at(advances[i]).tid;
                int jobid=(*readyjobs).at(advances[i]).jid;
                (*readyjobs).at(advances[i]).AETs[i]=tasks[taskid].jobs.at(jobid).AETs[i];
            }
            advances[i]=insersion_point;
            running[i]=false;
            }
    // cout<<"insersion_point: "<<insersion_point<<endl;
}


// vector<Timeslot>* schedulerWangNP(Job *jobs,Task *tasks, int schedulejobnum,int timeout){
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

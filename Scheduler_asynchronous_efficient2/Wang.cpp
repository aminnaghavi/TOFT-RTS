#include "Wang.h"
#include "Rodrigues.h"

int findAverageProgress(int *advances,bool *running){
    int* vals=new int[corenum];
    for(int i=0;i<corenum;i++){
        vals[i]=advances[i]+int(running[i]);
    }
    sort(vals,vals+corenum);
    return vals[(int)(floor(corenum/2))];
}

int findInsersionPointWang(vector<Chunk> *readychunks, int*advances, bool *running, Job job)
{
    int insersion_point=findAverageProgress(advances,running);
    while(insersion_point<(*readychunks).size()){
        if((*readychunks).at(insersion_point).job->priority>job.priority)
            break;
        insersion_point++;
    }
    return insersion_point;
}

void releaseJobWang(vector<Chunk> *readychunks,int *advances,bool* running,Job job,Task *tasks){
    // cout<<"size after erase: "<<readychunks->size()<<endl;

    int insersion_point=findInsersionPointWang(readychunks,advances,running,job);
    // Rollback
    
    (*readychunks).insert((*readychunks).begin()+insersion_point, job.chunks->begin(), job.chunks->end());

    for(int i=0;i<corenum;i++)
        if(advances[i]>=insersion_point){
            for(advances[i];advances[i]>=insersion_point;advances[i]--){
                int taskid=(*readychunks).at(advances[i]).job->tid;
                int jobid=(*readychunks).at(advances[i]).job->jid;
                int chunkid=(*readychunks).at(advances[i]).cid;
                (*readychunks).at(advances[i]).aets[i]=tasks[taskid].jobs[jobid].chunks->at(chunkid).aets[i];
            }
            advances[i]=insersion_point;
            running[i]=false;
            }
    // cout<<"insersion_point: "<<insersion_point<<endl;
}

vector<Timeslot>* schedulerWang(Job *jobs, Task *tasks, int schedulejobnum,int timeout){
    vector<Timeslot> *timeslots=new vector<Timeslot>[corenum];
    vector<Timeslot> newtimeslots;
    long end_t;
    if (schedulejobnum<=jobnum)
        end_t=jobs[schedulejobnum-1].deadline;
    else
        end_t=jobs[jobnum-1].deadline;
    int released_pos=0;
    int inserted_pos=0;
    vector<Chunk> readychunks;
    int* advances=new int[corenum];
    bool* running=new bool[corenum];
    for(int i=0;i<corenum;i++){
        running[i]=false;
        advances[i]=0;
    }
    long t=0;
    long next_t=0;
    long next_rec=0;
    
    next_t=jobs[0].release;
    Packet packet=Packet(advances,-1,running,NULL,next_t,next_t+timeout);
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
                // cout<<endl<<"advance before: "<<advances[i]<<endl;
                newtimeslots=scheduleUntilRodriguez(&readychunks,&(running[i]),&(advances[i]),i,t,next_t,&packet);
                // cout<<endl<<"advance after: "<<advances[i]<<endl;
                timeslots[i].insert(timeslots[i].end(), newtimeslots.begin(), newtimeslots.end());
                }
            }
            if(released_pos<jobnum && jobs[released_pos].release==next_t){
                if(packet.delivery_time<next_t){
                    packet.update(advances,-1,running,NULL,next_t,next_t+timeout);
                }
                while(released_pos<jobnum && jobs[released_pos].release==next_t){
                    released_pos++;
                }
            }
            t=next_t;
        }
        if(packet.delivery_time==next_rec){
            int sc=findSlowCore(packet.advances,packet.running);
            int min_prog=packet.advances[sc];
            normalizeQueue(&readychunks,min_prog);
            normalizeProgresses(advances,min_prog);
            normalizeProgresses(packet.advances,min_prog);
            while(inserted_pos<jobnum && jobs[inserted_pos].release<=next_rec)
            {
            releaseJobWang(&readychunks,packet.advances,packet.running,jobs[inserted_pos],tasks);
            inserted_pos++;
            }
        }
        t=min(end_t,next_t);
    }
    return timeslots;
}
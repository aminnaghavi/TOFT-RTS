#include "Wang.h"
#include "Rodrigues.h"

int findInsersionPointWang(vector<ChunkData> *readychunks, int*advances, bool *running, Job *job)
{
    int insersion_point=findAverageProgress(advances,running);
    while(insersion_point<(*readychunks).size()){
        if((*readychunks).at(insersion_point).job->priority>job->priority)
            break;
        insersion_point++;
    }
    return insersion_point;
}

int releaseJobWang(vector<ChunkData> *readychunks,int *advances,bool* running,Job *job){
    // cout<<"size after erase: "<<readychunks->size()<<endl;

    int insersion_point=findInsersionPointWang(readychunks,advances,running,job);
    // Rollback
    
    (*readychunks).insert((*readychunks).begin()+insersion_point, job->chunksdata->begin(), job->chunksdata->end());

    return insersion_point;

}

void rollbackWang(vector<ChunkData> *readychunks,int *advances,bool* running,Task *tasks, int min_inspoint){
    for(int c=0;c<corenum;c++){
        if(advances[c]>=min_inspoint){
            for(int p=min_inspoint;p<=advances[c];p++){
                int taskid=(*readychunks).at(p).job->tid;
                int jobid=(*readychunks).at(p).job->jid;
                int chunkid=(*readychunks).at(p).cid;
                (*readychunks).at(p).aets[c]=tasks[taskid].jobs[jobid].chunksdata->at(chunkid).aets[c];
            }
            advances[c]=min_inspoint;
            running[c]=false;
        }
    }
}

vector<Timeslot>* schedulerWang(Job *jobs, Task *tasks, int schedulejobnum,int timeout){
    vector<Timeslot> *timeslots=new vector<Timeslot>[corenum];
    vector<Timeslot> newtimeslots;
    long infinit=numeric_limits<long>::max();
    int pos=0;
    vector<ChunkData> readychunks;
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
            if(readychunks.size()>advances[i]){
            // cout<<endl<<"advance before: "<<advances[i]<<endl;
            newtimeslots=scheduleUntilRodriguez(&readychunks,&(running[i]),&(advances[i]),i,t,next_t,jobnum);
            // cout<<endl<<"advance after: "<<advances[i]<<endl;
            timeslots[i].insert(timeslots[i].end(), newtimeslots.begin(), newtimeslots.end());
            }
        }

        if(pos>=schedulejobnum)
            break;

        for(int i=0;i<corenum;i++){
            if(readychunks.size()>advances[i]){
            newtimeslots=scheduleUntilRodriguez(&readychunks,&(running[i]),&(advances[i]),i,next_t,next_t+timeout,jobnum);
            timeslots[i].insert(timeslots[i].end(), newtimeslots.begin(), newtimeslots.end());
            }
        }

        packet.update(advances,running,next_t,next_t+timeout);
        next_t=next_t+timeout;
        
        int sc=findSlowCore(packet.advances,packet.running);
        int min_prog=packet.advances[sc];
        normalizeQueue(&readychunks,min_prog);
        normalizeProgresses(advances,min_prog);
        normalizeProgresses(packet.advances,min_prog);
    
        int inspoint=readychunks.size();
        
        while(pos<schedulejobnum && jobs[pos].release<=next_t){
            inspoint=releaseJobWang(&readychunks,packet.advances,packet.running,jobs[pos].copy());
            rollbackWang(&readychunks,advances,running,tasks,inspoint);
            pos++;
        }
        t=next_t;
    }
    return timeslots;
}

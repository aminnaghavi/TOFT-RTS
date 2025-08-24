#include "Rodrigues.h"

vector<Timeslot> scheduleUntilRodriguez(vector<ChunkData> *readychunks,bool *running,int *advance,int core, long t,long end_t, int lockindex){
    vector<Timeslot> newslots;
    ChunkData *nextchunk;
    int elapse;
    // cout<<"core "<<core<<":"<<endl;
    while(t<end_t){
        if(*advance>=(*readychunks).size() || *advance>=lockindex){
            break;
        }
        nextchunk=&((*readychunks).at(*advance));
        elapse=(*nextchunk).aets[core];
        // if(packet!=NULL && *running==false && packet->delivery_time>t && ((*advance) > packet->advances[core])){
        //     break;
        // }

        if(elapse>(end_t-t))
        {
            elapse=end_t-t;
            // cout<<endl<<"Preempting--> "<<"AET is: "<<(*nextchunk).aets[core]<<", end_t - t: "<<end_t-t<<", t: "<<t<<endl;
            (*nextchunk).aets[core]=(*nextchunk).aets[core]-elapse;
            newslots.push_back(Timeslot(t,t+elapse,nextchunk->job->tid,nextchunk->job->jid,nextchunk->cid,'r'));
            // printTimeSlot(*(newslots.end()-1));
            *running=true;
            break;
        }
        else{
            if((*nextchunk).cid+1>=(*nextchunk).job->chunksnum)
                newslots.push_back(Timeslot(t,t+elapse,nextchunk->job->tid,nextchunk->job->jid,nextchunk->cid,'e'));
            else
                newslots.push_back(Timeslot(t,t+elapse,nextchunk->job->tid,nextchunk->job->jid,nextchunk->cid,'p'));
            (*nextchunk).aets[core]=0;
            // printTimeSlot(*(newslots.end()-1));
            ++(*advance);
            *running=false;
        }
        t=t+elapse;
    }
    return newslots;
}

int findInsersionPointRodriguez(vector<ChunkData> *readychunks, int*advances, bool *running, Job *job)
{
    int fc=findFastCore(advances,running);
    int insersion_point=advances[fc]+int(running[fc]);
    while(insersion_point<(*readychunks).size()){
        if((*readychunks).at(insersion_point).job->priority>job->priority)
            break;
        insersion_point++;
    }
    return insersion_point;
}


void releaseJobRodriguez(vector<ChunkData> *readychunks,int *advances,bool* running,Job *job){
    // cout<<"size after erase: "<<readychunks->size()<<endl;

    int insersion_point=findInsersionPointRodriguez(readychunks,advances,running,job);
    
    (*readychunks).insert((*readychunks).begin()+insersion_point, job->chunksdata->begin(), job->chunksdata->end());

    // cout<<"insersion_point: "<<insersion_point<<endl;
}

vector<Timeslot>* schedulerRodriguez(Job *jobs, Task *tasks, int schedulejobnum,int timeout){
    vector<Timeslot> *timeslots=new vector<Timeslot>[corenum];
    vector<Timeslot> newtimeslots;
    long infinit=numeric_limits<long>::max();
    int release_pos=0;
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
            newtimeslots=scheduleUntilRodriguez(&readychunks,&(running[i]),&(advances[i]),i,next_t,next_t+timeout,advances[i]+int(running[i]));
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

        while(pos<schedulejobnum && jobs[pos].release<=next_t){
            releaseJobRodriguez(&readychunks,packet.advances,packet.running,jobs[pos].copy());
            pos++;
        }
        t=next_t;
    }
    return timeslots;
}


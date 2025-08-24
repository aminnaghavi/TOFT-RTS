#include "Rodrigues.h"

vector<Timeslot> scheduleUntilRodriguez(vector<ChunkData> *readychunks,bool *running,int *advance,int core, long t,long end_t, Packet *packet){
    vector<Timeslot> newslots;
    ChunkData *nextchunk;
    int elapse;
    // cout<<"core "<<core<<":"<<endl;
    while(t<end_t){
        if(*advance>=(*readychunks).size()){
            break;
        }
        nextchunk=&((*readychunks).at(*advance));
        elapse=(*nextchunk).aets[core];
        if(packet!=NULL && *running==false && packet->delivery_time>t && ((*advance) > packet->advances[core])){
            break;
        }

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
            // cout<<"advance: "<<*advance<<", queuesize: "<<(*readychunks).size()<<endl;
            // for(int i=0;i<readychunks.size();i++)
            //     printJob(&(readychunks.at(i)));
            // cout<<endl<<"AET is: "<<(*nextchunk).aets[core]<<", end_t - t: "<<end_t-t<<", t: "<<t<<endl;
            if((*nextchunk).aets[core]>0){
            if((*nextchunk).cid+1==(*nextchunk).job->chunksnum)
                newslots.push_back(Timeslot(t,t+elapse,nextchunk->job->tid,nextchunk->job->jid,nextchunk->cid,'e'));
            else
                newslots.push_back(Timeslot(t,t+elapse,nextchunk->job->tid,nextchunk->job->jid,nextchunk->cid,'p'));
            (*nextchunk).aets[core]=0;
            }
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
    long end_t;
    if (schedulejobnum<=jobnum)
        end_t=jobs[schedulejobnum-1].deadline;
    else
        end_t=jobs[jobnum-1].deadline;
    int released_pos=0;
    int inserted_pos=0;
    vector<ChunkData> readychunks;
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
                if(readychunks.size()>advances[i]){
                // cout<<endl<<"advance before: "<<advances[i]<<endl;
                newtimeslots=scheduleUntilRodriguez(&readychunks,&(running[i]),&(advances[i]),i,t,next_t,&packet);
                // cout<<endl<<"advance after: "<<advances[i]<<endl;
                timeslots[i].insert(timeslots[i].end(), newtimeslots.begin(), newtimeslots.end());
                }
            }
            t=next_t;
        }
        if(packet.delivery_time<=next_t){
            int sc=findSlowCore(packet.advances,packet.running);
            int min_prog=packet.advances[sc];
            normalizeQueue(&readychunks,min_prog);
            normalizeProgresses(advances,min_prog);
            normalizeProgresses(packet.advances,min_prog);
            while(inserted_pos<jobnum && jobs[inserted_pos].release+timeout<=next_t)
            {
            releaseJobRodriguez(&readychunks,packet.advances,packet.running,jobs[inserted_pos].copy());
            inserted_pos++;
            }
            packet.invalidate();
        }
        t=min(end_t,next_t);
    }
    return timeslots;
}


#include "Rodrigues.h"

vector<Timeslot> scheduleUntilRodriguez(vector<Chunk> *readychunks,bool *running,int *advance,int core, long t,long end_t, Packet *packet){
    vector<Timeslot> newslots;
    Chunk *nextchunk;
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
            newslots.push_back(Timeslot(t,t+elapse,(*nextchunk),'r'));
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
                newslots.push_back(Timeslot(t,t+elapse,(*nextchunk),'e'));
            else
                newslots.push_back(Timeslot(t,t+elapse,(*nextchunk),'p'));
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

int findInsersionPointRodriguez(vector<Chunk> *readychunks, int*advances, bool *running, Job job)
{
    int fc=findFastCore(advances,running);
    int insersion_point=advances[fc]+int(running[fc]);
    while(insersion_point<(*readychunks).size()){
        if((*readychunks).at(insersion_point).job->priority>job.priority)
            break;
        insersion_point++;
    }
    return insersion_point;
}


void releaseJobRodriguez(vector<Chunk> *readychunks,int *advances,bool* running,Job job){
    // cout<<"size after erase: "<<readychunks->size()<<endl;

    int insersion_point=findInsersionPointRodriguez(readychunks,advances,running,job);
    
    (*readychunks).insert((*readychunks).begin()+insersion_point, job.chunks->begin(), job.chunks->end());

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
            releaseJobRodriguez(&readychunks,packet.advances,packet.running,jobs[inserted_pos]);
            inserted_pos++;
            }
        }
        t=min(end_t,next_t);
    }
    return timeslots;
}
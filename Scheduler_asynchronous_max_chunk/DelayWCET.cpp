#include "DelayWCET.h"

vector<Timeslot> scheduleUntilWCET(vector<Chunk> *readychunks,Task *tasks,bool *running,int *advance,long *idle_until,int core, long t,long end_t){
    vector<Timeslot> newslots;
    Chunk *nextchunk;
    int elapse;
    // cout<<"core "<<core<<":"<<endl;
    while(t<end_t){
        if((*idle_until)>t){
          t=*idle_until;
        continue;
        }

        if(*advance>=(*readychunks).size()){
            break;
        }
        nextchunk=&((*readychunks).at(*advance));
        elapse=(*nextchunk).aets[core];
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
            // if((*nextchunk).aets[core]>0){
            if((*nextchunk).cid+1==(*nextchunk).job->chunksnum)
                newslots.push_back(Timeslot(t,t+elapse,(*nextchunk),'e'));
            else
                newslots.push_back(Timeslot(t,t+elapse,(*nextchunk),'p'));
            (*nextchunk).aets[core]=0;
            (*idle_until)=t+elapse+(tasks[nextchunk->job->tid].chunk_wcets[nextchunk->cid]-tasks[nextchunk->job->tid].jobs[nextchunk->job->jid].chunks->at(nextchunk->cid).aets[core]);
            // }
            // printTimeSlot(*(newslots.end()-1));
            ++(*advance);
            *running=false;
        }
        t=t+elapse;
    }
    return newslots;
}

void releaseJobDelayWCET(vector<Chunk> *readychunks,int *advances,bool *running,Job job){
    // cout<<"size before erase: "<<readychunks->size()<<endl;
    (*readychunks).erase((*readychunks).begin(),(*readychunks).begin()+advances[0]);

    for(int i=0;i<corenum;i++)
        advances[i]=0;

    int insersion_point=advances[0]+int(running[0]);
    while(insersion_point<(*readychunks).size()){
        if((*readychunks).at(insersion_point).job->priority>job.priority)
            break;
        insersion_point++;
    }

    (*readychunks).insert((*readychunks).begin()+insersion_point, job.chunks->begin(), job.chunks->end());

    // cout<<"insersion_point: "<<insersion_point<<endl;
}

vector<Timeslot>* schedulerDelayWCET(Job *jobs, Task *tasks, int schedulejobnum){


    vector<Timeslot> *timeslots=new vector<Timeslot>[corenum];
    vector<Timeslot> newtimeslots;
    long end_t;
    if (schedulejobnum<=jobnum)
        end_t=jobs[schedulejobnum-1].deadline;
    else
        end_t=jobs[jobnum-1].deadline;
    int pos=0;
    vector<Chunk> readychunks;
    int* advances=new int[corenum];
    bool* running=new bool[corenum];
    long* idle_until=new long[corenum];;
    for(int i=0;i<corenum;i++){
        running[i]=false;
        advances[i]=0;
        idle_until[i]=0;
    }
    long t=0;
    long next_t;
    while(t<end_t){
        if(pos>=jobnum)
            next_t=end_t;
        else
            next_t=jobs[pos].release;
        for(int i=0;i<corenum;i++){
            if(readychunks.size()>advances[i]){
            // cout<<endl<<"advance before: "<<advances[i]<<endl;
            newtimeslots=scheduleUntilWCET(&readychunks,tasks,&(running[i]),&(advances[i]),&(idle_until[i]),i,t,next_t);
            // cout<<endl<<"advance after: "<<advances[i]<<endl;
            timeslots[i].insert(timeslots[i].end(), newtimeslots.begin(), newtimeslots.end());
            }
        }
        while(pos<jobnum && jobs[pos].release<=next_t)
        {
        releaseJobDelayWCET(&readychunks,advances,running,jobs[pos]);
        // cout<<"readychunks at time "<<next_t<<" are: "<<endl;
        // for(int i=0;i<readychunks.size();i++){
        //     printJob(&(readychunks.at(i)));
        //     cout<<", ";
        // }
        // cout<<"Advances are: "<<endl;
        // for(int i=0;i<corenum;i++)
        //     cout<<advances[i]<<", ";
        // cout<<endl;
        pos++;
        }
        t=min(end_t,next_t);
    }
    return timeslots;

}

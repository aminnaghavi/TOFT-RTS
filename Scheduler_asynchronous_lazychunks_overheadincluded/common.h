#ifndef COMMON_H_INCLUDDED
#define COMMON_H_INCLUDDED

#include <bits/stdc++.h>

#include <stdio.h>
#include <string.h>
#include <sstream>
#include <fstream>
#include <iostream>
#include <math.h> 
#include <sched.h>
#include <map>

#define CALCULATE_OVERHEAD 0
#define SORT_IMMINENT 0
#define DM_DEBUG 1
#define Print_Timeline 1
#define EDF_ENABLED 1

#define LPI_ENABLED 1
#define LPIZERO_ENABLED 1
#define RODRIGUEZ_ENABLED 1
#define RODRIGUEZNP_ENABLED 1
#define WANG_ENABLED 1
#define WANGNP_ENABLED 1
#define DELAYWCET_ENABLED 1
#define DELAYWCETNP_ENABLED 1
#define WCRT_ENABLED 1


#if CALCULATE_OVERHEAD == 1
    #include <sched.h>
    #include <chrono>
    using namespace std::chrono;
#endif

using namespace std;

extern int DM_count;
extern int jobnum;
extern int tasknum;
extern int corenum;
extern int chunknum;


class Chunk;
class ChunkData;
class JobQueue;
class JobNode;
// class JobList;
class Job;
class Job;

class Packet{
   public:
    int* advances;
    int* advances_prefix=NULL;
    bool* running;
    long* tlasts=NULL;
    long submission_time;
    long delivery_time;

    Packet(int* advances,
    int *advances_prefix,
    bool* running,
    long* tlasts,
    long submission_time,
    long delivery_time){
        this->advances=new int[corenum];
        this->advances_prefix=new int[corenum];
        this->running=new bool[corenum];
        if(tlasts!=NULL)
            this->tlasts=new long[corenum];
        else
            this->tlasts=NULL;
        for(int i=0;i<corenum;i++){
            this->advances_prefix[i]=advances_prefix[i];
            this->advances[i]=advances[i];
            this->running[i]=running[i];
            if(tlasts!=NULL)
                this->tlasts[i]=tlasts[i];
        }
        this->submission_time=submission_time;
        this->delivery_time=delivery_time;
    }

    Packet(int* advances,
    int *advances_prefix,
    bool* running,
    long submission_time,
    long delivery_time){
        this->advances=new int[corenum];
        this->advances_prefix=new int[corenum];
        this->running=new bool[corenum];
        for(int i=0;i<corenum;i++){
            this->advances_prefix[i]=advances_prefix[i];
            this->advances[i]=advances[i];
            this->running[i]=running[i];
        }
        this->submission_time=submission_time;
        this->delivery_time=delivery_time;
    }

    Packet(int* advances,
    bool* running,
    long submission_time,
    long delivery_time){
        this->advances=new int[corenum];
        this->running=new bool[corenum];
        for(int i=0;i<corenum;i++){
            this->advances[i]=advances[i];
            this->running[i]=running[i];
        }
        this->submission_time=submission_time;
        this->delivery_time=delivery_time;
    }

    void update(int* advances,
    int *advances_prefix,
    bool* running,
    long* tlasts,
    long submission_time,
    long delivery_time){
        for(int i=0;i<corenum;i++){
            this->advances_prefix[i]=advances_prefix[i];
            this->advances[i]=advances[i];
            this->running[i]=running[i];
            if(tlasts!=NULL)
                this->tlasts[i]=tlasts[i];
        }
        this->submission_time=submission_time;
        this->delivery_time=delivery_time;
    }

    void update(int* advances,
    int *advances_prefix,
    bool* running,
    long submission_time,
    long delivery_time){
        for(int i=0;i<corenum;i++){
            this->advances_prefix[i]=advances_prefix[i];
            this->advances[i]=advances[i];
            this->running[i]=running[i];
        }
        this->submission_time=submission_time;
        this->delivery_time=delivery_time;
    }

    void update(int* advances,
    bool* running,
    long submission_time,
    long delivery_time){
        for(int i=0;i<corenum;i++){
            this->advances[i]=advances[i];
            this->running[i]=running[i];
        }
        this->submission_time=submission_time;
        this->delivery_time=delivery_time;
    }

    Packet& operator=(const Packet& packet)
    {
        this->advances=new int[corenum];
        this->running=new bool[corenum];
        this->advances_prefix=new int[corenum];
        if(packet.tlasts!=NULL)
            this->tlasts=new long[corenum];
        else
            this->tlasts=NULL;
        for(int i=0;i<corenum;i++){
            this->advances_prefix[i]=packet.advances_prefix[i];
            this->advances[i]=packet.advances[i];
            this->running[i]=packet.running[i];
            if(packet.tlasts!=NULL)
                this->tlasts[i]=packet.tlasts[i];
        }
        this->submission_time=packet.submission_time;
        this->delivery_time=packet.delivery_time;
        return *this;
    }
    Packet(const Packet &packet){
        this->advances_prefix=new int[corenum];
        this->advances=new int[corenum];
        this->running=new bool[corenum];
        if(packet.tlasts!=NULL)
            this->tlasts=new long[corenum];
        else
            this->tlasts=NULL;
        for(int i=0;i<corenum;i++){
            this->advances_prefix[i]=packet.advances_prefix[i];
            this->advances[i]=packet.advances[i];
            this->running[i]=packet.running[i];
            if(packet.tlasts!=NULL)
                this->tlasts[i]=packet.tlasts[i];
        }
        this->submission_time=packet.submission_time;
        this->delivery_time=packet.delivery_time;
    }

    bool isValid(){
        if(this->delivery_time>0 && this->submission_time)
            return true;
        else
            return false;
    }

    void invalidate(){
        this->delivery_time=-1;
        this->submission_time=-1;
    }
    
    ~Packet() { 
        delete [] this->advances;
        delete [] this->running;
        if(this->tlasts!=NULL)
            delete [] this->tlasts;
    }
};

class ChunkData
{
public:
    int cid;
    int wcet;
    int *aets;
    Job *job;
    ChunkData(Job* job,int cid, int wcet,int* aets){
        this->job=job;
        this->cid=cid;
        this->wcet=wcet;
        this->aets=new int[corenum];
        for(int i=0;i<corenum;i++)
            this->aets[i]=aets[i];
    }
    ChunkData& operator=(const ChunkData& chunk)
    {
        this->job=chunk.job;
        this->cid=chunk.cid;
        this->wcet=chunk.wcet;
        this->aets=new int[corenum];
        for(int i=0;i<corenum;i++)
            this->aets[i]=chunk.aets[i];
        return *this;
    }
    ChunkData(const ChunkData &chunk){
        this->job=chunk.job;
        this->cid=chunk.cid;
        this->wcet=chunk.wcet;
        this->aets=new int[corenum];
        for(int i=0;i<corenum;i++)
            this->aets[i]=chunk.aets[i];
    }
    
    void fastCopy(ChunkData *chunk){
        this->job=chunk->job;
        this->cid=chunk->cid;
        this->wcet=chunk->wcet;
        this->aets=new int[corenum];
        for(int i=0;i<corenum;i++)
            this->aets[i]=chunk->aets[i];
        this->aets=chunk->aets;
    }

    ChunkData(){
        this->aets=new int[corenum];
        for(int i=0;i<corenum;i++)
            this->aets[i]=0;
    }
    ~ChunkData() { 
        delete [] this->aets;
    }
};

class Chunk
{
public:
    int cid;
    int last_chunk;
    int wcet;
    int aet;
    Job *job;
    Chunk(Job* job,int cid,int last_chunk, int wcet,int aet){
        this->job=job;
        this->cid=cid;
        this->last_chunk=last_chunk;
        this->wcet=wcet;
        this->aet=aet;
    }
    Chunk& operator=(const Chunk& chunk)
    {
        this->job=chunk.job;
        this->cid=chunk.cid;
        this->last_chunk=chunk.last_chunk;
        this->wcet=chunk.wcet;
        this->aet=chunk.aet;
        return *this;
    }
    Chunk(const Chunk &chunk){
        this->job=chunk.job;
        this->cid=chunk.cid;
        this->last_chunk=chunk.last_chunk;
        this->wcet=chunk.wcet;
        this->aet=chunk.aet;
    }
    
    void copyData(ChunkData *chunkdata,int core,int last_chunk){
        
        this->last_chunk=last_chunk;
        this->job=chunkdata->job;
        this->cid=chunkdata->cid;
        this->wcet=chunkdata->wcet;
        this->aet=chunkdata->aets[core];
    }

    void copyData(ChunkData *chunkdata,int core){
        
        this->last_chunk=chunkdata->cid;
        this->job=chunkdata->job;
        this->cid=chunkdata->cid;
        this->wcet=chunkdata->wcet;
        this->aet=chunkdata->aets[core];
    }

    Chunk(){

    }
};


class Job
{
    public:
    int tid;
    int jid;
    long priority;
    long release;
    int wcet;
    long deadline;
    int chunksnum;
    int firstchunk=0;
    int lastchunk;
    vector<ChunkData> *chunksdata;
    int *AETs;

    Job(int tid,
    int jid,
    long priority,
    long release,
    int wcet,
    long deadline,
    int chunksnum,
    vector<ChunkData> *chunksdata,
    int *AETs){
        this->tid=tid;
        this->jid=jid;
        this->priority=priority;
        this->release=release;
        this->wcet=wcet;
        this->deadline=deadline;
        this->chunksnum=chunksnum;
        this->firstchunk=0;
        this->lastchunk=chunksnum-1;
        this->chunksdata=chunksdata;
        this->AETs=AETs;
    }

    Job(int tid,
    int jid,
    long priority,
    long release,
    int wcet,
    long deadline,
    int chunksnum,
    int firstchunk,
    int lastchunk,
    vector<ChunkData> *chunksdata,
    int *AETs){
        this->tid=tid;
        this->jid=jid;
        this->priority=priority;
        this->release=release;
        this->wcet=wcet;
        this->deadline=deadline;
        this->chunksnum=chunksnum;
        this->firstchunk=firstchunk;
        this->lastchunk=lastchunk;
        this->chunksdata=chunksdata;
        this->AETs=AETs;
    }
    
    void setAETs(){
        this->AETs=new int[corenum];
        for(int i=0; i<corenum;i++){
            this->AETs[i]=0;
            for(auto chunk: *(this->chunksdata)){
                this->AETs[i]+=chunk.aets[i];
            }
        }
    }

    Job& operator=(const Job& job)
    {
        this->tid=job.tid;
        this->jid=job.jid;
        this->priority=job.priority;
        this->release=job.release;
        this->wcet=job.wcet;
        this->deadline=job.deadline;
        this->chunksnum=job.chunksnum;
        this->firstchunk=job.firstchunk;
        this->lastchunk=job.lastchunk;
        this->chunksdata=job.chunksdata;
        this->AETs=job.AETs;
        // this->chunksdata=new vector<ChunkData>;
        // *(this->chunksdata)=*(job.chunksdata);
        // for(auto & chunk : *(this->chunks))
        //     chunk.job=this;
        return *this;
    }
    Job(const Job &job){
        this->tid=job.tid;
        this->jid=job.jid;
        this->priority=job.priority;
        this->release=job.release;
        this->wcet=job.wcet;
        this->deadline=job.deadline;
        this->chunksnum=job.chunksnum;
        this->firstchunk=job.firstchunk;
        this->lastchunk=job.lastchunk;
        this->chunksdata=job.chunksdata;
        this->AETs=job.AETs;
        // this->chunksdata=new vector<ChunkData>;
        // *(this->chunksdata)=*(job.chunksdata);
        // for(auto & chunk : *(this->chunks))
        //     chunk.job=this;
    }

    Job(){
        this->tid=-1;
        this->jid=-1;
    }

    Job *copy(){
        Job *cjob=new Job;
        cjob->tid=this->tid;
        cjob->jid=this->jid;
        cjob->priority=this->priority;
        cjob->release=this->release;
        cjob->wcet=this->wcet;
        cjob->deadline=this->deadline;
        cjob->chunksnum=this->chunksnum;
        cjob->firstchunk=this->firstchunk;
        cjob->lastchunk=this->lastchunk;
        cjob->chunksdata=new vector<ChunkData>;
        *(cjob->chunksdata)=*(this->chunksdata);
        cjob->AETs=new int[corenum];
        for(int i=0;i<corenum;i++){
            cjob->AETs[i]=this->AETs[i];
        }
        return cjob;
    }
    void print(){
        cout<<"J"<<this->tid<<","<<this->jid<<"";
        cout<<"[P:"<<this->priority<<", ";
        cout<<"R:"<<this->release<<", ";
        cout<<"W:"<<this->wcet<<", ";
        cout<<"D:"<<this->deadline<<", ";
        cout<<"CN:"<<this->chunksnum<<endl;
        // cout<<"chunks:{";
        // for(int i=0;i<corenum;i++){
        //     cout<<"c"<<i<<"(";
        //     for(auto & element : this->chunks)
        //         cout<<element.aets[i]<<",";
        //     cout<<"),";
        // }
        // cout<<"}"<<endl;
    }
    // ~Job() { 
    //     delete this->chunksdata;
    // }
};

class Timeslot
{
    public:
        long start;
        long end;
        int tid;
        int jid;
        int cid;
        char reason;
        long tlast;
        Timeslot(long start, long end, int tid,int jid,int cid,char reason,long tlast=0){
            this->start=start;
            this->end=end;
            this->tid=tid;
            this->jid=jid;
            this->cid=cid;
            this->reason=reason;
            this->tlast=tlast;
        }
        Timeslot(long start, long end, int tid,int jid,char reason,long tlast=0){
            this->start=start;
            this->end=end;
            this->tid=tid;
            this->jid=jid;
            this->cid=0;
            this->reason=reason;
            this->tlast=tlast;
        }
};

class Task{
    public:
    int id;
    int period;
    int deadline;
    int wcet;
    int bcet;
    int priority;
    vector<int> chunk_wcets;
    vector<int> chunk_bcets;
    vector<int> chunk_starts;
    vector<Job> jobs;

    Task(int id, int period, int deadline, int wcet, int bcet, int priority,vector<int> chunk_wcets,vector<int> chunk_bcets){
        this->id=id;
        this->period=period;
        this->deadline=deadline;
        this->wcet=wcet;
        this->bcet=bcet;
        this->priority=priority;
        this->chunk_wcets=chunk_wcets;
        this->chunk_bcets=chunk_bcets;
        int ch_sum=0;

    }
        Task(int id, int period, int deadline, int wcet, int bcet, int priority,vector<int> chunk_wcets,vector<int> chunk_bcets,vector<int> chunk_starts){
        this->id=id;
        this->period=period;
        this->deadline=deadline;
        this->wcet=wcet;
        this->bcet=bcet;
        this->priority=priority;
        this->chunk_wcets=chunk_wcets;
        this->chunk_bcets=chunk_bcets;
        this->chunk_starts=chunk_starts;
        int ch_sum=0;

    }

    Task(){

    }
    void print(){
        cout<<"T"<<this->id;
        cout<<"[P:"<<this->priority<<", ";
        cout<<"B:"<<this->bcet<<", ";
        cout<<"W:"<<this->wcet<<", ";
        cout<<"D:"<<this->deadline<<", ";
        cout<<"T:"<<this->period<<", ";
        cout<<"bounds(";
        for(auto & element : this->chunk_wcets)
            cout<<element<<",";
        cout<<") ";
        cout<<endl;
    }
};

class ChunkBuffer{
public:
    Chunk *chunks;
    int Qstart;
    int Qsize;
    int capacity;
    int core;
    ChunkBuffer(){
        this->Qstart=0;
        this->Qsize=0;
    }
    void constract(int capacity,int core){
        this->chunks=new Chunk[capacity];
        this->capacity=capacity;
        this->core=core;
    }
    // Chunk* updateAndGetChunk(int advance){
    //     int new_ind=(this->Qstart+advance)%this->capacity;
    //     int old_ind=(this->Qstart+advance-1)%this->capacity;
    //     if(this->Qsize>0 && this->chunks[new_ind].aet<=0){
    //         this->chunks[new_ind]=this->chunks[old_ind];
    //         this->chunks[new_ind].cid+=1;
    //     }
    //     return &(this->chunks[new_ind]);
    // }
    void updateChunk(int advance){
        int new_ind=(this->Qstart+advance)%this->capacity;
        int old_ind=(this->Qstart+advance-1)%this->capacity;
        int cid_old=this->chunks->cid;
        if(this->Qsize>0 && this->chunks[new_ind].aet<=0){
            this->chunks[new_ind]=this->chunks[old_ind];
            this->chunks[new_ind].cid+=1;
        }
    }
    Chunk* getChunk(int advance){
        return &(this->chunks[(this->Qstart+advance)%this->capacity]);
    }
    void pop(int min_prog){
        this->Qstart=(this->Qstart+min_prog)%this->capacity;
        this->Qsize-=min_prog;
    }
    void reset(){
        this->Qstart=0;
        this->Qsize=0;
    }
    void insert(Job* job, int insersion_point){
        int newchunksnum=job->chunksnum-job->firstchunk;
        int idsrc=0;
        int iddest=0;
        for (int i=this->Qsize-1;i>=insersion_point;i--){
            iddest=(this->Qstart+i+newchunksnum)%this->capacity;
            idsrc=(this->Qstart+i)%this->capacity;
            this->chunks[iddest]=this->chunks[idsrc];
        }
        for (int i=0;i<newchunksnum;i++){
            iddest=(this->Qstart+insersion_point+i)%this->capacity;
            this->chunks[iddest].copyData(&(job->chunksdata->at(job->firstchunk+i)),this->core);
        }
        (this->Qsize)+=newchunksnum;
    }
    void insert(ChunkData* chunk, int insersion_point){
        int idsrc=0;
        int iddest=0;
        for (int i=this->Qsize-1;i>=insersion_point;i--){
            iddest=(this->Qstart+i+1)%this->capacity;
            idsrc=(this->Qstart+i)%this->capacity;
            this->chunks[iddest]=this->chunks[idsrc];
        }
        iddest=(this->Qstart+insersion_point+1)%this->capacity;
        this->chunks[iddest].copyData(chunk,this->core);
        (this->Qsize)+=1;
    }

    void append(ChunkData *chunkdata){
        this->chunks[(this->Qstart+this->Qsize)%this->capacity].copyData(chunkdata,this->core);
        (this->Qsize)+=1;
    }

    void lazyAppend(ChunkData *chunkdata,int lastchunk){
        this->chunks[(this->Qstart+this->Qsize)%this->capacity].copyData(chunkdata,this->core,lastchunk);
        (this->Qsize)+=((lastchunk-chunkdata->cid)+1);
    }

    void lazyAppend(Job* job){
        this->chunks[(this->Qstart+this->Qsize)%this->capacity].copyData(&job->chunksdata->at(job->firstchunk),this->core,job->chunksnum-1);
        (this->Qsize)+=(job->lastchunk-job->firstchunk+1);
    }

    void lazyAppend(Job* job, int lastchunk){
        this->chunks[(this->Qstart+this->Qsize)%this->capacity].copyData(&job->chunksdata->at(job->firstchunk),this->core,lastchunk);
        (this->Qsize)+=(lastchunk-job->firstchunk+1);
    }

    void append(Job* job,int from_chunk, int num){
        for(int i=0;i<num;i++){
            this->chunks[(this->Qstart+this->Qsize+i)%this->capacity].copyData(&(job->chunksdata->at(from_chunk+i)),this->core);
        }
        (this->Qsize)+=num;
    }

    void append(Job* job){
        int numofchunks=job->chunksnum-job->firstchunk;
        for(int i=0;i<numofchunks;i++){
            this->chunks[(this->Qstart+this->Qsize+i)%this->capacity].copyData(&(job->chunksdata->at(job->firstchunk+i)),this->core);
        }
        (this->Qsize)+=numofchunks;
    }

};

class RingBuffer{
public:
    int *buffer;
    int Qstart;
    int Qsize;
    int capacity;
    RingBuffer(){
        this->Qstart=0;
        this->Qsize=0;
    }
    void constract(int capacity){
        this->buffer=new int[capacity];
        this->capacity=capacity;
    }
    int getValue(int advance){
        return this->buffer[(this->Qstart+advance)%this->capacity];
    }
    void setValue(int advance,int val){
        this->buffer[(this->Qstart+advance)%this->capacity]=val;
    }
    void add_wcet(int advance,int wcet){
        if(advance==0){
            this->buffer[(this->Qstart)%this->capacity]=wcet;
        }
        else{
            this->buffer[(this->Qstart+advance)%this->capacity]=this->buffer[(this->Qstart+advance-1)%this->capacity]+wcet;
        }
    }
    void Extend(int chunksnum){
        (this->Qsize)+=chunksnum;
    }
    void pop(int min_prog){
        this->Qstart=(this->Qstart+min_prog)%this->capacity;
        this->Qsize-=min_prog;
    }
    // void insert(Job* job, int insersion_point){
    //     int newchunksnum=job->chunksnum-job->firstchunk;
    //     int idsrc=0;
    //     int iddest=0;
    //     for (int i=this->Qsize-1;i>=insersion_point;i--){
    //         iddest=(this->Qstart+i+newchunksnum)%this->capacity;
    //         idsrc=(this->Qstart+i)%this->capacity;
    //         this->buffer[iddest]=this->buffer[idsrc];
    //     }
    //     for (int i=0;i<newchunksnum;i++){
    //         iddest=(this->Qstart+insersion_point+i)%this->capacity;
    //         this->buffer[iddest]=job->chunksdata->at(job->firstchunk+i).wcet;
    //     }
    //     (this->Qsize)+=newchunksnum;
    // }
    // void insert(ChunkData* chunk, int insersion_point){
    //     int idsrc=0;
    //     int iddest=0;
    //     for (int i=this->Qsize-1;i>=insersion_point;i--){
    //         iddest=(this->Qstart+i+1)%this->capacity;
    //         idsrc=(this->Qstart+i)%this->capacity;
    //         this->buffer[iddest]=this->buffer[idsrc];
    //     }
    //     iddest=(this->Qstart+insersion_point+1)%this->capacity;
    //     this->buffer[iddest]=chunk->wcet;
    //     (this->Qsize)+=1;
    // }

    // void append(ChunkData *chunkdata){
    //     this->buffer[(this->Qstart+this->Qsize)%this->capacity]=chunkdata->wcet;
    //     (this->Qsize)+=1;
    // }

    // void append(Job* job,int from_chunk, int num){
    //     for(int i=0;i<num;i++){
    //         this->buffer[(this->Qstart+this->Qsize+i)%this->capacity]=job->chunksdata->at(from_chunk+i).wcet;
    //     }
    //     (this->Qsize)+=num;
    // }

    // void append(Job* job){
    //     int numofchunks=job->chunksnum-job->firstchunk;
    //     for(int i=0;i<numofchunks;i++){
    //         this->buffer[(this->Qstart+this->Qsize+i)%this->capacity]=job->chunksdata->at(job->firstchunk+i).wcet;
    //     }
    //     (this->Qsize)+=numofchunks;
    // }
};

// class JobQueue{
// public:
//     vector<Job> jobs;
//     int Qsize=0;
//     void insert(Job *job,int insersion_point){
//         this->jobs.insert(this->jobs.begin()+insersion_point, *job);
//         Qsize++;
//     }
//     void pop(int count){
//         this->jobs.erase(this->jobs.begin(),this->jobs.begin()+count);
//         Qsize-=count;
//     }
// };

class JobNode{
public:
    JobNode *nextnode;
    Job job;
    JobNode(){
        this->nextnode=NULL;
    }
    JobNode(JobNode *nextnode){
        this->nextnode=nextnode;
    }
    JobNode(Job *job){
        this->job=*job;
        this->nextnode=NULL;
    }
    JobNode(Job *job,JobNode *nextnode){
        this->nextnode=nextnode;
        this->job=*job;
    }
};

class JobQueue{
public:
    JobNode *head;
    JobNode *tail;
    JobNode *currentnode;
    int Qsize=0;
    int currentpos=0;
    
    JobQueue(){
        this->head=new JobNode;
        this->currentnode = this->head;
        this->tail=this->head;
    }

    void insert(Job *job,JobNode *jobnode){
        JobNode* newnode=new JobNode(job,jobnode->nextnode);
        jobnode->nextnode=newnode;
        if(jobnode==this->tail)
            this->tail=newnode;
        this->Qsize++;
    }

    void resetpos(){
        this->currentpos=0;
        this->currentnode=this->head;
    }

    void next(){
        (this->currentpos)++;
        this->currentnode=this->currentnode->nextnode;
    }

    void insert(Job *job,int insersion_point){
        JobNode* tnode=this->head;
        for(int i=0;i<insersion_point;i++){
            tnode=tnode->nextnode;
        }
        this->insert(job,tnode);
    }

    void insertCurrent(Job *job){
        this->insert(job,this->currentnode);
    }
    
    void pop(int count){
        JobNode* tnode;
        JobNode* nextnode=this->head->nextnode;
        for(int i=0;i<count;i++){
            tnode=nextnode;
            nextnode=tnode->nextnode;
            delete(tnode);
        }
        head->nextnode=nextnode;
        Qsize-=count;
        if(this->Qsize==0)
            this->tail=this->head;
    }

    void pop_head(){
        JobNode* tnode=this->head->nextnode;
        this->head->nextnode=this->head->nextnode->nextnode;
        delete(tnode);
        this->Qsize--;
        if(this->Qsize==0)
            this->tail=this->head;
    }

    void push_head(Job *job){
        this->insert(job,this->head);
    }

    void push_tail(Job *job){
        JobNode* newtail=new JobNode(job);
        this->tail->nextnode=newtail;
        this->tail=newtail;
        this->Qsize++;
    }

    void concat_tail(JobNode *jobnode){
        if(this->tail->job.tid==jobnode->job.tid && this->tail->job.jid==jobnode->job.jid){
            this->tail->job.lastchunk=jobnode->job.lastchunk;
        }
        else{
            this->tail->nextnode=jobnode;
            this->tail=jobnode;
            this->Qsize++;
        }
    }

    void concat_tail(JobNode *headof,JobNode *tailof ,int newsize){
        if(this->tail->job.tid==headof->job.tid && this->tail->job.tid==headof->job.tid){
            this->tail->job.lastchunk=headof->job.lastchunk;
            headof=headof->nextnode;
            newsize-=1;
        }
        if(newsize>0){
            this->tail->nextnode=headof;
            this->tail=tailof;
            Qsize+=newsize;
        }
    }

    JobNode* unconcat_head(){
        JobNode* firstnode=this->head->nextnode;
        this->head->nextnode=firstnode->nextnode;
        firstnode->nextnode=NULL;
        Qsize--;
        return firstnode;
    }

    JobNode* unconcat_current(){
        JobNode *oldcurrent=this->currentnode;
        this->head->nextnode=oldcurrent->nextnode;
        oldcurrent->nextnode=NULL;
        (this->Qsize)-=(this->currentpos);
        return oldcurrent;
    }

    void push_tail_chunks(Job *job,int lastchunkid){
        if(this->tail!=this->head && this->tail->job.jid==job->jid && this->tail->job.tid==job->tid)
            this->tail->job.lastchunk=lastchunkid;
        else{
            push_tail(job);
            this->tail->job.lastchunk=lastchunkid;
        }
        // if(this->tail->job.lastchunk<this->tail->job.firstchunk)
        //     cout<<"WAHT"<<endl;
    }

    JobNode* firstNode(){
        return this->head->nextnode;
    }

    Job* firstJob(){
        return &(this->head->nextnode->job);
    }

    Job* lastJob(){
        return &(this->tail->job);
    }

    Job* currentJob(){
        return &(this->currentnode->job);
    }

    Job* nextJob(){
        return &(this->currentnode->nextnode->job);
    }

    Job* getJob(int index){
        JobNode* tnode=this->head->nextnode;
        for(int i=0;i<index;i++){
            tnode=tnode->nextnode;
        }
        return &(tnode->job);

    }

    void clear(){
        this->Qsize=0;
        this->head=this->tail;
    }

    void pop_head_chunks(int chnum){
        JobNode *iter=this->head->nextnode;
        int thisjobchunks=0;
        while(chnum>0 && iter!=NULL){
            thisjobchunks=iter->job.lastchunk-iter->job.firstchunk+1;
            if(thisjobchunks<=chnum){
                chnum-=thisjobchunks;
                iter=iter->nextnode;
                this->pop_head();
            }
            else{
                (iter->job.firstchunk)+=chnum;
                break;
            }
        }
    }

    int get_chunksnum(){
        JobNode *iter=this->head->nextnode;
        int thisjobchunks=0;
        int chnum=0;
        while(iter!=NULL){
            thisjobchunks=iter->job.lastchunk-iter->job.firstchunk+1;
            chnum+=thisjobchunks;
            iter=iter->nextnode;
        }
        return chnum;
    }

    long get_wcp_progress(Task* tasks, int chnum){
        JobNode *iter=this->head->nextnode;
        int thisjobchunks=0;
        int jobwcet=0;
        long wcp=0;
        while(chnum>0 && iter!=NULL){
            thisjobchunks=iter->job.lastchunk-iter->job.firstchunk+1;
            if(thisjobchunks<=chnum){
                jobwcet=tasks[iter->job.tid].chunk_starts[iter->job.lastchunk]-tasks[iter->job.tid].chunk_starts[iter->job.firstchunk]+tasks[iter->job.tid].chunk_wcets[iter->job.lastchunk];
                chnum-=thisjobchunks;
                iter=iter->nextnode;
                wcp+=jobwcet;
            }
            else{
                jobwcet=tasks[iter->job.tid].chunk_starts[iter->job.firstchunk+chnum]-tasks[iter->job.tid].chunk_starts[iter->job.firstchunk];
                wcp+=jobwcet;
                break;
            }
        }
        return wcp;
    }

    long get_wcp(Task* tasks){
        JobNode *iter=this->head->nextnode;
        int jobwcet=0;
        long wcp=0;
        while(iter!=NULL){
            jobwcet=tasks[iter->job.tid].chunk_starts[iter->job.lastchunk]-tasks[iter->job.tid].chunk_starts[iter->job.firstchunk]+tasks[iter->job.tid].chunk_wcets[iter->job.lastchunk];
            iter=iter->nextnode;
            wcp+=jobwcet;
        }
        return wcp;
    }

};

class ExeQueue{
public:
    JobQueue *safejobs;
    JobNode* progpointer;
    int chunkid;
    int advance;
    bool running;

    ExeQueue(){
        this->safejobs=new JobQueue();
        this->progpointer=this->safejobs->head;
        this->chunkid=-1;
        this->advance=0;
    }

    JobNode* getExeNode(){
        return this->progpointer->nextnode;
    }

    Job* getExeJob(){
        return &(this->progpointer->nextnode->job);
    }

    void finishChunk(){
        this->advance++;
        this->chunkid++;
        if(this->chunkid>=0 && this->chunkid>this->getExeJob()->lastchunk)
        if(this->getExeNode()->nextnode!=NULL){
            this->progpointer=this->progpointer->nextnode;    
            this->chunkid=this->getExeNode()->job.firstchunk;
        }

    }

    void normalize(int progress){
        this->update();
        this->safejobs->pop_head_chunks(progress);
        this->advance-=progress;
        if(this->safejobs->Qsize==0){
            this->chunkid=-1;
            this->progpointer=this->safejobs->head;
        }
        else if((this->safejobs->Qsize==1 && this->progpointer!=this->safejobs->head) || this->safejobs->firstJob()->firstchunk+this->advance<=this->safejobs->firstJob()->lastchunk){
            this->progpointer=this->safejobs->head;
            this->chunkid=this->safejobs->firstJob()->firstchunk+this->advance;
            // if(this->getExeNode()!=NULL)
            //     this->chunkid=this->getExeNode()->job.firstchunk;
        }
    }

    void reset(){
        this->safejobs->clear();
        this->advance=0;
        this->progpointer=this->safejobs->head;
        this->chunkid=-1;
    }

    bool update(){
        if(this->chunkid==-1){
            if(this->getExeNode()!=NULL){
                this->chunkid=this->getExeNode()->job.firstchunk;
                return true;
            }
            else{
                return false;
            }
        }
        else if(this->chunkid > this->getExeNode()->job.lastchunk){
            if(this->getExeNode()->nextnode!=NULL){
                this->progpointer=this->progpointer->nextnode;
                this->chunkid=this->getExeNode()->job.firstchunk;
                return true;
            }
            else{
                return false;
            }
        }
        else{
            return true;
        }
    }
    bool isEnd(){
        if(this->getExeNode()==NULL || (this->getExeNode()->nextnode==NULL && this->chunkid > this->getExeNode()->job.lastchunk)){
            return true;
        }
        return false;
    }
    ChunkData *getChunk(){
        if(this->update())
            return &(this->getExeNode()->job.chunksdata->at(this->chunkid));
        else
            return NULL;
    }
};


#if Calculate_Idle == 1 
class IdleTime{
    public:
    long start_t;
    long end_t;
    IdleTime(long start_t, long end_t){
        this->start_t = start_t;
        this->end_t = end_t;
    }
};
#endif


class Overhead{
    public:
    int t_overhead;
    int numMovedJobs;
    int numDeletedJobs;
    int numLastJobChunks;
    int numMovedChunks;
    int numReadyHPJobs;
    int numExploredImminent;
    Overhead(int t_overhead,int numExploredImminent,int numMovedJobs, int numLastJobChunks,int numMovedChunks,int numReadyHPJobs, int numDeletedJobs){
        this->t_overhead=t_overhead;
        this->numExploredImminent=numExploredImminent;
        this->numMovedJobs=numMovedJobs;
        this->numLastJobChunks=numLastJobChunks;
        this->numMovedChunks=numMovedChunks;
        this->numReadyHPJobs=numReadyHPJobs;
        this->numDeletedJobs=numDeletedJobs;
    }

    Overhead(int t_overhead,int numExploredImminent,int numMovedJobs, int numLastJobChunks,int numMovedChunks,int numReadyHPJobs){
        this->t_overhead=t_overhead;
        this->numExploredImminent=numExploredImminent;
        this->numMovedJobs=numMovedJobs;
        this->numLastJobChunks=numLastJobChunks;
        this->numMovedChunks=numMovedChunks;
        this->numReadyHPJobs=numReadyHPJobs;
    }

    Overhead(int t_overhead,int numExploredImminent,int numMovedJobs, int numLastJobChunks,int numMovedChunks){
        this->t_overhead=t_overhead;
        this->numExploredImminent=numExploredImminent;
        this->numMovedJobs=numMovedJobs;
        this->numLastJobChunks=numLastJobChunks;
        this->numMovedChunks=numMovedChunks;
    }
    
    Overhead& operator=(const Overhead& overhead)
    {
        this->t_overhead=overhead.t_overhead;
        this->numExploredImminent=overhead.numExploredImminent;
        this->numMovedJobs=overhead.numMovedJobs;
        this->numLastJobChunks=overhead.numLastJobChunks;
        this->numMovedChunks=overhead.numMovedChunks;
        this->numReadyHPJobs=overhead.numReadyHPJobs;
        this->numDeletedJobs=overhead.numDeletedJobs;
        return *this;
    }
    Overhead(){
        this->t_overhead=0;
        this->numExploredImminent=0;
        this->numMovedJobs=0;
        this->numLastJobChunks=0;
        this->numMovedChunks=0;
        this->numReadyHPJobs=0;
        this->numDeletedJobs=0;
    }
};
#if CALCULATE_OVERHEAD == 1
void printOverheads(Overhead *overheads,int overhead_size);
void printOverheadsInFile(vector<Overhead> *overheads,string filename,bool append);
#endif


Job *copyJobs(Job *jobs);
void printJobs(Job *jobs,int num);
void printTasks(Task *tasks,int num);
void printTimeSlotsInFile(vector<Timeslot> *timelines,string filename);


#endif
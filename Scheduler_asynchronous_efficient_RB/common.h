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

#define CALCULATE_OVERHEAD 1
#define SORT_IMMINENT 1
#define DM_DEBUG 1
#define Print_Timeline 1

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
class Job;

class Packet{
   public:
    int* advances;
    int advances_prefix;
    bool* running;
    long* tlasts;
    long submission_time;
    long delivery_time;

    Packet(int* advances,
    int advances_prefix,
    bool* running,
    long* tlasts,
    long submission_time,
    long delivery_time){
        this->advances=new int[corenum];
        this->advances_prefix=advances_prefix;
        this->running=new bool[corenum];
        if(tlasts!=NULL)
            this->tlasts=new long[corenum];
        else
            this->tlasts=NULL;
        for(int i=0;i<corenum;i++){
            this->advances[i]=advances[i];
            this->running[i]=running[i];
            if(tlasts!=NULL)
                this->tlasts[i]=tlasts[i];
        }
        this->submission_time=submission_time;
        this->delivery_time=delivery_time;
    }

    Packet(int* advances,
    int advances_prefix,
    bool* running,
    long submission_time,
    long delivery_time){
        this->advances=new int[corenum];
        this->advances_prefix=advances_prefix;
        this->running=new bool[corenum];
        this->tlasts=NULL;
        for(int i=0;i<corenum;i++){
            this->advances[i]=advances[i];
            this->running[i]=running[i];
        }
        this->submission_time=submission_time;
        this->delivery_time=delivery_time;
    }

    void update(int* advances,
    int advances_prefix,
    bool* running,
    long* tlasts,
    long submission_time,
    long delivery_time){
        for(int i=0;i<corenum;i++){
            this->advances[i]=advances[i];
            this->running[i]=running[i];
            if(tlasts!=NULL)
                this->tlasts[i]=tlasts[i];
        }
        this->submission_time=submission_time;
        this->delivery_time=delivery_time;
    }

    Packet& operator=(const Packet& packet)
    {
        this->advances=new int[corenum];
        this->running=new bool[corenum];
        if(packet.tlasts!=NULL)
            this->tlasts=new long[corenum];
        else
            this->tlasts=NULL;
        this->advances_prefix=packet.advances_prefix;
        for(int i=0;i<corenum;i++){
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
        this->advances_prefix=packet.advances_prefix;
        this->advances=new int[corenum];
        this->running=new bool[corenum];
        if(packet.tlasts!=NULL)
            this->tlasts=new long[corenum];
        else
            this->tlasts=NULL;
        for(int i=0;i<corenum;i++){
            this->advances[i]=packet.advances[i];
            this->running[i]=packet.running[i];
            if(packet.tlasts!=NULL)
                this->tlasts[i]=packet.tlasts[i];
        }
        this->submission_time=packet.submission_time;
        this->delivery_time=packet.delivery_time;
    }

    ~Packet() { 
        delete [] this->advances;
        delete [] this->running;
        if(this->tlasts!=NULL)
            delete [] this->tlasts;
        }
};

class Chunk
{
public:
    int cid;
    int wcet;
    int *aets;
    Job *job;
    Chunk(Job* job,int cid, int wcet,int* aets){
        this->job=job;
        this->cid=cid;
        this->wcet=wcet;
        this->aets=new int[corenum];
        for(int i=0;i<corenum;i++)
            this->aets[i]=aets[i];
    }
    Chunk& operator=(const Chunk& chunk)
    {
        this->job=chunk.job;
        this->cid=chunk.cid;
        this->wcet=chunk.wcet;
        this->aets=new int[corenum];
        for(int i=0;i<corenum;i++)
            this->aets[i]=chunk.aets[i];
        return *this;
    }
    Chunk(const Chunk &chunk){
        this->job=chunk.job;
        this->cid=chunk.cid;
        this->wcet=chunk.wcet;
        this->aets=new int[corenum];
        for(int i=0;i<corenum;i++)
            this->aets[i]=chunk.aets[i];
    }
    
    Chunk(){

    }
    ~Chunk() { 
        delete [] this->aets;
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
    vector<Chunk> *chunks;

    Job(int tid,
    int jid,
    long priority,
    long release,
    int wcet,
    long deadline,
    int chunksnum,
    vector<Chunk> *chunks){
        this->tid=tid;
        this->jid=jid;
        this->priority=priority;
        this->release=release;
        this->wcet=wcet;
        this->deadline=deadline;
        this->chunksnum=chunksnum;
        this->chunks=chunks;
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
        this->chunks=new vector<Chunk>;
        *(this->chunks)=*(job.chunks);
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
        this->chunks=new vector<Chunk>;
        *(this->chunks)=*(job.chunks);
        // for(auto & chunk : *(this->chunks))
        //     chunk.job=this;
    }

    Job(){
        this->tid=-1;
        this->jid=-1;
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
    ~Job() { 
        delete this->chunks;
    }
};


class Timeslot
{
    public:
        long start;
        long end;
        Chunk chunk;
        char reason;
        long tlast;
        Timeslot(long start, long end, Chunk chunk,char reason,long tlast=0){
            this->start=start;
            this->end=end;
            this->chunk=chunk;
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
    ChunkBuffer(int capacity){
        this->chunks=new Chunk[capacity];
        this->Qstart=0;
        this->Qsize=0;
        this->capacity=capacity;
    }
    Chunk* getChunk(int advance){
        return &(this->chunks[(this->Qstart+advance)%this->capacity]);
    }
    void pop(int min_prog){
        this->Qstart=(this->Qstart+min_prog)%this->capacity;
        this->Qsize-=min_prog;
    }
    void insert(Job* job, int insersion_point){
        int newchunksnum=job->chunksnum;
        int idsrc=0;
        int iddest=0;
        for (int i=this->Qsize-1;i>=insersion_point;i--){
            iddest=(this->Qstart+i+newchunksnum)%this->capacity;
            idsrc=(this->Qstart+i)%this->capacity;
            this->chunks[iddest]=this->chunks[idsrc];
        }
        for (int i=0;i<newchunksnum;i++){
            iddest=(this->Qstart+insersion_point+i)%this->capacity;
            this->chunks[iddest]=job->chunks->at(i);
        }
        (this->Qsize)+=newchunksnum;
    }
    void append(Job* job,int from_chunk, int num){
        for(int i=from_chunk;i<from_chunk+num;i++){
            this->chunks[Qstart+Qsize+i]=(*(job->chunks))[i];
        }
        Qsize+=num;
    }
    void append(Job* job){
        for(int i=0;i<job->chunksnum;i++){
            this->chunks[Qstart+Qsize+i]=(*(job->chunks))[i];
        }
        Qsize+=job->chunksnum;
    }
};

class JobQueue{
public:
    int first_chunk_num;
    vector<Job> jobs;
    JobQueue(){
        this->first_chunk_num=0;
    }
    void insert(Job *job,int insersion_point){
        this->jobs.insert(this->jobs.begin()+insersion_point, *job);
    }
    void pop(int count){
        this->jobs.erase(this->jobs.begin(),this->jobs.begin()+count);
    }
    void set_firstchunk(int num){
        this->first_chunk_num=num;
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

#if CALCULATE_OVERHEAD == 1
    class Overhead{
        public:
        int t_overhead;
        int numQTasks;
        int numQChunks;
        int imminentsize;
        Overhead(int t_overhead,int imminentsize,int numQTasks,int numQChunks){
            this->t_overhead=t_overhead;
            this->imminentsize=imminentsize;
            this->numQTasks=numQTasks;
            this->numQChunks=numQChunks;
        }
        Overhead& operator=(const Overhead& overhead)
        {
            this->t_overhead=overhead.t_overhead;
            this->imminentsize=overhead.imminentsize;
            this->numQTasks=overhead.numQTasks;
            this->numQChunks=overhead.numQChunks;
            return *this;
        }
        Overhead(){
            this->t_overhead=-1;
            this->imminentsize=-1;
            this->numQTasks=-1;
            this->numQChunks=-1;
        }
    };
void printOverheads(Overhead *overheads,int overhead_size);
void printOverheadsInFile(vector<Overhead> *overheads,string filename,bool append);
#endif


Job *copyJobs(Job *jobs);
void printJobs(Job *jobs,int num);
void printTasks(Task *tasks,int num);
void printTimeSlotsInFile(vector<Timeslot> *timelines,string filename);


#endif
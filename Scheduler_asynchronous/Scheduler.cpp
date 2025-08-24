#include <bits/stdc++.h>

#include <stdio.h>
#include <string.h>
#include <sstream>
#include <fstream>
#include <iostream>
#include <math.h> 
#include <sched.h>

#define CALCULATE_OVERHEAD 0
#define DM_DEBUG 1
#define Calculate_Idle 0

#if CALCULATE_OVERHEAD == 1
    #include <sched.h>
    #include <chrono>
    using namespace std::chrono;
#endif

using namespace std;


#if CALCULATE_OVERHEAD == 1
    class ScheduleOverhead{
        public:
        int t_schedule;
        int readysize;
        int imminentsize;
        ScheduleOverhead(int t_schedule,int readysize,int imminentsize){
            this->t_schedule=t_schedule;
            this->readysize=readysize;
            this->imminentsize=imminentsize;
        }
    };
    vector<ScheduleOverhead> ScheduleO;

#endif


#if DM_DEBUG == 1
    int DM_count=0;
#endif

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

int jobnum=0;
int tasknum=0;
int corenum=0;


class Chunk;
class Job;
class Task;
class Timeline;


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
        this->tlasts=new long[corenum];
        for(int i=0;i<corenum;i++){
            this->advances[i]=advances[i];
            this->running[i]=running[i];
            this->tlasts[i]=tlasts[i];
        }
        this->submission_time=submission_time;
        this->delivery_time=delivery_time;
    }

    Packet& operator=(const Packet& packet)
    {
        this->advances=new int[corenum];
        this->running=new bool[corenum];
        this->tlasts=new long[corenum];
        this->advances_prefix=packet.advances_prefix;
        for(int i=0;i<corenum;i++){
            this->advances[i]=packet.advances[i];
            this->running[i]=packet.running[i];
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
        this->tlasts=new long[corenum];
        for(int i=0;i<corenum;i++){
            this->advances[i]=packet.advances[i];
            this->running[i]=packet.running[i];
            this->tlasts[i]=packet.tlasts[i];
        }
        this->submission_time=packet.submission_time;
        this->delivery_time=packet.delivery_time;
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
};

Job *copyJobs(Job *jobs){
    Job *newjobs=new Job[jobnum];
    for(int i=0;i<jobnum;i++){
        newjobs[i]=jobs[i];
        for(auto & chunk : *(newjobs[i].chunks))
            chunk.job=&(newjobs[i]);
    }
    return newjobs;
}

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


void printJobs(Job *jobs,int num){
    for (int i=0;i<num;i++){
        jobs[i].print();
    }
}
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
void printTasks(Task *tasks,int num){
    for (int i=0;i<num;i++){
        tasks[i].print();
    }
}
//Quick sort
void swap(Job* a, Job* b) 
{ 
    Job t = *a; 
    *a = *b; 
    *b = t; 
} 
   
long partition (Job arr[], long low, long high) 
{ 
    long pivot = arr[high].release;    // pivot 
    int i = (low - 1);   
   
    for (int j = low; j <= high- 1; j++) 
    { 
        //if current element is smaller than pivot, increment the low element
        //swap elements at i and j
        if (arr[j].release <= pivot) 
        { 
            i++;    // increment index of smaller element 
            swap(&arr[i], &arr[j]); 
        } 
    } 
    swap(&arr[i + 1], &arr[high]); 
    return (i + 1); 
} 
   
//quicksort algorithm
void quickSort(Job arr[], int low, int high) 
{ 
    if (low < high) 
    { 
        //partition the array 
        int pivot = partition(arr, low, high); 
   
        //sort the sub arrays independently 
        quickSort(arr, low, pivot - 1); 
        quickSort(arr, pivot + 1, high); 
    } 
} 
//end of Quick sort

void quickSortJobs(Job* jobs){
    quickSort(jobs,0,jobnum-1);
}


struct less_than_release
{
    inline bool operator() (const Job& job1, const Job& job2)
    {
        return (job1.release < job2.release);
    }
};

void displayArray(int arr[], int size) 
{ 
    int i; 
    for (i=0; i < size; i++) 
        cout<<arr[i]<<"\t"; 
      
} 

/* Reading tasks and api for tasks from a csv file*/
Task* getTasksFromCSV(string filename,int **apisRM,int **apisEDF){
    int nrow=0;
    int ncol=0;
    ifstream file(filename);
    string line;
    getline(file, line);
    stringstream ss(line); // Turn the string into a stream. 
    string tok; 

    while(getline(ss, tok, ',')){
        ncol++;
    }
    while (getline(file, line))
    {
        nrow++;   
    }


    tasknum=nrow;


    Task *tasks=new Task[nrow];
    *apisRM=new int[nrow];
    *apisEDF=new int[nrow];

    int row = 0;
    int column = 0;
    int dn=0;
    string value;
    string *titles=new string[ncol];
    file.clear();
    file.seekg(0,ios::beg);
    getline(file, line);
    ss.clear();
    ss.str(line);
    while (getline(ss, value, ',')) {
            titles[column]=value;
            // cout<<titles[column];
            column++;
    }
    while (getline(file, line)) {
        dn=0;
        column = 0;
        // To avoid printing of column
        // names in file can be changed
        // according to need

        ss.clear();
        ss.str(line);
        while (getline(ss, value, ',')) {
            if(value=="_"){
                dn++;
                getline(ss, value, ',');
                column++;
            }
            // Column 1
            if (column == 0) {
                // printf("\tid :");
                tasks[row].id=stol(value);
                // printf("\t%s:", titles[0]);

            }

            // Column 2
            if (column == 1) {
                // printf("\tperiod :");
                tasks[row].period=stol(value);
                // printf("\t%s:", titles[1]);
            }

            // Column 3
            if (column == 2) {
                // printf("\tdeadline :");
                tasks[row].deadline=stol(value);
                // printf("\t%s:", titles[2]);
            }

            if (column == 3) {
                // printf("\twcet :");
                tasks[row].wcet=stol(value);
                // printf("\t%s:", titles[3]);
            }

            if (column == 4) {
                // printf("\tbcet :");
                tasks[row].bcet=stol(value);
                // printf("\t%s:", titles[4]);
            }

            if (column == 5) {
                // printf("\tpriority :");
                tasks[row].priority=stol(value);
                // printf("\t%s:", titles[5]);
            }
            if (column == 6) {
                // printf("\tpriority :");
                (*apisRM)[row]=stol(value);
                // printf("\t%s:", titles[6]);
            }
            if (column == 7) {
                // printf("\tpriority :");
                (*apisEDF)[row]=stol(value);
                // printf("\t%s:", titles[7]);
            }
            if(column > 7 && dn==0){
                // cout<<"chunk_upper:\'"<<value<<"\'"<<endl;
                tasks[row].chunk_wcets.push_back(stol(value));
            }
            else{
                // cout<<"chunk_lower:'"<<value<<"\'"<<endl;
                tasks[row].chunk_bcets.push_back(stol(value));
            }
            // printf("%s", value);
            column++;

        }
        
        row++;
        // printf("\n");
    }
    // Close the file
    // printTasks(tasks,tasknum);
    file.close();
    return tasks;
}
/* Reading jobs from a csv file*/
Job* getJobsFromCSV(string filename,Task* tasks){
    int nrow=0;
    int ncol=0;
    
    ifstream file(filename);
    string line;
    getline(file, line);
    stringstream ss(line); // Turn the string into a stream. 
    string tok; 
    corenum=1;
    while(getline(ss, tok, ',')){
        ncol++;
    }
    getline(file, line);
    ss.clear();
    ss.str(line);
    while(getline(ss, tok, ',')){
        if(tok=="_")
            corenum++;
    }
    nrow=1;
    while (getline(file, line))
    {
        nrow++;   
    }
    jobnum=nrow;
    // cout<<"number of columns:"<<ncol<<endl<<"number of rows:"<<nrow<<endl;
    string *titles=new string[ncol];
    Job* jobs=new Job[nrow];
    vector<Chunk> allchunks;
    
    // Here we have taken size of
    // array 1024 you can modify it
    int row = 0;
    int column = 0;
    int cn=0;
    int chunkid=0;
    string value;
    file.clear();
    file.seekg(0,ios::beg);
    getline(file, line);
    ss.clear();
    ss.str(line);
    // printf("\ntitles\n");
    while(getline(ss, value, ',')){
        titles[column]= value;
        // cout<<titles[column];
        column++;
    }
    while (getline(file, line)) {
        column = 0;
        // To avoid printing of column
        // names in file can be changed
        // according to need
        // Splitting the data
        cn=0;
        chunkid=0;
        ss.clear();
        ss.str(line);
        vector<Chunk> *chunks=new vector<Chunk>;
        while (getline(ss, value, ',')) {
            if(value=="_"){
                getline(ss, value, ',');
                column++;
                cn++;
                chunkid=0;
            }
            // Column 1
            if (column == 0) {
                // printf("\ttid :");
                jobs[row].tid=stol(value);
                // printf("%s:", titles[0]);
            }

            // Column 2
            if (column == 1) {
                // printf("\tjid :");
                jobs[row].jid=stol(value);
                // printf("\t%s:", titles[1]);
            }

            // Column 3
            if (column == 2) {
                // printf("\tpriority :");
                jobs[row].priority=stol(value);
                // printf("\t%s:", titles[2]);
            }

            if (column == 3) {
                // printf("\trelease :");
                jobs[row].release=stol(value);
                // printf("\t%s:", titles[3]);
            }

            if (column == 4) {
                // printf("\twcet :");
                jobs[row].wcet=stol(value);
                // printf("\t%s:", titles[4]);
            }

            if (column == 5) {
                // printf("\tdeadline :");
                jobs[row].deadline=stol(value);
                // printf("\t%s:", titles[5]);
            }
            if (column >= 6) {
                if(cn==0){
                    int *aets=new int[corenum];
                    (*chunks).push_back(Chunk(NULL,chunkid,tasks[jobs[row].tid].chunk_wcets[chunkid],aets));
                }
                (*chunks).at(chunkid).aets[cn]=stol(value);
                chunkid++;
            }

            
            // printf("%s", value);
            column++;
        }
        jobs[row].chunks=chunks;
        jobs[row].chunksnum=chunkid;
        tasks[jobs[row].tid].jobs.push_back(jobs[row]);
        row++;
        // printf("\n");
    }
  
        // Close the file
    file.close();
    quickSortJobs(jobs);
    for(int i=0;i<jobnum;i++)
        for(auto & chunk : *(jobs[i].chunks))
            chunk.job=&(jobs[i]);
    for(int i=0;i<tasknum;i++)
        sort(tasks[i].jobs.begin(), tasks[i].jobs.end(),less_than_release());
    // printJobs(jobs,jobnum);
    return jobs;
}


void printTimeSlotsInFile(vector<Timeslot> *timelines,string filename){
    for(int i=0;i<corenum;i++){
        std::ofstream myfile;
        myfile.open (filename+to_string(i)+".csv",std::ofstream::out | std::ofstream::trunc);
        myfile <<"start_time,end_time,task_id,job_id,chunk_id,reason\n";
        for(int j=0;j<timelines[i].size();j++){
        myfile <<timelines[i].at(j).start<<","<<timelines[i].at(j).end<<","<<timelines[i].at(j).chunk.job->tid<<","<<timelines[i].at(j).chunk.job->jid<<","<<timelines[i].at(j).chunk.cid<<","<<timelines[i].at(j).reason<<","<<timelines[i].at(j).tlast<<"\n";
        }
        myfile.close();
    }
}



vector<Timeslot> scheduleUntilRodriguez(vector<Chunk> *readychunks,bool *running,int *advance,int core, long t,long end_t){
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


long getWCP(vector<Chunk> *readychunks, int advance, long slow_tlast){
    long wcp=slow_tlast;
    for(int j=0;j<advance;j++)
        wcp+=readychunks->at(j).wcet;
    return wcp;
}


long checkPIBeforeScheduling(vector<Chunk> *readychunks, int advance,long *releasetimes,Task *tasks,int* apis,long tlast,long t,bool EDF,long *tfin){
   //the function returns the time that the processor should remain idle until that time
    //readychunks: is the jobs in the queue
    //advance: the progress of the core; this number indicates the next task in the queue that need to be executed (or the executing task if running = true)
    //releasetimes: the time that the last job of each task has been released
    //tasks: all of the tasks
    //apis: the api of the tasks
    //tlast: the time that all of the cores have finished the last task before the agreement time
    //t: current time
    
    //for calculating the algorithm timeing overhead
    #if CALCULATE_OVERHEAD == 1
        system_clock::time_point start_t = system_clock::now();
    #endif
    //wcpi for each imminnent task for a task i is the maximum time that the task i may be delayed by the slowest core to execute the tasks that are already executed by this core
    long wcpi;
    Chunk nextchunk=(*readychunks).at(advance);
    // if(nextchunk.tid==39 && nextchunk.jid==807)
    //     cout<<"THIS JOB SHOULD NOT BE EXECUTED"<<endl;
    long rp;
    long t_fin=tlast;
    long idle;
    long idle_until=t;
    long tpri;
    int imminentcount=0;
    if(advance==0){

        //for calculating the algorithm timeing overhead

        #if CALCULATE_OVERHEAD == 1

            system_clock::time_point current_t = system_clock::now();

            auto toverhead = duration_cast<std::chrono::nanoseconds>(current_t - start_t);

            ScheduleO.push_back(ScheduleOverhead(toverhead.count(),advance,0));

        #endif
        (*tfin)+=(nextchunk.wcet);
        return t;

    }
    //calculating t_fin which is the maximum time that it may take for the slowest core to finish the tasks that have been executed by this core
    for(int j=0;j<advance;j++)
        t_fin+=(*readychunks).at(j).wcet;
    //iterating to calculate the wcpi of each task and compare it to its api
    for(int i=0;i<tasknum;i++){
        //rp is the next possible releasetime of the imminent task i which is the maximum between the current time and next relesetime of the task
        rp=max(t,releasetimes[i]+tasks[i].period);
        if(EDF)
            tpri=rp+tasks[i].deadline;
        else
            tpri=tasks[i].priority;
        //if the task has less priority than the nextchunk in the queue or if t_fin is less than the next possible releasetime of the job then we don't need to check wcpi for the task
        if(tasks[i].id==nextchunk.job->tid || ((*tfin)+nextchunk.wcet)<rp || nextchunk.job->priority<= tpri)
            continue;
        //for calculating the algorithm timing overhead
        imminentcount+=1;
        //this for loop starts from the last executed task in the queue to the begining of the queue or until it reaches a task in the queue which its worst case starting time on the slowest core is less than rp
        wcpi=(*tfin)-rp;
        //adding wcet of the next task in the queue (or the portion of the next task that is executed after t_fin and rp) and then calculate how much delay do we need in order to not miss any deadlines
        idle=wcpi+nextchunk.wcet-apis[i];

        //if the amount of the idle time that we need is possitive we save that idle time and we keep searching until we find the maximum idle_time that we need
        if(idle>0){
            idle_until=max(rp+idle,idle_until);
        }
    }
    //for calculating the algorithm timeing overhead
    #if CALCULATE_OVERHEAD == 1
        system_clock::time_point current_t = system_clock::now();
        auto toverhead = duration_cast<std::chrono::nanoseconds>(current_t - start_t);
        ScheduleO.push_back(ScheduleOverhead(toverhead.count(),advance,imminentcount));
    #endif
    if (idle_until==t){
        (*tfin)+=(nextchunk.wcet);
        if(t_fin+nextchunk.wcet!=*tfin){
            cout<<"ERROR"<<endl;
            cout<<"correct t_fin is: "<<t_fin+nextchunk.wcet<<" my tfin is: "<<*tfin<<endl;
        }
    }
    return idle_until;
}

vector<Timeslot> scheduleUntilAmin(vector<Chunk> *readychunks,bool *running,int *advance,long *releasetimes, Task* tasks, int *apis, long *mytlast,long slow_tlast,int core, long t,long end_t,bool EDF,long *tfin){
    vector<Timeslot> newslots;
    long idle_until=0;
    Chunk *nextchunk;
    int elapse;
    // cout<<"core "<<core<<":"<<endl;
    while(t<end_t){
        //FOR DEBUG DEADLINE MISS      
        // if(t==403689600)
        //     cout<<"hey"<<endl;
        // if(t==403899966)
        //     cout<<"END"<<endl;
        if(*advance>=(*readychunks).size()){
            break;
        }
        //next job in the queue
        nextchunk=&((*readychunks).at(*advance));
        //if the core is idle
        if(*running==false){
            //find the time that we should remain idle until then to don't miss any deadline
            *mytlast=t;
            idle_until=checkPIBeforeScheduling(readychunks,*advance,releasetimes,tasks,apis,slow_tlast,t,EDF,tfin);
            // idle_until=t;
            // cout<<"idle_time: "<<idle_until<<endl;
            //if idle_until is bigger than current time we let the core to be idle until next job release (end_t) or until the end of idle_period (idle_until)
            if(idle_until>t){
                t=min(end_t,idle_until);
                continue;
                // cout<<"\n******************************* idle ***********************************\n";
                // cout<<endl<< "normal scheduling: "<<endl;
                // printTimeSlots(newslots);
                // printTimeSlots(worstcaseproj);
            }
        }
        elapse=(*nextchunk).aets[core];
        if(elapse>(end_t-t))
        {
            #if debug_com1==1
                cout<<"replica "<<core<<"not finished task "<<(*nextchunk).tid <<" (WCET"<<nextchunk->wcet<<") remaining:"<<(*nextchunk).aets[core]<<" available time: "<<end_t-t<<endl;
            #endif
            elapse=end_t-t;
            // cout<<endl<<"Preempting--> "<<"AET is: "<<(*nextchunk).aets[core]<<", end_t - t: "<<end_t-t<<", t: "<<t<<endl;
            (*nextchunk).aets[core]=(*nextchunk).aets[core]-elapse;
            *running=true;
            newslots.push_back(Timeslot(t,t+elapse,(*nextchunk),'r',slow_tlast));
            // printTimeSlot(*(newslots.end()-1));
            break;
        }
        else{
            // cout<<"advance: "<<*advance<<", queuesize: "<<readychunks.size()<<endl;
            // for(int i=0;i<readychunks.size();i++)
            //     printJob(&(readychunks.at(i)));
            // cout<<endl<<"AET is: "<<(*nextchunk).aets[core]<<", end_t - t: "<<end_t-t<<", t: "<<t<<endl;
            if((*nextchunk).cid+1==(*nextchunk).job->chunksnum)
                newslots.push_back(Timeslot(t,t+elapse,(*nextchunk),'e',slow_tlast));
            else
                newslots.push_back(Timeslot(t,t+elapse,(*nextchunk),'p',slow_tlast));
            // cout<<(*nextchunk).cid<<"*"<<(*nextchunk).job->chunksnum<<endl;
            // worstcaseproj.push_back(Timeslot(slow_tlast,slow_tlast+nextchunk->wcet,(*nextchunk)));
            (*nextchunk).aets[core]=0;
            //FOR DEBUG DEADLINE MISS   
            #if DM_DEBUG == 1   
            if(t+elapse>(*nextchunk).job->deadline){
                cout<<DM_count<<" Deadline Miss! RT="<<t+elapse<<" deadline:"<<(*nextchunk).job->deadline<<endl;
                DM_count++;
                // exit(0);
            }
            #endif
            // printTimeSlot(*(newslots.end()-1));
            ++(*advance);
            *running=false;
            t=t+elapse;
            #if debug_com1==1
                cout<<"replica "<<core<<"finished task "<<(*nextchunk).tid <<" (WCET"<<nextchunk->wcet<<") at:"<<t<<endl;
            #endif
            *mytlast=t;
        }
        
    }

    return newslots;
}


vector<Timeslot> scheduleUntilAmin2(vector<Chunk> *readychunks,bool *running, bool *idle,int *advance,long *releasetimes, Task* tasks, int *apis, long *mytlast,long slow_tlast,int core, long *t,long *next_t,bool EDF,long *tfin){
    vector<Timeslot> newslots;
    long idle_until=0;
    Chunk *nextchunk;
    int elapse;
    // cout<<"core "<<core<<":"<<endl;
    while(*t<*next_t){
        //FOR DEBUG DEADLINE MISS      
        // if(t==403689600)
        //     cout<<"hey"<<endl;
        // if(t==403899966)
        //     cout<<"END"<<endl;
        if(*advance>=(*readychunks).size()){
            *t=*next_t;
            break;
        }
        //next job in the queue
        nextchunk=&((*readychunks).at(*advance));
        //if the core is idle
        if(*running==false){
            //find the time that we should remain idle until then to don't miss any deadline
            idle_until=checkPIBeforeScheduling(readychunks,*advance,releasetimes,tasks,apis,slow_tlast,*t,EDF,tfin);
            // idle_until=t;
            // cout<<"idle_time: "<<idle_until<<endl;
            //if idle_until is bigger than current time we let the core to be idle until next job release (*next_t) or until the end of idle_period (idle_until)
            if(idle_until>*t){
                *next_t=min(*next_t,idle_until);
                if(*idle==false){
                    *idle=true;
                }
                else
                {
                    *t=*next_t;
                }
                break;
                // continue;
                // cout<<"\n******************************* idle ***********************************\n";
                // cout<<endl<< "normal scheduling: "<<endl;
                // printTimeSlots(newslots);
                // printTimeSlots(worstcaseproj);
            }
        }
        elapse=(*nextchunk).aets[core];
        if(elapse>(*next_t-*t))
        {
            *idle=false;
            #if debug_com1==1
                cout<<"replica "<<core<<"not finished task "<<(*nextchunk).tid <<" (WCET"<<nextchunk->wcet<<") remaining:"<<(*nextchunk).aets[core]<<" available time: "<<*next_t-*t<<endl;
            #endif
            elapse=*next_t-*t;
            // cout<<endl<<"Preempting--> "<<"AET is: "<<(*nextchunk).aets[core]<<", *next_t - *t: "<<*next_t-*t<<", *t: "<<*t<<endl;
            (*nextchunk).aets[core]=(*nextchunk).aets[core]-elapse;
            *running=true;
            newslots.push_back(Timeslot(*t,*t+elapse,(*nextchunk),'r',slow_tlast));
            *t=*t+elapse;
            // printTimeSlot(*(newslots.end()-1));
            break;
        }
        else{
            // cout<<"advance: "<<*advance<<", queuesize: "<<readychunks.size()<<endl;
            // for(int i=0;i<readychunks.size();i++)
            //     printJob(&(readychunks.at(i)));
            // cout<<endl<<"AET is: "<<(*nextchunk).aets[core]<<", *next_t - *t: "<<*next_t-*t<<", *t: "<<*t<<endl;
            *idle=false;
            if((*nextchunk).cid+1==(*nextchunk).job->chunksnum)
                newslots.push_back(Timeslot(*t,*t+elapse,(*nextchunk),'e',slow_tlast));
            else
                newslots.push_back(Timeslot(*t,*t+elapse,(*nextchunk),'p',slow_tlast));
            // worstcaseproj.push_back(Timeslot(slow_tlast,slow_tlast+nextchunk->wcet,(*nextchunk)));
            (*nextchunk).aets[core]=0;
            //FOR DEBUG DEADLINE MISS   
            #if DM_DEBUG == 1   
            if(*t+elapse>(*nextchunk).job->deadline){
                cout<<DM_count<<" Deadline Miss! RT="<<*t+elapse<<" deadline:"<<(*nextchunk).job->deadline<<endl;
                DM_count++;
                // exit(0);
            }
            #endif
            // printTimeSlot(*(newslots.end()-1));
            ++(*advance);
            *running=false;
            *t=*t+elapse;
            #if debug_com1==1
                cout<<"replica "<<core<<"finished task "<<(*nextchunk).tid <<" (WCET"<<nextchunk->wcet<<") at:"<<*t<<endl;
            #endif
            *mytlast=*t;
        }
    }

    return newslots;
}


/* Find the progress made by the fastest core */
int findFastCore(int *advances,bool *running){
    int maxel=advances[0];
    int maxrun=running[0];
    int fastcore=0;
    for(int i=0;i<corenum;i++){
        if(advances[i]>maxel){
            maxel=advances[i];
            maxrun=running[i];
            fastcore=i;
        }
        else if(advances[i]==maxel && running[i]==true && maxrun==false)
        {
            maxrun=running[i];
            fastcore=i;
        }
    }
    return fastcore;
}

int findAverageProgress(int *advances,bool *running){
    int* vals=new int[corenum];
    for(int i=0;i<corenum;i++){
        vals[i]=advances[i]+int(running[i]);
    }
    sort(vals,vals+corenum);
    return vals[(int)(floor(corenum/2))];
}

/* Find the progress made by the slowest core */
int findSlowCore(int *advances,bool *running){
    int minel=advances[0];
    int minrun=running[0];
    int slowcore=0;
    for(int i=0;i<corenum;i++){
        if(advances[i]<minel){
            minel=advances[i];
            minrun=running[i];
            slowcore=i;
        }
        else if(advances[i]==minel && running[i]==false && minrun==true)
        {
            minrun=running[i];
            slowcore=i;
        }
    }
    return slowcore;
}

int findSlowCoreAmin(int *advances,bool *running,long *tlasts){
    int minel=advances[0];
    bool minrun=running[0];
    long slowtlast=tlasts[0];
    int slowcore=0;
    for(int i=1;i<corenum;i++){
        if(advances[i]<minel){
            minel=advances[i];
            minrun=running[i];
            slowtlast=tlasts[i];
            slowcore=i;
        }
        else if(advances[i]==minel && running[i]==false && minrun==true)
        {
            minrun=running[i];
            slowtlast=tlasts[i];
            slowcore=i;
        }
        else if(advances[i]==minel && running[i]==minrun && tlasts[i]>slowtlast){
            slowtlast=tlasts[i];
            slowcore=i;
        }
    }
    return slowcore;

}

void normalizeQueue(vector<Chunk> *readychunks, int min_prog){
    if(min_prog>0){
        (*readychunks).erase((*readychunks).begin(),(*readychunks).begin()+min_prog);
    }
}

void normalizeProgresses(int *advances, int min_prog,int* prev_max_prog=NULL, int *advance_prefix=NULL){
    for(int i=0;i<corenum;i++)
        advances[i]-=min_prog;
    if(prev_max_prog)
        (*prev_max_prog)-=min_prog;
    if(advance_prefix)
        (*advance_prefix)+=min_prog;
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


bool isPIFaulty(vector<Chunk> *readychunks, int advance,long *releasetimes,Task *tasks,int* apis,long slow_tlast,long t, bool EDF){
    // return false;//FOR DEBUGING
    long wcpi;
    long rp;
    long t_fin=slow_tlast;
    long idle;
    long idle_until=t;
    int api;
    long tpri;
    if(advance<=1)
        return false; //if it was just one task ahead of the slow core
    if(advance>readychunks->size())
        return true; //if it is faulty and reports an unreasonable progress
    for(int j=0;j<advance;j++){
        t_fin+=(*readychunks).at(j).wcet;
        for(int i=0;i<tasknum;i++){
            rp=max(t,releasetimes[i]+tasks[i].period);
            if(EDF)
                tpri=rp+tasks[i].deadline;
            else
                tpri=tasks[i].priority;
            if(readychunks->at(j).job->priority<=tpri)
                continue;
            wcpi=t_fin-rp;           
            idle=wcpi-apis[i];
            if(idle>0){
                // cout<<"idle = "<<idle<<" tlast = "<<tlast<<endl;
                // cerr<<"ERROR: FAULTY CORE!"<<endl;
                // exit(0);
                return true;
            }
        }
    }
return false;
}

int findLastAllowedProgress(vector<Chunk> *readychunks, long* releasetimes, Task *tasks, int* apis, long slow_tlast , long t,bool EDF){
    long wcpi;
    long rp;
    long t_fin=slow_tlast;
    long idle;
    int api;
    long tpri;
    int inp=readychunks->size();
    bool slackviolation=false;
    if(readychunks->size()<=1)
        return readychunks->size(); //if it was just one task ahead of the slow core
    for(int j=0;j<readychunks->size();j++){
        slackviolation=false;
        t_fin+=(*readychunks).at(j).wcet;
        for(int i=0;i<tasknum;i++){
            rp=max(t,releasetimes[i]+tasks[i].period);
            if(EDF)
                tpri=rp+tasks[i].deadline;
            else
                tpri=tasks[i].priority;
            if(readychunks->at(j).job->priority<=tpri)
                continue;
            wcpi=t_fin-rp;           
            idle=wcpi-apis[i];
            if(idle>0){
                // cout<<"idle = "<<idle<<" tlast = "<<tlast<<endl;
                // cerr<<"ERROR: FAULTY CORE!"<<endl;
                // exit(0);
                slackviolation=true;
                break;
            }
        }
        if(slackviolation){
            inp=j;
            break;
        }
    }
return inp;
}



int findFastNonFaultyCore(vector<Chunk> *readychunks, int*advances, bool *running, long* releasetimes, Task *tasks, int* apis, long slow_tlast , long t,bool EDF){
    int *cadvances=new int[corenum];
    for(int i=0;i<corenum;i++){
        cadvances[i]=advances[i];
    }
    int fc=findFastCore(cadvances,running);
    int max_prog=cadvances[fc]+int(running[fc]);
    while(isPIFaulty(readychunks,max_prog,releasetimes,tasks,apis,slow_tlast,t,EDF)){
        // cout<<"Faulty Core Found: "<<fc<<endl;
        cadvances[fc]=-2;
        // advances[fc]=0;
        fc=findFastCore(cadvances,running);
        max_prog=cadvances[fc]+int(running[fc]);
    }
    //for debuging
    // if(fc==0){
        
    //     int t_fin=tlast;
    //     for(int j=0;j<max_prog;j++)
    //         t_fin+=(*readychunks).at(j).wcet;
    //     cout<<"t = "<<t<<" t_fin = "<<t_fin<<" slow_tlast = "<<tlast<<endl;
    //     for(int i=0;i<corenum;i++)
    //         cout<<"core "<<i<<" prog: "<<advances[i]<<endl;
    // }
    // for(int i=0;i<corenum;i++){
    //     if(cadvances[i]<0){
    //         ((*readychunks)[advances[i]]).aets[i]=0;
    //         advances[i]=max_prog;
    //         running[i]=false;
    //     }
    // }
    return fc;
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



int findInsersionPointAmin(vector<Chunk> *readychunks, long* releasetimes, Task *tasks, int* apis,int *prev_max_prog, long slow_tlast , long t,Job job,bool EDF,int*advances=NULL,bool* running=NULL)
{
    int fnc=findFastNonFaultyCore(readychunks, advances, running, releasetimes, tasks, apis, slow_tlast , t,EDF);
    *prev_max_prog=max(advances[fnc]+int(running[fnc]),*prev_max_prog);
    int insersion_point=*prev_max_prog;
    while(insersion_point<readychunks->size()){
        if(readychunks->at(insersion_point).job->priority > job.priority)
            break;
        insersion_point++;
    }
    return insersion_point;
}

int findInsersionPointAminNoCom(vector<Chunk> *readychunks, long* releasetimes, Task *tasks, int* apis,int *prev_max_prog, long slow_tlast , long t,Job job,bool EDF,int*advances=NULL,bool* running=NULL)
{
    // int fc=findFastCore(advances,running);
    // int LAP=advances[fc]+int(running[fc]);
    // cout<<"LAP: "<<LAP<<endl;
    // cout<<"size: "<<readychunks->size()<<endl;
    int LAP=findLastAllowedProgress(readychunks,  releasetimes, tasks, apis, slow_tlast , t,EDF);
    *prev_max_prog=max(LAP,*prev_max_prog);
    int insersion_point=*prev_max_prog;
    while(insersion_point<readychunks->size()){
        if(readychunks->at(insersion_point).job->priority>job.priority)
            break;
        insersion_point++;
    }
    return insersion_point;
}


void releaseJobAmin(vector<Chunk> *readychunks, long* releasetimes, Task *tasks, int* apis,int *prev_max_prog ,long *slow_tlast, long t,Job job,bool EDF,int* advances=NULL,bool *running=NULL){
    

    // cout<<sc<<" ------ "<<advances[sc]<<endl;

    int insersion_point=findInsersionPointAmin(readychunks,releasetimes, tasks,  apis, prev_max_prog, *slow_tlast , t, job,EDF,advances,running);

    (*readychunks).insert((*readychunks).begin()+insersion_point, job.chunks->begin(), job.chunks->end());

    releasetimes[job.tid]=job.release;

}

void releaseJobAminNoCom(vector<Chunk> *readychunks, long* releasetimes, Task *tasks, int* apis,int *prev_max_prog ,long *slow_tlast, long t,Job job,bool EDF,int*advances=NULL,bool *running=NULL){
    

    // cout<<sc<<" ------ "<<advances[sc]<<endl;

    int insersion_point=findInsersionPointAminNoCom(readychunks,releasetimes, tasks,  apis, prev_max_prog, *slow_tlast , t, job,EDF,advances,running);
    
    (*readychunks).insert((*readychunks).begin()+insersion_point, job.chunks->begin(), job.chunks->end());

    releasetimes[job.tid]=job.release;

}


void NormalizeByWCP(vector<Chunk> *readychunks, int*advances,bool *running, long* tlasts, int *advance_prefix, int *prev_max_prog, long *slow_tlast,long *tfin,long event_t){
    long wcp=*slow_tlast;
    int progwcp=readychunks->size();
    #if debug_com1==1
        cout<<"wcp before:"<<wcp<<endl;
    #endif
    for(int j=0;j<readychunks->size();j++){
        #if debug_com1==1
            cout<<"WCET"<<readychunks->at(j).wcet<<endl;
        #endif
        if(wcp+readychunks->at(j).wcet>event_t){
            progwcp=j;
            break;
        }
        wcp+=(readychunks->at(j).wcet);
    }
    #if debug_com1==1
    cout<<"wcp:"<<wcp<<" event_t:"<<event_t<<endl;
    cout<<"progwcp:"<<progwcp<<" size"<<readychunks->size()<<endl;
    #endif
    if(progwcp>0){
        *slow_tlast=wcp;
        normalizeProgresses(advances,progwcp,prev_max_prog,advance_prefix);
        normalizeQueue(readychunks,progwcp);
        for(int i=0;i<corenum;i++){
            if(advances[i]<0){
                cout<<"ERROR: Negative advance!"<<endl;
                exit(0);
                }
        }
    }
    if(readychunks->size()==0){
        *slow_tlast=event_t;
    }
    for(int i=0;i<corenum;i++){
        tfin[i]=getWCP(readychunks,advances[i]+int(running[i]),*slow_tlast);
    }

}


/*
Finding the insersion point for a newly released task based on the executed tasks on the fastest non-faulty core
*/


void NormalizeBySlowCoreAttack(vector<Chunk> *readychunkshealthy,vector<Chunk> *readychunksfaulty,int first_healthy,int last_healthy, int*advances,bool *running, long* tlasts,int *advance_prefix, int *prev_max_prog, long *slow_tlast,long *tfin,long event_t){
        int sc=findSlowCoreAmin(advances,running,tlasts);
        int min_prog=advances[sc];
        normalizeProgresses(advances,min_prog,prev_max_prog,advance_prefix);
        normalizeQueue(readychunkshealthy,min_prog);
        normalizeQueue(readychunksfaulty,min_prog);

        // bool idle=true;
        // for(int i=0;i<corenum;i++){
        //     if(running[i]){
        //         idle=false;
        //         break;
        //     }
        // }
        // for(int i=0;i<corenum;i++){
        //     if(advances[i]==readychunks->size()){
        //         tlasts[i]=event_t;
        //     }
        // }
        if(running[sc]==false){
            for(int i=0;i<corenum;i++){
                tlasts[i]=event_t;
            }
            *slow_tlast=event_t;
        }
        else{
            #if debug_com1==1
            cout<<"sc: "<<sc<<" tlasts:"<<tlasts[0]<<","<<tlasts[1]<<","<<tlasts[2]<<endl;
            cout<<" runnings:"<<running[0]<<","<<running[1]<<","<<running[2]<<endl;
            if(readychunks->size()>0){
                cout<<"wcet of next:"<<readychunks->at(0).aets[0]<<","<<readychunks->at(0).aets[1]<<","<<readychunks->at(0).aets[2]<<endl;
            }
            #endif
            *slow_tlast=max(*slow_tlast,tlasts[sc]);
        }
        for(int i=first_healthy;i<=last_healthy;i++){
            tfin[i]=(*slow_tlast);
            for(int j=0;j<(advances[i]+int(running[i]));j++)
                tfin[i]+=readychunkshealthy->at(j).wcet;
        }
        //Computing slow_tlast when all cores are idle
}



void NormalizeBySlowCore(vector<Chunk> *readychunks, int*advances,bool *running, long* tlasts,int *advance_prefix, int *prev_max_prog, long *slow_tlast,long *tfin,long event_t){
        int sc=findSlowCoreAmin(advances,running,tlasts);
        int min_prog=advances[sc];
        normalizeProgresses(advances,min_prog,prev_max_prog,advance_prefix);
        normalizeQueue(readychunks,min_prog);
        
        // bool idle=true;
        // for(int i=0;i<corenum;i++){
        //     if(running[i]){
        //         idle=false;
        //         break;
        //     }
        // }
        // for(int i=0;i<corenum;i++){
        //     if(advances[i]==readychunks->size()){
        //         tlasts[i]=event_t;
        //     }
        // }
        if(running[sc]==false){
            for(int i=0;i<corenum;i++){
                tlasts[i]=event_t;
            }
            *slow_tlast=event_t;
        }
        else{
            #if debug_com1==1
            cout<<"sc: "<<sc<<" tlasts:"<<tlasts[0]<<","<<tlasts[1]<<","<<tlasts[2]<<endl;
            cout<<" runnings:"<<running[0]<<","<<running[1]<<","<<running[2]<<endl;
            if(readychunks->size()>0){
                cout<<"wcet of next:"<<readychunks->at(0).aets[0]<<","<<readychunks->at(0).aets[1]<<","<<readychunks->at(0).aets[2]<<endl;
            }
            #endif
            *slow_tlast=tlasts[sc];
        }
        for(int i=0;i<corenum;i++){
            tfin[i]=(*slow_tlast);
            for(int j=0;j<(advances[i]+int(running[i]));j++)
                tfin[i]+=readychunks->at(j).wcet;
        }
        //Computing slow_tlast when all cores are idle
}



void NormalizeBySlowCoreAsync(vector<Chunk> *readychunks, int*advances,bool *running, long* tlasts,int *advance_prefix, int *prev_max_prog, long *slow_tlast,long *tfin, Packet *packet){
    int sc=findSlowCoreAmin(packet->advances,packet->running,packet->tlasts);
    int min_prog=(packet->advances[sc]+packet->advances_prefix)-(*advance_prefix);
    if(min_prog>0){
        long wcp=getWCP(readychunks,min_prog,*slow_tlast);
        normalizeProgresses(advances,min_prog,prev_max_prog,advance_prefix);
        normalizeQueue(readychunks,min_prog);
        // bool idle=true;
        // for(int i=0;i<corenum;i++){
        //     if(running[i]){
        //         idle=false;
        //         break;
        //     }
        // }
        // for(int i=0;i<corenum;i++){
        //     if(advances[i]==readychunks->size()){
        //         tlasts[i]=event_t;
        //     }
        // }

        *slow_tlast=min(wcp,packet->delivery_time);
        
        for(int i=0;i<corenum;i++){
            tfin[i]=getWCP(readychunks,advances[i]+int(running[i]),*slow_tlast);
        }
        //Computing slow_tlast when all cores are idle
    }
}


vector<Timeslot>* schedulerRodriguez(Job *jobs, Task *tasks, int schedulejobnum){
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
    for(int i=0;i<corenum;i++){
        running[i]=false;
        advances[i]=0;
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
            newtimeslots=scheduleUntilRodriguez(&readychunks,&(running[i]),&(advances[i]),i,t,next_t);
            // cout<<endl<<"advance after: "<<advances[i]<<endl;
            timeslots[i].insert(timeslots[i].end(), newtimeslots.begin(), newtimeslots.end());
            }
        }
        int sc=findSlowCore(advances,running);
        int min_prog=advances[sc];
        normalizeQueue(&readychunks,min_prog);
        normalizeProgresses(advances,min_prog);
        while(pos<jobnum && jobs[pos].release<=next_t)
        {
        releaseJobRodriguez(&readychunks,advances,running,jobs[pos]);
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

vector<Timeslot>* schedulerWang(Job *jobs, int schedulejobnum,Task *tasks){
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
    for(int i=0;i<corenum;i++){
        running[i]=false;
        advances[i]=0;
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
            newtimeslots=scheduleUntilRodriguez(&readychunks,&(running[i]),&(advances[i]),i,t,next_t);
            // cout<<endl<<"advance after: "<<advances[i]<<endl;
            timeslots[i].insert(timeslots[i].end(), newtimeslots.begin(), newtimeslots.end());
            }
        }
        int sc=findSlowCore(advances,running);
        int min_prog=advances[sc];
        normalizeQueue(&readychunks,min_prog);
        normalizeProgresses(advances,min_prog);
        while(pos<jobnum && jobs[pos].release<=next_t)
        {
        releaseJobWang(&readychunks,advances,running,jobs[pos],tasks);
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

void releaseJobWorstCase(vector<Chunk> *readychunks,int *advance,bool running,Job job){
    // cout<<"size before erase: "<<readychunks->size()<<endl;
    (*readychunks).erase((*readychunks).begin(),(*readychunks).begin()+*advance);
    *advance=0;

    int insersion_point=*advance+int(running);
    while(insersion_point<(*readychunks).size()){
        if((*readychunks).at(insersion_point).job->priority>job.priority)
            break;
        insersion_point++;
    }

    (*readychunks).insert((*readychunks).begin()+insersion_point, job.chunks->begin(), job.chunks->end());

    // cout<<"insersion_point: "<<insersion_point<<endl;
}

vector<Timeslot>* schedulerWorstCaseResponeTime(Job *fjobs,Task *tasks, int schedulejobnum){
    vector<Timeslot> *timeslots=new vector<Timeslot>[corenum];
    vector<Timeslot> newtimeslots;

    Job *jobs=new Job[jobnum];
    for (int i=0;i<schedulejobnum;i++){
        jobs[i]=fjobs[i];
        for(int ch=0;ch<jobs[i].chunks->size();ch++)
        for (auto & chunk: *(jobs[i].chunks)){
            jobs[i].chunks->at(ch).aets[0]=jobs[i].chunks->at(ch).wcet;
        }
    }
    long end_t;
    if (schedulejobnum<=jobnum)
        end_t=jobs[schedulejobnum-1].deadline;
    else
        end_t=jobs[jobnum-1].deadline;
    int pos=0;
    vector<Chunk> readychunks;
    int advance=0;
    bool running=false;

    long t=0;
    long next_t;
    while(t<end_t){
        if(pos>=jobnum)
            next_t=end_t;
        else
            next_t=jobs[pos].release;
            if(readychunks.size()>advance){
            newtimeslots=scheduleUntilRodriguez(&readychunks,&running,&advance,0,t,next_t);
            // cout<<endl<<"advance after: "<<advance<<endl;
            for (int i=0;i<corenum;i++)
                timeslots[i].insert(timeslots[i].end(), newtimeslots.begin(), newtimeslots.end());

        }
        while(pos<jobnum && jobs[pos].release<=next_t)
        {
        releaseJobWorstCase(&readychunks,&advance,running,jobs[pos]);
        // cout<<"readychunks at time "<<next_t<<" are: "<<endl;
        // for(int i=0;i<readychunks.size();i++){
        //     printJob(&(readychunks.at(i)));
        //     cout<<", ";
        // }
        pos++;
        }
        t=min(end_t,next_t);
    }
    return timeslots;
}




vector<Timeslot>* schedulerAmin(Job *jobs,Task *tasks,int* apis,int schedulejobnum,bool EDF){
    vector<Timeslot> *timeslots=new vector<Timeslot>[corenum];
    vector<Timeslot> newtimeslots;
    long end_t;
    int advance_prefix=0;
    int prev_max_prog=0;
    long slow_tlast=0;
    if (schedulejobnum<=jobnum)
        end_t=jobs[schedulejobnum-1].deadline;
    else
        end_t=jobs[jobnum-1].deadline;
    long *releasetimes=new long[tasknum];
    int pos=0;
    long *tfin=new long[corenum];
    long *tlasts=new long[corenum];
    vector<Chunk> readychunks;
    int* advances=new int[corenum];
    bool* running=new bool[corenum];
    for(int i=0;i<corenum;i++){
        running[i]=false;
        advances[i]=0;
        tlasts[i]=0;
        tfin[i]=0;
    }
    for(int i=0;i<tasknum;i++){
        releasetimes[i]=LONG_MIN;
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
            #if debug_com1==1
                cout<<endl<<"advance before: "<<advances[i]<<endl;
                cout<<"t:"<<t<<" next_t:"<<next_t<<"wcet: "<<readychunks.at(0).wcet<<" aet["<<i<<"]="<<readychunks.at(0).aets[i]<<endl;
            #endif
            newtimeslots=scheduleUntilAmin(&readychunks,&(running[i]),&(advances[i]),releasetimes,tasks,apis,&(tlasts[i]),slow_tlast,i,t,next_t,EDF,&(tfin[i]));

            // cout<<endl<<"advance after: "<<advances[i]<<endl;
        
            timeslots[i].insert(timeslots[i].end(), newtimeslots.begin(), newtimeslots.end());
            }
        }
        //Computing slow_tlast for releaseJob
        #if debug_com1==1
        cout<<"before before at time:"<<t<<" next_t is:"<<next_t<<" slowest tlast is:"<<slow_tlast<<endl;
        for(int i=0;i<corenum;i++){
            cout<<"advance "<<i<<": "<<advances[i]<<" running "<<i<<": "<<running[i]<<endl;
        }
        #endif
        // NormalizeByWCP(&readychunks,advances,running,tlasts,&prev_max_prog,&slow_tlast,tfin,next_t);
        #if debug_com1==1
        cout<<"before: size of readyqueue:"<<readychunks.size()<<endl;
        for(int i=0;i<corenum;i++){
            cout<<"advance "<<i<<" :"<<advances[i]<<endl;
        }
        #endif
        NormalizeBySlowCore(&readychunks,advances,running,tlasts,&advance_prefix,&prev_max_prog,&slow_tlast,tfin,next_t);
        #if debug_com1==1
        cout<<"after"<<endl;
        for(int i=0;i<corenum;i++){
            cout<<"advance "<<i<<" :"<<advances[i]<<endl;
        }
        #endif
        // for(int i=0;i<corenum;i++)
        //     cout<<"time "<< t<<" core "<<i<<" tlast="<<tlasts[i]<<endl;
        // cout<<endl;
        // sleep(1);

        while(pos<jobnum && jobs[pos].release<=next_t)
        {

        releaseJobAmin(&readychunks,releasetimes, tasks,  apis,&prev_max_prog,&slow_tlast , next_t, jobs[pos],EDF,advances,running);
        pos++;
        // cout<<endl<<"****SCHEUDLING****"<<endl;
        // jobs[pos].print();
        }

        t=min(end_t,next_t);
    }
    return timeslots;
}



vector<Timeslot>* schedulerAminIdleCom(Job *jobs,Task *tasks,int* apis,int schedulejobnum, bool EDF){
    vector<Timeslot> *timeslots=new vector<Timeslot>[corenum];
    vector<Timeslot> newtimeslots;
    long end_t;
    int prev_max_prog=0;
    int advance_prefix=0;
    long slow_tlast=0;
    if (schedulejobnum<=jobnum)
        end_t=jobs[schedulejobnum-1].deadline;
    else
        end_t=jobs[jobnum-1].deadline;
    long *releasetimes=new long[tasknum];
    int pos=0;
    long *tfin=new long[corenum];
    long *tlasts=new long[corenum];
    vector<Chunk> readychunks;
    int* advances=new int[corenum];
    bool* running=new bool[corenum];
    bool* idle=new bool[corenum];
    long* t=new long[corenum];
    long* next_t=new long[corenum];
    long event_t=0;
    for(int i=0;i<corenum;i++){
        running[i]=false;
        idle[i]=false;
        advances[i]=0;
        tlasts[i]=0;
        tfin[i]=0;
        next_t[i]=0;
        t[i]=0;
    }
    for(int i=0;i<tasknum;i++){
        releasetimes[i]=LONG_MIN;
    }
    bool all_idle=true;//to count all_idle
    long idle_start=0;
    #if Calculate_Idle==1
        int num_idle=0;
        vector<IdleTime> idletimes;
    #endif
    bool done=false;
    while(t[0]<end_t){
        if(pos>=jobnum){
            event_t=end_t;
        }
        else{
            event_t=jobs[pos].release;
        }
        for(int i=0;i<corenum;i++){
            next_t[i]=event_t;
        }
        done=false;
        while(!done){
            done=true;
            all_idle=true;//to count all_idle
            idle_start=0;
            for(int i=0;i<corenum;i++){
                if(readychunks.size()>advances[i]){
                    #if debug_com1==1
                        cout<<endl<<"advance before: "<<advances[i]<<endl;
                        cout<<"t:"<<t<<" next_t:"<<next_t<<"wcet: "<<readychunks.at(0).wcet<<" aet["<<i<<"]="<<readychunks.at(0).aets[i]<<endl;
                    #endif
                    if(t[i]<next_t[i]){
                        newtimeslots=scheduleUntilAmin2(&readychunks,&(running[i]),&(idle[i]),&(advances[i]),releasetimes,tasks,apis,&(tlasts[i]),slow_tlast,i,&(t[i]),&(next_t[i]),EDF,&(tfin[i]));
                        timeslots[i].insert(timeslots[i].end(), newtimeslots.begin(), newtimeslots.end());
                    }
                    if(idle[i]==false /*|| running[i]==true || advances[i]==readychunks.size()*/){
                        all_idle=false;
                    }
                    else if(idle_start<t[i]){
                        idle_start=t[i];
                    }
                    // cout<<endl<<"advance after: "<<advances[i]<<endl;
                }
                else{
                    all_idle=false;
                }
            }
            if(all_idle==true){
                NormalizeBySlowCore(&readychunks,advances,running,tlasts,&advance_prefix,&prev_max_prog,&slow_tlast,tfin,idle_start);
                for(int i=0;i<corenum;i++){
                    idle[i]=false;
                    t[i]=idle_start;
                }
                #if Calculate_Idle==1
                    num_idle++;
                    cout<<num_idle<<" all idle- from time:"<<idle_start<<" to time:"<<idle_end<<endl;
                    idletimes.push_back(IdleTime(idle_start,idle_end));
                #endif
            }
            else{
                for(int i=0;i<corenum;i++){
                    t[i]=next_t[i];
                }
            }
            for(int i=0;i<corenum;i++){
                next_t[i]=event_t;
                if(t[i]<event_t)
                    done=false;
            }
        }
        //Computing slow_tlast for releaseJob
        #if debug_com1==1
        cout<<"before before at time:"<<t[0]<<" next_t is:"<<event_t<<" slowest tlast is:"<<slow_tlast<<endl;
        for(int i=0;i<corenum;i++){
            cout<<"advance "<<i<<": "<<advances[i]<<" running "<<i<<": "<<running[i]<<" idle "<<i<<": "<<idle[i]<<endl;
        }
        #endif
        NormalizeByWCP(&readychunks,advances,running,tlasts,&advance_prefix,&prev_max_prog,&slow_tlast,tfin,event_t);
        #if debug_com1==1
        cout<<"before: size of readyqueue:"<<readychunks.size()<<endl;
        for(int i=0;i<corenum;i++){
            cout<<"advance "<<i<<" :"<<advances[i]<<" running "<<i<<": "<<running[i]<<endl;
        }
        #endif

        while(pos<jobnum && jobs[pos].release<=event_t)
        {

        releaseJobAminNoCom(&readychunks,releasetimes, tasks,  apis,&prev_max_prog,&slow_tlast , event_t, jobs[pos],EDF,advances,running);
        pos++;
        
        }
        for(int i=0;i<corenum;i++)
            t[i]=min(end_t,event_t);
    }
    #if Calculate_Idle==1
        printIdlesInFile(&idletimes,"idles");
    #endif
    return timeslots;
}



vector<Timeslot>* schedulerAminPeriodicCom(Job *jobs,Task *tasks,int* apis,int schedulejobnum,int timeout,int comperiod,bool EDF){
    vector<Timeslot> *timeslots=new vector<Timeslot>[corenum];
    vector<Timeslot> newtimeslots;
    long end_t;
    int prev_max_prog=0;
    int advance_prefix=0;
    long slow_tlast=0;
    long nextcom=comperiod;
    if (schedulejobnum<=jobnum)
        end_t=jobs[schedulejobnum-1].deadline;
    else
        end_t=jobs[jobnum-1].deadline;
    long *releasetimes=new long[tasknum];
    int pos=0;
    long *tfin=new long[corenum];
    long *tlasts=new long[corenum];
    vector<Chunk> readychunks;
    int* advances=new int[corenum];
    bool* running=new bool[corenum];
    vector<Packet> received_buffer;
    for(int i=0;i<corenum;i++){
        running[i]=false;
        advances[i]=0;
        tlasts[i]=0;
        tfin[i]=0;
    }
    for(int i=0;i<tasknum;i++){
        releasetimes[i]=LONG_MIN;
    }
    long t=0;
    long next_t=0;
    long next_eve=0;
    while(t<end_t){
        if(pos>=jobnum)
            next_eve=end_t;
        else
            next_eve=jobs[pos].release;
        while(t<next_eve){
            next_t=min(nextcom,next_eve);
            if(received_buffer.size()>0 && received_buffer[0].delivery_time<next_t) 
                next_t=received_buffer[0].delivery_time;
            for(int i=0;i<corenum;i++){
                if(readychunks.size()>advances[i]){
                    #if debug_com1==1
                        cout<<endl<<"advance before: "<<advances[i]<<endl;
                        cout<<"t:"<<t<<" next_t:"<<next_t<<"wcet: "<<readychunks.at(0).wcet<<" aet["<<i<<"]="<<readychunks.at(0).aets[i]<<endl;
                    #endif
                    newtimeslots=scheduleUntilAmin(&readychunks,&(running[i]),&(advances[i]),releasetimes,tasks,apis,&(tlasts[i]),slow_tlast,i,t,next_t,EDF,&(tfin[i]));

                    // cout<<endl<<"advance after: "<<advances[i]<<endl;
                
                    timeslots[i].insert(timeslots[i].end(), newtimeslots.begin(), newtimeslots.end());
                }
            }
            if(next_t==nextcom){
                received_buffer.push_back(Packet(advances,advance_prefix,running,tlasts,nextcom,nextcom+timeout));
                nextcom=nextcom+comperiod;
            }
            if(received_buffer.size()>0 && next_t==received_buffer[0].delivery_time){
                NormalizeBySlowCoreAsync(&readychunks,advances,running,tlasts,&advance_prefix,&prev_max_prog,&slow_tlast,tfin,&(received_buffer[0]));
                received_buffer.erase(received_buffer.begin(),received_buffer.begin()+1);
            }
            t=next_t;
        }
        //Computing slow_tlast for releaseJob
        #if debug_com1==1
        cout<<"before before at time:"<<t<<" next_t is:"<<next_t<<" slowest tlast is:"<<slow_tlast<<endl;
        for(int i=0;i<corenum;i++){
            cout<<"advance "<<i<<": "<<advances[i]<<" running "<<i<<": "<<running[i]<<endl;
        }
        #endif
        NormalizeByWCP(&readychunks,advances,running,tlasts,&advance_prefix,&prev_max_prog,&slow_tlast,tfin,next_eve);
        #if debug_com1==1
        cout<<"before: size of readyqueue:"<<readychunks.size()<<endl;
        for(int i=0;i<corenum;i++){
            cout<<"advance "<<i<<" :"<<advances[i]<<" running "<<i<<": "<<running[i]<<endl;
        }
        #endif
        #if debug_com1==1
        else{
            cout<<"next_eve-lastcom: "<<next_eve-lastcom<<" minint_com: "<<minint_com<<endl;
        }
        #endif
        #if debug_com1==1
        cout<<"after: size of readyqueue:"<<readychunks.size()<<endl;
        for(int i=0;i<corenum;i++){
            cout<<"advance "<<i<<" :"<<advances[i]<<" running "<<i<<": "<<running[i]<<endl;
        }
        #endif
        // for(int i=0;i<corenum;i++)
        //     cout<<"time "<< t<<" core "<<i<<" tlast="<<tlasts[i]<<endl;
        // cout<<endl;
        // sleep(1);

        while(pos<jobnum && jobs[pos].release<=next_eve)
        {

        releaseJobAminNoCom(&readychunks,releasetimes, tasks,  apis,&prev_max_prog,&slow_tlast , next_eve, jobs[pos],EDF,advances,running);
        pos++;
        
        }

        t=min(end_t,next_eve);
    }
    return timeslots;
}

vector<Timeslot>* schedulerAminAsyncCom(Job *jobs,Task *tasks,int* apis,int schedulejobnum,int timeout,bool EDF){
    vector<Timeslot> *timeslots=new vector<Timeslot>[corenum];
    vector<Timeslot> newtimeslots;
    long end_t;
    int prev_max_prog=0;
    int advance_prefix=0;
    long slow_tlast=0;
    if (schedulejobnum<=jobnum)
        end_t=jobs[schedulejobnum-1].deadline;
    else
        end_t=jobs[jobnum-1].deadline;
    long *releasetimes=new long[tasknum];
    int pos=0;
    long *tfin=new long[corenum];
    long *tlasts=new long[corenum];
    vector<Chunk> readychunks;
    int* advances=new int[corenum];
    bool* running=new bool[corenum];
    vector<Packet> received_buffer;
    for(int i=0;i<corenum;i++){
        running[i]=false;
        advances[i]=0;
        tlasts[i]=0;
        tfin[i]=0;
    }
    for(int i=0;i<tasknum;i++){
        releasetimes[i]=LONG_MIN;
    }
    long t=0;
    long next_t=0;
    long next_eve=0;
    while(t<end_t){
        if(pos>=jobnum)
            next_eve=end_t;
        else
            next_eve=jobs[pos].release;
        while(t<next_eve){
            if(received_buffer.size()>0)
                next_t=min(received_buffer[0].delivery_time,next_eve);
            else
                next_t=next_eve;
            for(int i=0;i<corenum;i++){
                if(readychunks.size()>advances[i]){
                    #if debug_com1==1
                        cout<<endl<<"advance before: "<<advances[i]<<endl;
                        cout<<"t:"<<t<<" next_t:"<<next_t<<"wcet: "<<readychunks.at(0).wcet<<" aet["<<i<<"]="<<readychunks.at(0).aets[i]<<endl;
                    #endif
                    newtimeslots=scheduleUntilAmin(&readychunks,&(running[i]),&(advances[i]),releasetimes,tasks,apis,&(tlasts[i]),slow_tlast,i,t,next_t,EDF,&(tfin[i]));

                    // cout<<endl<<"advance after: "<<advances[i]<<endl;
                
                    timeslots[i].insert(timeslots[i].end(), newtimeslots.begin(), newtimeslots.end());
                }
            }
            if(received_buffer.size()>0 && next_t==received_buffer[0].delivery_time){
                #if debug_com1==1
                cout<<"******************************************************"<<endl;
                cout<<"before before, before slow normalization at time:"<<next_t<<" slowest tlast is:"<<slow_tlast<<endl;
                for(int i=0;i<corenum;i++){
                    cout<<"advance "<<i<<": "<<advance_prefix<<"+"<<advances[i]<<" running "<<i<<": "<<running[i]<<" tlast "<<i<<": "<<tlasts[i]<<endl;
                }
                #endif
                NormalizeBySlowCoreAsync(&readychunks,advances,running,tlasts,&advance_prefix,&prev_max_prog,&slow_tlast,tfin,&(received_buffer[0]));
                #if debug_com1==1
                cout<<"before before, after slow normalization at time:"<<next_t<<" slowest tlast is:"<<slow_tlast<<endl;
                for(int i=0;i<corenum;i++){
                    cout<<"advance "<<i<<": "<<advance_prefix<<"+"<<advances[i]<<" running "<<i<<": "<<running[i]<<" tlast "<<i<<": "<<tlasts[i]<<endl;
                }
                cout<<"****PACKET*****: "<<"time: "<<received_buffer[0].submission_time<<endl;
                for(int i=0;i<corenum;i++){
                    cout<<"packet advance "<<i<<": "<<received_buffer[0].advances[i]<<" packet running "<<i<<": "<<received_buffer[0].running[i]<<" packet tlasts "<<i<<": "<<received_buffer[0].tlasts[i]<<endl;
                }
                #endif
                received_buffer.erase(received_buffer.begin(),received_buffer.begin()+1);
            }
            t=next_t;
        }
        //Computing slow_tlast for releaseJob
        #if debug_com1==1
        cout<<"##############################################"<<endl;
        cout<<"before at time:"<<t<<" next_t is:"<<next_t<<" slowest tlast is:"<<slow_tlast<<endl;
        for(int i=0;i<corenum;i++){
            cout<<"advance "<<i<<": "<<advance_prefix<<"+"<<advances[i]<<" running "<<i<<": "<<running[i]<<endl;
        }
        #endif
        NormalizeByWCP(&readychunks,advances,running,tlasts,&advance_prefix,&prev_max_prog,&slow_tlast,tfin,next_eve);
        #if debug_com1==1
        cout<<"after: size of readyqueue:"<<readychunks.size()<<" slowest tlast is:"<<slow_tlast<<endl;
        for(int i=0;i<corenum;i++){
            cout<<"advance "<<i<<" :"<<advance_prefix<<"+"<<advances[i]<<" running "<<i<<": "<<running[i]<<endl;
        }
        #endif
        // for(int i=0;i<corenum;i++)
        //     cout<<"time "<< t<<" core "<<i<<" tlast="<<tlasts[i]<<endl;
        // cout<<endl;
        // sleep(1);
        received_buffer.push_back(Packet(advances,advance_prefix,running,tlasts,next_eve,next_eve+timeout));
        // cout<<"queue size: "<<readychunks.size()<<" packet size:"<<received_buffer.size()<<endl;
        while(pos<jobnum && jobs[pos].release<=next_eve)
        {
        releaseJobAminNoCom(&readychunks,releasetimes, tasks,  apis,&prev_max_prog,&slow_tlast , next_eve, jobs[pos],EDF,advances,running);
        pos++;
        
        }

        t=min(end_t,next_eve);
    }
    return timeslots;
}


vector<Timeslot>* schedulerAminAttack(Job *fjobs,Task *tasks,int* apis,int schedulejobnum,bool EDF){
    vector<Timeslot> *timeslots=new vector<Timeslot>[corenum];
    vector<Timeslot> newtimeslots;
    int prev_max_prog=0;
    int advance_prefix=0;
    Job *jobs=copyJobs(fjobs);
    for (int i=0;i<schedulejobnum;i++){
        for (auto & chunk: *(jobs[i].chunks)){
            for(int j=0;j<corenum/2;j++){
                // cout<<"current aet: "<<jobs[i].aets[j]<<" bcet: "<<tasks[fjobs[i].tid].bcet<<endl;
                chunk.aets[j]=1;
            }
        }
    }
    long end_t;
    if (schedulejobnum<=jobnum)
        end_t=jobs[schedulejobnum-1].deadline;
    else
        end_t=jobs[jobnum-1].deadline;
    long *releasetimes=new long[tasknum];
    int pos=0;
    long *tfin=new long[corenum];
    int min_prog,sc;
    long slow_tlast=0;
    long *tlasts=new long[corenum];
    vector<Chunk> readychunksamin;
    vector<Chunk> readychunksrodriguez;
    int* advances=new int[corenum];
    bool* running=new bool[corenum];
    for(int i=0;i<corenum;i++){
        running[i]=false;
        advances[i]=0;
        tlasts[i]=0;
        tfin[i]=0;
    }
    for(int i=0;i<tasknum;i++){
        releasetimes[i]=LONG_MIN;
    }
    long t=0;
    long next_t;
    while(t<end_t){
        if(pos>=jobnum)
            next_t=end_t;
        else
            next_t=jobs[pos].release;

        for(int i=0;i<corenum/2;i++){
            if(readychunksrodriguez.size()>advances[i]){
            // cout<<endl<<"advance before: "<<advances[i]<<endl;
            newtimeslots=scheduleUntilRodriguez(&readychunksrodriguez,&(running[i]),&(advances[i]),i,t,next_t);

            // cout<<endl<<"time t"<<t<<" advance after faulty: "<<advances[i]<<endl;
        
            timeslots[i].insert(timeslots[i].end(), newtimeslots.begin(), newtimeslots.end());
            }
        }

        for(int i=corenum/2;i<corenum;i++){
            if(readychunksamin.size()>advances[i]){
            // cout<<endl<<"advance before: "<<advances[i]<<endl;
            newtimeslots=scheduleUntilAmin(&readychunksamin,&(running[i]),&(advances[i]),releasetimes,tasks,apis,&(tlasts[i]),slow_tlast,i,t,next_t,EDF,&(tfin[i]));

            // cout<<endl<<"time t"<<t<<" advance after healthy: "<<advances[i]<<endl;
        
            timeslots[i].insert(timeslots[i].end(), newtimeslots.begin(), newtimeslots.end());
            }
        }
        
        // cout<<"slow_tlast:"<<slow_tlast<<endl;
        NormalizeBySlowCoreAttack(&readychunksamin,&readychunksrodriguez,corenum/2,corenum-1,advances,running,tlasts,&advance_prefix,&prev_max_prog,&slow_tlast,tfin,next_t);

        while(pos<jobnum && jobs[pos].release<=next_t)
        {

        releaseJobAmin(&readychunksamin,releasetimes, tasks,  apis,&prev_max_prog,&slow_tlast , next_t, jobs[pos],EDF,advances,running);
        releaseJobRodriguez(&readychunksrodriguez,advances,running, jobs[pos]);
        pos++;
        
        }

        t=min(end_t,next_t);
    }
    return timeslots;
}


vector<Timeslot>* schedulerAminNoCom(Job *jobs,Task *tasks,int* apis,int schedulejobnum,bool EDF){
    vector<Timeslot> *timeslots=new vector<Timeslot>[corenum];
    vector<Timeslot> newtimeslots;
    long end_t;
    int advance_prefix=0;
    int prev_max_prog=0;
    long slow_tlast=0;
    if (schedulejobnum<=jobnum)
        end_t=jobs[schedulejobnum-1].deadline;
    else
        end_t=jobs[jobnum-1].deadline;
    long *releasetimes=new long[tasknum];
    int pos=0;
    long *tfin=new long[corenum];
    long *tlasts=new long[corenum];
    vector<Chunk> readychunks;
    int* advances=new int[corenum];
    bool* running=new bool[corenum];
    for(int i=0;i<corenum;i++){
        running[i]=false;
        advances[i]=0;
        tlasts[i]=0;
        tfin[i]=0;
    }
    for(int i=0;i<tasknum;i++){
        releasetimes[i]=LONG_MIN;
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
            #if debug_com1==1
                cout<<endl<<"advance before: "<<advances[i]<<endl;
                cout<<"t:"<<t<<" next_t:"<<next_t<<"wcet: "<<readychunks.at(0).wcet<<" aet["<<i<<"]="<<readychunks.at(0).aets[i]<<endl;
            #endif
            newtimeslots=scheduleUntilAmin(&readychunks,&(running[i]),&(advances[i]),releasetimes,tasks,apis,&(tlasts[i]),slow_tlast,i,t,next_t,EDF,&(tfin[i]));

            // cout<<endl<<"advance after: "<<advances[i]<<endl;
        
            timeslots[i].insert(timeslots[i].end(), newtimeslots.begin(), newtimeslots.end());
            }
        }
        //Computing slow_tlast for releaseJob
        #if debug_com1==1
        cout<<"before before at time:"<<t<<" next_t is:"<<next_t<<" slowest tlast is:"<<slow_tlast<<endl;
        for(int i=0;i<corenum;i++){
            cout<<"advance "<<i<<": "<<advances[i]<<" running "<<i<<": "<<running[i]<<endl;
        }
        #endif
        NormalizeByWCP(&readychunks,advances,running,tlasts,&advance_prefix,&prev_max_prog,&slow_tlast,tfin,next_t);
        #if debug_com1==1
        cout<<"before: size of readyqueue:"<<readychunks.size()<<endl;
        for(int i=0;i<corenum;i++){
            cout<<"advance "<<i<<" :"<<advances[i]<<endl;
        }
        #endif
        // NormalizeBySlowCore(&readychunks,advances,running,tlasts,&prev_max_prog,&slow_tlast,tfin,next_t);
        #if debug_com1==1
        cout<<"after"<<endl;
        for(int i=0;i<corenum;i++){
            cout<<"advance "<<i<<" :"<<advances[i]<<endl;
        }
        #endif
        // for(int i=0;i<corenum;i++)
        //     cout<<"time "<< t<<" core "<<i<<" tlast="<<tlasts[i]<<endl;
        // cout<<endl;
        // sleep(1);

        while(pos<jobnum && jobs[pos].release<=next_t)
        {

        releaseJobAminNoCom(&readychunks,releasetimes, tasks,  apis,&prev_max_prog,&slow_tlast , next_t, jobs[pos],EDF,advances,running);
        pos++;
        
        }

        t=min(end_t,next_t);
    }
    return timeslots;
}

vector<Timeslot>* schedulerAminMinIntCom(Job *jobs,Task *tasks,int* apis,int schedulejobnum,long minint_com,bool EDF){
    vector<Timeslot> *timeslots=new vector<Timeslot>[corenum];
    vector<Timeslot> newtimeslots;
    long end_t;
    int prev_max_prog=0;
    int advance_prefix=0;
    long slow_tlast=0;
    long lastcom=-1000000000;
    if (schedulejobnum<=jobnum)
        end_t=jobs[schedulejobnum-1].deadline;
    else
        end_t=jobs[jobnum-1].deadline;
    long *releasetimes=new long[tasknum];
    int pos=0;
    long *tfin=new long[corenum];
    long *tlasts=new long[corenum];
    vector<Chunk> readychunks;
    int* advances=new int[corenum];
    bool* running=new bool[corenum];
    for(int i=0;i<corenum;i++){
        running[i]=false;
        advances[i]=0;
        tlasts[i]=0;
        tfin[i]=0;
    }
    for(int i=0;i<tasknum;i++){
        releasetimes[i]=LONG_MIN;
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
            #if debug_com1==1
                cout<<endl<<"advance before: "<<advances[i]<<endl;
                cout<<"t:"<<t<<" next_t:"<<next_t<<"wcet: "<<readychunks.at(0).wcet<<" aet["<<i<<"]="<<readychunks.at(0).aets[i]<<endl;
            #endif
            newtimeslots=scheduleUntilAmin(&readychunks,&(running[i]),&(advances[i]),releasetimes,tasks,apis,&(tlasts[i]),slow_tlast,i,t,next_t,EDF,&(tfin[i]));

            // cout<<endl<<"advance after: "<<advances[i]<<endl;
        
            timeslots[i].insert(timeslots[i].end(), newtimeslots.begin(), newtimeslots.end());
            }
        }
        //Computing slow_tlast for releaseJob
        #if debug_com1==1
        cout<<"before before at time:"<<t<<" next_t is:"<<next_t<<" slowest tlast is:"<<slow_tlast<<endl;
        for(int i=0;i<corenum;i++){
            cout<<"advance "<<i<<": "<<advances[i]<<" running "<<i<<": "<<running[i]<<endl;
        }
        #endif
        NormalizeByWCP(&readychunks,advances,running,tlasts,&advance_prefix,&prev_max_prog,&slow_tlast,tfin,next_t);
        #if debug_com1==1
        cout<<"before: size of readyqueue:"<<readychunks.size()<<endl;
        for(int i=0;i<corenum;i++){
            cout<<"advance "<<i<<" :"<<advances[i]<<" running "<<i<<": "<<running[i]<<endl;
        }
        #endif
        if(next_t-lastcom>=minint_com){
            lastcom=next_t;
            NormalizeBySlowCore(&readychunks,advances,running,tlasts,&advance_prefix,&prev_max_prog,&slow_tlast,tfin,next_t);
            #if debug_com1==1
            cout<<"Normalize by SLOW"<<endl;
            #endif
            
        }
        #if debug_com1==1
        else{
            cout<<"next_t-lastcom: "<<next_t-lastcom<<" minint_com: "<<minint_com<<endl;
        }
        #endif
        #if debug_com1==1
        cout<<"after: size of readyqueue:"<<readychunks.size()<<endl;
        for(int i=0;i<corenum;i++){
            cout<<"advance "<<i<<" :"<<advances[i]<<" running "<<i<<": "<<running[i]<<endl;
        }
        #endif
        // for(int i=0;i<corenum;i++)
        //     cout<<"time "<< t<<" core "<<i<<" tlast="<<tlasts[i]<<endl;
        // cout<<endl;
        // sleep(1);

        while(pos<jobnum && jobs[pos].release<=next_t)
        {

        releaseJobAminNoCom(&readychunks,releasetimes, tasks,  apis,&prev_max_prog,&slow_tlast , next_t, jobs[pos],EDF,advances,running);
        pos++;
        
        }

        t=min(end_t,next_t);
    }
    return timeslots;
}


void makeEDFPriorities(Job *jobs)
{
    for(int i=0;i<jobnum;i++){
        jobs[i].priority=jobs[i].deadline;
    }
}



int main(int argc,char* argv[]){
    #if CALCULATE_OVERHEAD == 1
        cpu_set_t  mask;
        CPU_ZERO(&mask);
        CPU_SET(0, &mask);
        int result = sched_setaffinity(0, sizeof(mask), &mask);
    #endif



    int schedulejobnum=0;
    if(argc>=2){
        // cout<<argv[1]<<endl;
        schedulejobnum=atoi(argv[1]);
    }
    string path;
    if(argc>=3){
        path = std::string(argv[2]);
    }
    string fnt="tasks.csv";
    if(argc>=4){
        fnt = std::string(argv[3]);
    }
    string fnj="jobs.csv";
    if(argc>=5){
        fnj = std::string(argv[4]);
    }
    int *apisRM,*apisEDF;
    // printf("\n********************Tasks********************\n");
    Task *tasks;
    Job *jobs;
    tasks=getTasksFromCSV(fnt,&apisRM,&apisEDF);
    // printf("\n*********************Jobs*********************\n");
    jobs=getJobsFromCSV(fnj,tasks);
    if (schedulejobnum==0)
        schedulejobnum=jobnum;
    // printf("\n*********************Jobs Created*********************\n");
    // printf("\n*********************Scheduling*********************\n");
    // printf("\n*********************AMIN*********************\n");
    vector <Timeslot> *timeslotsAmin=schedulerAmin(jobs,tasks,apisRM,schedulejobnum,false);
    printTimeSlotsInFile(timeslotsAmin,path+"AminTimeline");
    timeslotsAmin->clear();

    // printf("\n*********************AMINAttack*********************\n");
    vector <Timeslot> *timeslotsAminAttack=schedulerAminAttack(jobs,tasks,apisRM,schedulejobnum,false);
    printTimeSlotsInFile(timeslotsAminAttack,path+"AminAttackTimeline");
    timeslotsAminAttack->clear();

    // printf("\n*********************AMINNoCom*********************\n");
    vector <Timeslot> *timeslotsAminNoCom=schedulerAminNoCom(jobs,tasks,apisRM,schedulejobnum,false);
    printTimeSlotsInFile(timeslotsAminNoCom,path+"AminNoComTimeline");
    timeslotsAminNoCom->clear();

    // printf("\n*********************AMINPeriodicCom*********************\n");
    int timeout=1000;
    int periodcom=100000;
    vector <Timeslot> *timeslotsAminPeriodicCom=schedulerAminPeriodicCom(jobs,tasks,apisRM,schedulejobnum,timeout,periodcom,false);
    printTimeSlotsInFile(timeslotsAminPeriodicCom,path+"AminPeriodicComTimeline");
    timeslotsAminPeriodicCom->clear();

    
    // printf("\n*********************AMINAsyncCom*********************\n");
    vector <Timeslot> *timeslotsAminAsyncCom=schedulerAminAsyncCom(jobs,tasks,apisRM,schedulejobnum,timeout,false);
    printTimeSlotsInFile(timeslotsAminAsyncCom,path+"AminAsyncComTimeline");
    timeslotsAminAsyncCom->clear();


    // long minint_com=10000;
    // vector <Timeslot> *timeslotsAminMinIntCom=schedulerAminMinIntCom(jobs,tasks,apisRM,schedulejobnum,minint_com,false);
    // printTimeSlotsInFile(timeslotsAminMinIntCom,path+"AminMinIntComTimeline");
    
    
    vector <Timeslot> *timeslotsAminIdleCom=schedulerAminIdleCom(jobs,tasks,apisRM,schedulejobnum,false);
    printTimeSlotsInFile(timeslotsAminIdleCom,path+"AminIdleComTimeline");
    timeslotsAminIdleCom->clear();

    vector <Timeslot> *timeslotsRodriguez=schedulerRodriguez(jobs,tasks,schedulejobnum);
    printTimeSlotsInFile(timeslotsRodriguez,path+"RodriguezTimeline");
    timeslotsRodriguez->clear();

    vector <Timeslot> *timeslotsWang=schedulerWang(jobs,schedulejobnum,tasks);
    printTimeSlotsInFile(timeslotsWang,path+"WangTimeline");
    timeslotsWang->clear();

    vector <Timeslot> *timeslotsDelayWCET=schedulerDelayWCET(jobs,tasks,schedulejobnum);
    printTimeSlotsInFile(timeslotsDelayWCET,path+"DelayWCETTimeline");
    timeslotsDelayWCET->clear();

    vector <Timeslot> *timeslotsWorstCaseResponeTime=schedulerWorstCaseResponeTime(jobs,tasks,schedulejobnum);
    printTimeSlotsInFile(timeslotsWorstCaseResponeTime,path+"WCRTTimeline");
    timeslotsWorstCaseResponeTime->clear();

    // // printf("\n*********************Printing timelines*********************\n");
    // // for(int i=0;i<corenum;i++){
    // //     cout<<"core "<<i<<":\n";
    // //     printTimeSlots(timeslotsAmin[i]);
    // // }
    Job *jobsEDF=copyJobs(jobs);
    makeEDFPriorities(jobsEDF);
    // // printJobs(jobs,jobnum);
    // // cout<<"---------------------------------------------------------------"<<endl;
    // // printJobs(jobsEDF,jobnum);
    // printf("\n*********************AMINEDF*********************\n");
    vector <Timeslot> *timeslotsAminEDF=schedulerAmin(jobsEDF,tasks,apisEDF,schedulejobnum,true);
    printTimeSlotsInFile(timeslotsAminEDF,path+"AminEDFTimeline");
    timeslotsAminEDF->clear();

    // printf("\n*********************AMINAttackEDF*********************\n");
    vector <Timeslot> *timeslotsAminAttackEDF=schedulerAminAttack(jobsEDF,tasks,apisEDF,schedulejobnum,true);
    printTimeSlotsInFile(timeslotsAminAttackEDF,path+"AminAttackEDFTimeline");
    timeslotsAminAttackEDF->clear();
    
    // printf("\n*********************AMINNoComEDF*********************\n");
    vector <Timeslot> *timeslotsAminNoComEDF=schedulerAminNoCom(jobsEDF,tasks,apisEDF,schedulejobnum,true);
    printTimeSlotsInFile(timeslotsAminNoComEDF,path+"AminNoComEDFTimeline");
    timeslotsAminNoCom->clear();

    // printf("\n*********************AMINPeriodicComEDF*********************\n");
    vector <Timeslot> *timeslotsAminPeriodicComEDF=schedulerAminPeriodicCom(jobsEDF,tasks,apisEDF,schedulejobnum,timeout,periodcom,true);
    printTimeSlotsInFile(timeslotsAminPeriodicComEDF,path+"AminPeriodicComEDFTimeline");
    timeslotsAminPeriodicComEDF->clear();

    // printf("\n*********************AMINAsyncComEDF*********************\n");
    vector <Timeslot> *timeslotsAminAsyncComEDF=schedulerAminAsyncCom(jobsEDF,tasks,apisEDF,schedulejobnum,timeout,true);
    printTimeSlotsInFile(timeslotsAminAsyncComEDF,path+"AminAsyncComEDFTimeline");
    timeslotsAminAsyncComEDF->clear();

    // vector <Timeslot> *timeslotsAminMinIntComEDF=schedulerAminMinIntCom(jobsEDF,tasks,apisEDF,schedulejobnum,minint_com,true);
    // printTimeSlotsInFile(timeslotsAminMinIntComEDF,path+"AminMinIntComEDFTimeline");

    vector <Timeslot> *timeslotsAminIdleComEDF=schedulerAminIdleCom(jobsEDF,tasks,apisEDF,schedulejobnum,true);
    printTimeSlotsInFile(timeslotsAminIdleComEDF,path+"AminIdleComEDFTimeline");
    timeslotsAminIdleComEDF->clear();
    
    vector <Timeslot> *timeslotsRodriguezEDF=schedulerRodriguez(jobsEDF,tasks,schedulejobnum);
    printTimeSlotsInFile(timeslotsRodriguezEDF,path+"RodriguezEDFTimeline");
    timeslotsRodriguezEDF->clear();

    vector <Timeslot> *timeslotsWangEDF=schedulerWang(jobsEDF,schedulejobnum,tasks);
    printTimeSlotsInFile(timeslotsWangEDF,path+"WangEDFTimeline");
    timeslotsWangEDF->clear();

    vector <Timeslot> *timeslotsDelayWCETEDF=schedulerDelayWCET(jobsEDF,tasks,schedulejobnum);
    printTimeSlotsInFile(timeslotsDelayWCETEDF,path+"DelayWCETEDFTimeline");
    timeslotsDelayWCETEDF->clear();

    vector <Timeslot> *timeslotsWorstCaseResponeTimeEDF=schedulerWorstCaseResponeTime(jobsEDF,tasks,schedulejobnum);
    printTimeSlotsInFile(timeslotsWorstCaseResponeTimeEDF,path+"WCRTEDFTimeline");
    timeslotsWorstCaseResponeTimeEDF->clear();

    // #if CALCULATE_OVERHEAD == 1
    //     printSchedulingOverheadsInFile(&ScheduleO,path+"overhead");
    // #endif
    
    return 0;
}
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



class Job
{
    public:
    int tid;
    int jid;
    long priority;
    long release;
    int wcet;
    long deadline;
    int *AETs;
    Job(int tid,
    int jid,
    long priority,
    long release,
    int wcet,
    long deadline,
    int *AETs){
        this->tid=tid;
        this->jid=jid;
        this->priority=priority;
        this->release=release;
        this->wcet=wcet;
        this->deadline=deadline;
        this->AETs=new int[corenum];
        for(int i=0;i<corenum;i++)
            this->AETs[i]=AETs[i];
    }
    Job& operator=(const Job& job)
    {
        this->tid=job.tid;
        this->jid=job.jid;
        this->priority=job.priority;
        this->release=job.release;
        this->wcet=job.wcet;
        this->deadline=job.deadline;
        this->AETs=new int[corenum];
        for(int i=0;i<corenum;i++)
            this->AETs[i]=job.AETs[i];
        return *this;
    }
    Job(const Job &job){
        this->tid=job.tid;
        this->jid=job.jid;
        this->priority=job.priority;
        this->release=job.release;
        this->wcet=job.wcet;
        this->deadline=job.deadline;
        this->AETs=new int[corenum];
        for(int i=0;i<corenum;i++)
            this->AETs[i]=job.AETs[i];
    }

    Job(){
        this->tid=-1;
        this->jid=-1;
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
    vector<Job> jobs;

    Task(int id, int period, int deadline, int wcet, int bcet, int priority){
        this->id=id;
        this->period=period;
        this->deadline=deadline;
        this->wcet=wcet;
        this->bcet=bcet;
        this->priority=priority;
    }

    Task(){

    }
};

class Timeslot
{
    public:
        long start;
        long end;
        Job job;
        char reason;
        long tlast;
        Timeslot(long start, long end, Job job,char reason,long tlast=0){
            this->start=start;
            this->end=end;
            this->job=job;
            this->reason=reason;
            this->tlast=tlast;
        }
};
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

    file.close();
    Task *tasks=new Task[nrow];
    *apisRM=new int[nrow];
    *apisEDF=new int[nrow];
    FILE* fp = fopen(filename.c_str(), "r");
        // Here we have taken size of
        // array 1024 you can modify it
        char buffer[1024];
  
        int row = 0;
        int column = 0;
        char **titles=new char*[ncol];
        for(int i=0;i<ncol;i++)
            titles[i]=new char[20];
        fgets(buffer,1024, fp);
        char* value = strtok(buffer, ", ");
        // printf("\nTitles\n");
        while (value!=NULL) {
                strcpy(titles[column], value);
                // printf("%s\n",titles[column]);
                value = strtok(NULL, ", ");
                column++;
        }
        while (fgets(buffer,1024, fp)) {
            column = 0;
            value = strtok(buffer, ", ");
  
            // To avoid printing of column
            // names in file can be changed
            // according to need

            
  
            while (value) {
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
  
                // printf("%s", value);
                value = strtok(NULL, ", ");
                column++;
            }
            
            row++;
            // printf("\n");
        }
        // Close the file
        fclose(fp);
    return tasks;
}

void printJob(Job *job){
    cout<<"J"<<job->tid<<","<<job->jid<<"";
    cout<<"[P:"<<job->priority<<", ";
    cout<<"R:"<<job->release<<", ";
    cout<<"W:"<<job->wcet<<", ";
    cout<<"D:"<<job->deadline<<", ";
    for(int i=0;i<corenum;i++)
        cout<<"AET"<<i<<":"<<job->AETs[i]<<", ";
    cout<<"]"<<endl;
}

void printJobs(Job *jobs,int num){
    for (int i=0;i<num;i++){
        printJob(&jobs[i]);
    }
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

    while(getline(ss, tok, ',')){
        ncol++;
    }
    while (getline(file, line))
    {
        nrow++;   
    }
    jobnum=nrow;
    corenum=ncol-6;
    // cout<<"number of columns:"<<ncol<<endl<<"number of rows:"<<nrow<<endl;
    file.close();
    char **titles=new char*[ncol];
    for(int i=0;i<ncol;i++)
        titles[i]=new char[20];
    Job* jobs=new Job[nrow];
    for (int i=0;i<nrow;i++){
        jobs[i].AETs=new int[corenum];
    }
    
    FILE* fp = fopen(filename.c_str(), "r");
        // Here we have taken size of
        // array 1024 you can modify it
        char buffer[1024];
        int row = 0;
        int column = 0;
        int cn=0;
        fgets(buffer,1024, fp);
        char* value = strtok(buffer, ", ");
        // printf("\ntitles\n");
        while (value!=NULL) {
                strcpy(titles[column], value);
                // printf("%s\n",titles[column]);
                value = strtok(NULL, ", ");
                column++;
        }
        while (fgets(buffer,1024, fp)) {
            column = 0;
            value = strtok(buffer, ", ");
            // To avoid printing of column
            // names in file can be changed
            // according to need
            // Splitting the data
            cn=0;
            while (value) {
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
                    // printf("\taet :");
                    jobs[row].AETs[cn]=stol(value);
                    // printf("\t%s:", titles[6+cn]);
                    cn++;
                }

                
                // printf("%s", value);
                value = strtok(NULL, ", ");
                column++;
            }
            tasks[jobs[row].tid].jobs.push_back(jobs[row]);
            row++;
            // printf("\n");
        }
  
        // Close the file
        fclose(fp);
    quickSortJobs(jobs);
    for(int i=0;i<tasknum;i++)
        sort(tasks[i].jobs.begin(), tasks[i].jobs.end(),less_than_release());
    // printJobs(jobs,jobnum);
    return jobs;
}
void printTimeSlot(Timeslot timeslot){
    cout<<"["<<timeslot.start<<","<<timeslot.end<<"]-> J"<<timeslot.job.tid<<","<<timeslot.job.jid<<endl;
}

void printTimeSlots(vector<Timeslot> timeslots){
    for(int i=0;i<timeslots.size();i++){
        printTimeSlot(timeslots.at(i));
    }
}
#if Calculate_Idle==1
void printIdlesInFile(vector<IdleTime> *idletimes, string filename){
    std::ofstream myfile;
    myfile.open(filename+".csv",std::ofstream::out | std::ofstream::trunc);
    myfile <<"start_time,end_time,task_id,job_id,reason\n";
    for(int j=0;j<idletimes->size();j++){
        myfile<<idletimes->at(j).start_t<<","<<idletimes->at(j).end_t<<"\n";
    }
    myfile.close();
}
#endif
void printTimeSlotsInFile(vector<Timeslot> *timelines,string filename){
    for(int i=0;i<corenum;i++){
        std::ofstream myfile;
        myfile.open (filename+to_string(i)+".csv",std::ofstream::out | std::ofstream::trunc);
        myfile <<"start_time,end_time,task_id,job_id,reason\n";
        for(int j=0;j<timelines[i].size();j++){
        myfile <<timelines[i].at(j).start<<","<<timelines[i].at(j).end<<","<<timelines[i].at(j).job.tid<<","<<timelines[i].at(j).job.jid<<","<<timelines[i].at(j).reason<<","<<timelines[i].at(j).tlast<<"\n";
        }
        myfile.close();
    }
}

#if CALCULATE_OVERHEAD == 1
void printSchedulingOverheadsInFile(vector<ScheduleOverhead> *overheads,string filename){
    std::ofstream myfile;
    myfile.open (filename+".csv",std::ofstream::out | std::ofstream::trunc);
    myfile <<"readysize,imminentsize t_schedule\n";
    for(int j=0;j<(*overheads).size();j++){
        myfile <<(*overheads).at(j).readysize<<","<<(*overheads).at(j).imminentsize<<","<<(*overheads).at(j).t_schedule<<"\n";
    }
    myfile.close();
}
#endif

/*
Schedule released jobs on a core in the time between two consequtive interrupts (job releases) using rodrigues method
*/
vector<Timeslot> scheduleUntilRodriguez(vector<Job> *readyjobs,bool *running,int *advance,int core, long t,long end_t,int lockindex){
    vector<Timeslot> newslots;
    Job *nextjob;
    int elapse;
    // cout<<"core "<<core<<":"<<endl;
    while(t<end_t){
        if(*advance>=(*readyjobs).size() || *advance>=lockindex){
            break;
        }
        nextjob=&((*readyjobs).at(*advance));
        elapse=(*nextjob).AETs[core];
        if(elapse>(end_t-t))
        {
            elapse=end_t-t;
            // cout<<endl<<"Preempting--> "<<"AET is: "<<(*nextjob).AETs[core]<<", end_t - t: "<<end_t-t<<", t: "<<t<<endl;
            (*nextjob).AETs[core]=(*nextjob).AETs[core]-elapse;
            newslots.push_back(Timeslot(t,t+elapse,(*nextjob),'r'));
            // printTimeSlot(*(newslots.end()-1));
            *running=true;
            break;
        }
        else{
            // cout<<"advance: "<<*advance<<", queuesize: "<<(*readyjobs).size()<<endl;
            // for(int i=0;i<readyjobs.size();i++)
            //     printJob(&(readyjobs.at(i)));
            // cout<<endl<<"AET is: "<<(*nextjob).AETs[core]<<", end_t - t: "<<end_t-t<<", t: "<<t<<endl;
            if((*nextjob).AETs[core]>0){
            newslots.push_back(Timeslot(t,t+elapse,(*nextjob),'e'));
            (*nextjob).AETs[core]=0;
            }
            // printTimeSlot(*(newslots.end()-1));
            ++(*advance);
            *running=false;
        }
        t=t+elapse;
    }
    return newslots;
}


vector<Timeslot> scheduleUntilWCET(vector<Job> *readyjobs,Task *tasks,bool *running,int *advance,long *idle_until,int core, long t,long end_t){
    vector<Timeslot> newslots;
    Job *nextjob;
    int elapse;
    // cout<<"core "<<core<<":"<<endl;
    while(t<end_t){
        if((*idle_until)>t){
          t=*idle_until;
        continue;
        }

        if(*advance>=(*readyjobs).size()){
            break;
        }
        nextjob=&((*readyjobs).at(*advance));
        elapse=(*nextjob).AETs[core];
        if(elapse>(end_t-t))
        {
            elapse=end_t-t;
            // cout<<endl<<"Preempting--> "<<"AET is: "<<(*nextjob).AETs[core]<<", end_t - t: "<<end_t-t<<", t: "<<t<<endl;
            (*nextjob).AETs[core]=(*nextjob).AETs[core]-elapse;
            newslots.push_back(Timeslot(t,t+elapse,(*nextjob),'r'));
            // printTimeSlot(*(newslots.end()-1));
            *running=true;
            break;
        }
        else{
            // cout<<"advance: "<<*advance<<", queuesize: "<<(*readyjobs).size()<<endl;
            // for(int i=0;i<readyjobs.size();i++)
            //     printJob(&(readyjobs.at(i)));
            // cout<<endl<<"AET is: "<<(*nextjob).AETs[core]<<", end_t - t: "<<end_t-t<<", t: "<<t<<endl;
            if((*nextjob).AETs[core]>0){
            newslots.push_back(Timeslot(t,t+elapse,(*nextjob),'e'));
            (*nextjob).AETs[core]=0;
            (*idle_until)=t+elapse+(tasks[nextjob->tid].jobs[nextjob->jid].wcet-tasks[nextjob->tid].jobs[nextjob->jid].AETs[core]);
            }
            // printTimeSlot(*(newslots.end()-1));
            ++(*advance);
            *running=false;
        }
        t=t+elapse;
    }
    return newslots;
}

/*
Check allowed priority inversion for a core to see whether it's progress is normal or it is faulty and violates api
*/
bool isPIFaulty(vector<Job> *readyjobs, int advance,long *releasetimes,Task *tasks,int* apis,long slow_tlast,long t, bool EDF){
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
    if(advance>readyjobs->size())
        return true; //if it is faulty and reports an unreasonable progress
    for(int j=0;j<advance;j++){
        t_fin+=(*readyjobs).at(j).wcet;
        for(int i=0;i<tasknum;i++){
            rp=max(t,releasetimes[i]+tasks[i].period);
            if(EDF)
                tpri=rp+tasks[i].deadline;
            else
                tpri=tasks[i].priority;
            if(readyjobs->at(j).priority<=tpri)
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


/*
Check allowed priority inversion before executing next task in the ready queue
advance --> index of the next ready task in the queue: all tasks with indexes between 0 and advance-1 has already been executed on the core.
task[a] has higher priority than task[b] if task[a].priority<task[b].priority
*/
long checkPIBeforeScheduling(vector<Job> *readyjobs, int advance,long *releasetimes,Task *tasks,int* apis,long tlast,long t,bool EDF,long *tfin){
   //the function returns the time that the processor should remain idle until that time
    //readyjobs: is the jobs in the queue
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
    Job nextjob=(*readyjobs).at(advance);
    // if(nextjob.tid==39 && nextjob.jid==807)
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
        (*tfin)+=(nextjob.wcet);
        return t;

    }
    //calculating t_fin which is the maximum time that it may take for the slowest core to finish the tasks that have been executed by this core
    for(int j=0;j<advance;j++)
        t_fin+=(*readyjobs).at(j).wcet;
    //iterating to calculate the wcpi of each task and compare it to its api
    for(int i=0;i<tasknum;i++){
        //rp is the next possible releasetime of the imminent task i which is the maximum between the current time and next relesetime of the task
        rp=max(t,releasetimes[i]+tasks[i].period);
        if(EDF)
            tpri=rp+tasks[i].deadline;
        else
            tpri=tasks[i].priority;
        //if the task has less priority than the nextjob in the queue or if t_fin is less than the next possible releasetime of the job then we don't need to check wcpi for the task
        if(tasks[i].id==nextjob.tid || ((*tfin)+nextjob.wcet)<rp || nextjob.priority<= tpri)
            continue;
        //for calculating the algorithm timing overhead
        imminentcount+=1;
        //this for loop starts from the last executed task in the queue to the begining of the queue or until it reaches a task in the queue which its worst case starting time on the slowest core is less than rp
        wcpi=(*tfin)-rp;
        //adding wcet of the next task in the queue (or the portion of the next task that is executed after t_fin and rp) and then calculate how much delay do we need in order to not miss any deadlines
        idle=wcpi+nextjob.wcet-apis[i];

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
        (*tfin)+=(nextjob.wcet);
        if(t_fin+nextjob.wcet!=*tfin){
            cout<<"ERROR"<<endl;
            cout<<"correct t_fin is: "<<t_fin+nextjob.wcet<<" my tfin is: "<<*tfin<<endl;
        }
    }
    return idle_until;
}

vector<Timeslot> scheduleUntilAmin(vector<Job> *readyjobs,bool *running,int *advance,long *releasetimes, Task* tasks, int *apis, long *mytlast,long slow_tlast,int core, long t,long end_t,bool EDF,long *tfin,int lockindex){
    vector<Timeslot> newslots;
    long idle_until=0;
    Job *nextjob;
    int elapse;
    // cout<<"core "<<core<<":"<<endl;
    while(t<end_t){
        //FOR DEBUG DEADLINE MISS      
        // if(t==403689600)
        //     cout<<"hey"<<endl;
        // if(t==403899966)
        //     cout<<"END"<<endl;
        if((*advance>=(*readyjobs).size()) || (*advance>=lockindex)){
            break;
        }
        //next job in the queue
        nextjob=&((*readyjobs).at(*advance));
        //if the core is idle
        if(*running==false){
            //find the time that we should remain idle until then to don't miss any deadline
            *mytlast=t;
            idle_until=checkPIBeforeScheduling(readyjobs,*advance,releasetimes,tasks,apis,slow_tlast,t,EDF,tfin);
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
        elapse=(*nextjob).AETs[core];
        if(elapse>(end_t-t))
        {
            #if debug_com1==1
                cout<<"replica "<<core<<"not finished task "<<(*nextjob).tid <<" (WCET"<<nextjob->wcet<<") remaining:"<<(*nextjob).AETs[core]<<" available time: "<<end_t-t<<endl;
            #endif
            elapse=end_t-t;
            // cout<<endl<<"Preempting--> "<<"AET is: "<<(*nextjob).AETs[core]<<", end_t - t: "<<end_t-t<<", t: "<<t<<endl;
            (*nextjob).AETs[core]=(*nextjob).AETs[core]-elapse;
            *running=true;
            newslots.push_back(Timeslot(t,t+elapse,(*nextjob),'r',slow_tlast));
            // printTimeSlot(*(newslots.end()-1));
            break;
        }
        else{
            // cout<<"advance: "<<*advance<<", queuesize: "<<readyjobs.size()<<endl;
            // for(int i=0;i<readyjobs.size();i++)
            //     printJob(&(readyjobs.at(i)));
            // cout<<endl<<"AET is: "<<(*nextjob).AETs[core]<<", end_t - t: "<<end_t-t<<", t: "<<t<<endl;
            newslots.push_back(Timeslot(t,t+elapse,(*nextjob),'e',slow_tlast));
            // worstcaseproj.push_back(Timeslot(slow_tlast,slow_tlast+nextjob->wcet,(*nextjob)));
            (*nextjob).AETs[core]=0;
            //FOR DEBUG DEADLINE MISS   
            #if DM_DEBUG == 1   
            if(t+elapse>(*nextjob).deadline){
                cout<<DM_count<<" Deadline Miss ON CORE"<<core<<"! Job "<<nextjob->tid<<","<<nextjob->jid<<" RT="<<t+elapse<<" deadline:"<<(*nextjob).deadline<<endl;
                DM_count++;
                // exit(0);
            }
            #endif
            // printTimeSlot(*(newslots.end()-1));
            ++(*advance);
            *running=false;
            t=t+elapse;
            #if debug_com1==1
                cout<<"replica "<<core<<"finished task "<<(*nextjob).tid <<" (WCET"<<nextjob->wcet<<") at:"<<t<<endl;
            #endif
            *mytlast=t;
        }
        
    }

    return newslots;
}

/*
Schedule released jobs on a core in the time between two consequtive interrupts (job releases) using our method
*/
vector<Timeslot> scheduleUntilAmin2(vector<Job> *readyjobs,bool *running, bool *idle,int *advance,long *releasetimes, Task* tasks, int *apis, long *mytlast,long slow_tlast,int core, long *t,long *next_t,bool EDF,long *tfin){
    vector<Timeslot> newslots;
    long idle_until=0;
    Job *nextjob;
    int elapse;
    // cout<<"core "<<core<<":"<<endl;
    while(*t<*next_t){
        //FOR DEBUG DEADLINE MISS      
        // if(t==403689600)
        //     cout<<"hey"<<endl;
        // if(t==403899966)
        //     cout<<"END"<<endl;
        if(*advance>=(*readyjobs).size()){
            *t=*next_t;
            break;
        }
        //next job in the queue
        nextjob=&((*readyjobs).at(*advance));
        //if the core is idle
        if(*running==false){
            //find the time that we should remain idle until then to don't miss any deadline
            idle_until=checkPIBeforeScheduling(readyjobs,*advance,releasetimes,tasks,apis,slow_tlast,*t,EDF,tfin);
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
        elapse=(*nextjob).AETs[core];
        if(elapse>(*next_t-*t))
        {
            *idle=false;
            #if debug_com1==1
                cout<<"replica "<<core<<"not finished task "<<(*nextjob).tid <<" (WCET"<<nextjob->wcet<<") remaining:"<<(*nextjob).AETs[core]<<" available time: "<<*next_t-*t<<endl;
            #endif
            elapse=*next_t-*t;
            // cout<<endl<<"Preempting--> "<<"AET is: "<<(*nextjob).AETs[core]<<", *next_t - *t: "<<*next_t-*t<<", *t: "<<*t<<endl;
            (*nextjob).AETs[core]=(*nextjob).AETs[core]-elapse;
            *running=true;
            newslots.push_back(Timeslot(*t,*t+elapse,(*nextjob),'r',slow_tlast));
            *t=*t+elapse;
            // printTimeSlot(*(newslots.end()-1));
            break;
        }
        else{
            // cout<<"advance: "<<*advance<<", queuesize: "<<readyjobs.size()<<endl;
            // for(int i=0;i<readyjobs.size();i++)
            //     printJob(&(readyjobs.at(i)));
            // cout<<endl<<"AET is: "<<(*nextjob).AETs[core]<<", *next_t - *t: "<<*next_t-*t<<", *t: "<<*t<<endl;
            *idle=false;
            newslots.push_back(Timeslot(*t,*t+elapse,(*nextjob),'e',slow_tlast));
            // worstcaseproj.push_back(Timeslot(slow_tlast,slow_tlast+nextjob->wcet,(*nextjob)));
            (*nextjob).AETs[core]=0;
            //FOR DEBUG DEADLINE MISS   
            #if DM_DEBUG == 1   
            if(*t+elapse>(*nextjob).deadline){
                cout<<DM_count<<" Deadline Miss! RT="<<*t+elapse<<" deadline:"<<(*nextjob).deadline<<endl;
                DM_count++;
                // exit(0);
            }
            #endif
            // printTimeSlot(*(newslots.end()-1));
            ++(*advance);
            *running=false;
            *t=*t+elapse;
            #if debug_com1==1
                cout<<"replica "<<core<<"finished task "<<(*nextjob).tid <<" (WCET"<<nextjob->wcet<<") at:"<<*t<<endl;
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

/* 
Remove the tasks that are executed on all of the cores from the ready queue and update progresses
*/



void normalizeQueue(vector<Job> *readyjobs, int min_prog){
    if(min_prog>0){
        (*readyjobs).erase((*readyjobs).begin(),(*readyjobs).begin()+min_prog);
    }
}

void normalizeProgresses(int *advances, int min_prog,int* prev_max_prog=NULL){
    for(int i=0;i<corenum;i++)
        advances[i]-=min_prog;
    if(prev_max_prog)
        (*prev_max_prog)=-min_prog;
}

int findInsersionPointRodriguez(vector<Job> *readyjobs, int*advances, bool *running, Job job)
{
    int fc=findFastCore(advances,running);
    int insersion_point=advances[fc]+int(running[fc]);
    while(insersion_point<(*readyjobs).size()){
        if((*readyjobs).at(insersion_point).priority>job.priority)
            break;
        insersion_point++;
    }
    return insersion_point;
}

int findInsersionPointWang(vector<Job> *readyjobs, int*advances, bool *running, Job job)
{
    int insersion_point=findAverageProgress(advances,running);
    while(insersion_point<(*readyjobs).size()){
        if((*readyjobs).at(insersion_point).priority>job.priority)
            break;
        insersion_point++;
    }
    return insersion_point;
}

void releaseJobRodriguez(vector<Job> *readyjobs,int *advances,bool* running,Job job){
    // cout<<"size after erase: "<<readyjobs->size()<<endl;

    int insersion_point=findInsersionPointRodriguez(readyjobs,advances,running,job);
    
    (*readyjobs).insert((*readyjobs).begin()+insersion_point, job);

    // cout<<"insersion_point: "<<insersion_point<<endl;
}

void releaseJobWang(vector<Job> *readyjobs,int *advances,bool* running,Job job,Task *tasks){
    // cout<<"size after erase: "<<readyjobs->size()<<endl;

    int insersion_point=findInsersionPointWang(readyjobs,advances,running,job);
    // Rollback
    
    (*readyjobs).insert((*readyjobs).begin()+insersion_point, job);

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

/* Find the progress made by the fastest non-faulty core */
int findFastNonFaultyCore(vector<Job> *readyjobs, int*advances, bool *running, long* releasetimes, Task *tasks, int* apis, long slow_tlast , long t,bool EDF){
    int *cadvances=new int[corenum];
    for(int i=0;i<corenum;i++)
        cadvances[i]=advances[i];
    int fc=findFastCore(cadvances,running);
    int max_prog=cadvances[fc]+int(running[fc]);
    //UNCOMMENT
    while(isPIFaulty(readyjobs,max_prog,releasetimes,tasks,apis,slow_tlast,t,EDF)){
        cout<<"******************************************Faulty Core Found: "<<fc<<endl;
        cout<<"Faulty found*** at time:"<<t<<endl;
        cadvances[fc]=-2;
        // advances[fc]=0;
        fc=findFastCore(cadvances,running);
        max_prog=cadvances[fc]+int(running[fc]);
    }
    //for debuging
    // if(fc==0){
        
    //     int t_fin=tlast;
    //     for(int j=0;j<max_prog;j++)
    //         t_fin+=(*readyjobs).at(j).wcet;
    //     cout<<"t = "<<t<<" t_fin = "<<t_fin<<" slow_tlast = "<<tlast<<endl;
    //     for(int i=0;i<corenum;i++)
    //         cout<<"core "<<i<<" prog: "<<advances[i]<<endl;
    // }
    // for(int i=0;i<corenum;i++){
    //     if(cadvances[i]<0){
    //         ((*readyjobs)[advances[i]]).AETs[i]=0;
    //         advances[i]=max_prog;
    //         running[i]=false;
    //     }
    // }
    return fc;
}

/*
Finding the insersion point for a newly released task based on the executed tasks on the fastest non-faulty core
*/
int findLastAllowedProgress(vector<Job> *readyjobs, long* releasetimes, Task *tasks, int* apis, long slow_tlast , long t,bool EDF){
    long wcpi;
    long rp;
    long t_fin=slow_tlast;
    long idle;
    int api;
    long tpri;
    int inp=readyjobs->size();
    bool slackviolation=false;
    if(readyjobs->size()<=1)
        return readyjobs->size(); //if it was just one task ahead of the slow core
    for(int j=0;j<readyjobs->size();j++){
        slackviolation=false;
        t_fin+=(*readyjobs).at(j).wcet;
        for(int i=0;i<tasknum;i++){
            rp=max(t,releasetimes[i]+tasks[i].period);
            if(EDF)
                tpri=rp+tasks[i].deadline;
            else
                tpri=tasks[i].priority;
            if(readyjobs->at(j).priority<=tpri)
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

int findInsersionPointAminNoCom(vector<Job> *readyjobs, long* releasetimes, Task *tasks, int* apis,int *prev_max_prog, long slow_tlast , long t,Job job,bool EDF,int*advances=NULL,bool* running=NULL)
{
    // int fc=findFastCore(advances,running);
    // int LAP=advances[fc]+int(running[fc]);
    // cout<<"LAP: "<<LAP<<endl;
    // cout<<"size: "<<readyjobs->size()<<endl;
    int LAP=findLastAllowedProgress(readyjobs,  releasetimes, tasks, apis, slow_tlast , t,EDF);
    *prev_max_prog=max(LAP,*prev_max_prog);
    int insersion_point=*prev_max_prog;
    while(insersion_point<readyjobs->size()){
        if(readyjobs->at(insersion_point).priority>job.priority)
            break;
        insersion_point++;
    }
    return insersion_point;
}

int findInsersionPointAmin(vector<Job> *readyjobs, long* releasetimes, Task *tasks, int* apis,int *prev_max_prog, long slow_tlast , long t,Job job,bool EDF,int*advances=NULL,bool* running=NULL)
{
    int fnc=findFastNonFaultyCore(readyjobs, advances, running, releasetimes, tasks, apis, slow_tlast , t,EDF);
    *prev_max_prog=max(advances[fnc]+int(running[fnc]),*prev_max_prog);
    int insersion_point=*prev_max_prog;
    while(insersion_point<readyjobs->size()){
        if(readyjobs->at(insersion_point).priority>job.priority)
            break;
        insersion_point++;
    }
    return insersion_point;
}


void releaseJobAmin(vector<Job> *readyjobs, long* releasetimes, Task *tasks, int* apis,int *prev_max_prog ,long *slow_tlast, long t,Job job,bool EDF,int*advances=NULL,bool *running=NULL){
    

    // cout<<sc<<" ------ "<<advances[sc]<<endl;

    int insersion_point=findInsersionPointAmin(readyjobs,releasetimes, tasks,  apis, prev_max_prog, *slow_tlast , t, job,EDF,advances,running);
    
    (*readyjobs).insert((*readyjobs).begin()+insersion_point, job);

    releasetimes[job.tid]=job.release;

}

void releaseJobAminNoCom(vector<Job> *readyjobs, long* releasetimes, Task *tasks, int* apis,int *prev_max_prog ,long *slow_tlast, long t,Job job,bool EDF,int*advances=NULL,bool *running=NULL){
    

    // cout<<sc<<" ------ "<<advances[sc]<<endl;

    int insersion_point=findInsersionPointAminNoCom(readyjobs,releasetimes, tasks,  apis, prev_max_prog, *slow_tlast , t, job,EDF,advances,running);
    
    (*readyjobs).insert((*readyjobs).begin()+insersion_point, job);

    releasetimes[job.tid]=job.release;

}

void NormalizeByWCP(vector<Job> *readyjobs, int*advances,bool *running, long* tlasts, int *prev_max_prog, long *slow_tlast,long *tfin,long event_t){
    long wcp=*slow_tlast;
    int progwcp=readyjobs->size();
    #if debug_com1==1
        cout<<"wcp before:"<<wcp<<endl;
    #endif
    for(int j=0;j<readyjobs->size();j++){
        #if debug_com1==1
            cout<<"WCET"<<readyjobs->at(j).wcet<<endl;
        #endif
        if(wcp+readyjobs->at(j).wcet>event_t){
            progwcp=j;
            break;
        }
        wcp+=(readyjobs->at(j).wcet);
    }
    #if debug_com1==1
    cout<<"wcp:"<<wcp<<" event_t:"<<event_t<<endl;
    cout<<"progwcp:"<<progwcp<<" size"<<readyjobs->size()<<endl;
    #endif
    if(progwcp>0){
        *slow_tlast=wcp;
        normalizeProgresses(advances,progwcp,prev_max_prog);
        normalizeQueue(readyjobs,progwcp);
        for(int i=0;i<corenum;i++){
            if(advances[i]<0){
                cout<<"ERROR: Negative advance!"<<endl;
                exit(0);
                }
        }
    }
    if(readyjobs->size()==0){
        for(int i=0;i<corenum;i++)
            tlasts[i]=event_t;
        *slow_tlast=event_t;
    }
    for(int i=0;i<corenum;i++){
        tfin[i]=(*slow_tlast);
        for(int j=0;j<(advances[i]+int(running[i]));j++)
            tfin[i]+=readyjobs->at(j).wcet;
    }


}


void NormalizeBySlowCore(vector<Job> *readyjobs, int*advances,bool *running, long* tlasts, int *prev_max_prog, long *slow_tlast,long *tfin,long event_t){
        int sc=findSlowCoreAmin(advances,running,tlasts);
        int min_prog=advances[sc];
        normalizeProgresses(advances,min_prog,prev_max_prog);
        normalizeQueue(readyjobs,min_prog);
        if(running[sc]==false){
            for(int i=0;i<corenum;i++){
                tlasts[i]=event_t;
            }
            *slow_tlast=event_t;
        }
        else{
            *slow_tlast=tlasts[sc];
        }
        for(int i=0;i<corenum;i++){
            tfin[i]=(*slow_tlast);
            for(int j=0;j<(advances[i]+int(running[i]));j++)
                tfin[i]+=readyjobs->at(j).wcet;
        }
        //Computing slow_tlast when all cores are idle
}


int getLockIndex(vector<Job> *readyjobs,bool running,int advance,long slow_tlast, long end_t, int timeout){
    long t_fin=slow_tlast;
    // if(advance+running>=readyjobs->size())
    //     return advance;
    for(int j=0;j<advance+running;j++)
        t_fin+=(*readyjobs).at(j).wcet;
    if(t_fin>end_t+timeout)
        return advance+running;
    else{
        // cout<<"----------------------------------------HERE----------------------------------"<<endl;
        return advance+running+1;        
    }
}

long getQtfin(vector<Job> *readyjobs,long slow_tlast){
    long t_fin=slow_tlast;
    for(int j=0;j<readyjobs->size();j++)
    {
        t_fin+=(*readyjobs).at(j).wcet;
    }
    return t_fin;

}

vector<Timeslot>* schedulerAmin(Job *jobs,Task *tasks,int* apis,int schedulejobnum,int timeout,bool EDF){
    vector<Timeslot> *timeslots=new vector<Timeslot>[corenum];
    vector<Timeslot> newtimeslots;
    long end_t;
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
    vector<Job> readyjobs;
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
            if(readyjobs.size()>advances[i]){
            #if debug_com1==1
                cout<<endl<<"advance before: "<<advances[i]<<endl;
                cout<<"t:"<<t<<" next_t:"<<next_t<<"wcet: "<<readyjobs.at(0).wcet<<" aet["<<i<<"]="<<readyjobs.at(0).AETs[i]<<endl;
            #endif
            newtimeslots=scheduleUntilAmin(&readyjobs,&(running[i]),&(advances[i]),releasetimes,tasks,apis,&(tlasts[i]),slow_tlast,i,t,next_t,EDF,&(tfin[i]),jobnum);

            // cout<<endl<<"advance after: "<<advances[i]<<endl;
        
            timeslots[i].insert(timeslots[i].end(), newtimeslots.begin(), newtimeslots.end());
            }
        }
        long Qtfin=getQtfin(&readyjobs,slow_tlast);
        if(Qtfin<=next_t+timeout){
            // cout<<"HERE--------------- at time:"<<next_t<<endl;
            NormalizeByWCP(&readyjobs,advances,running,tlasts,&prev_max_prog,&slow_tlast,tfin,next_t);
        }
        else{
            for(int i=0;i<corenum;i++){
                int lockindex=getLockIndex(&readyjobs,running[i],advances[i],slow_tlast,next_t,timeout);
                if(readyjobs.size()>advances[i]){
                    newtimeslots=scheduleUntilAmin(&readyjobs,&(running[i]),&(advances[i]),releasetimes,tasks,apis,&(tlasts[i]),slow_tlast,i,next_t,next_t+timeout,EDF,&(tfin[i]),lockindex);       
                    timeslots[i].insert(timeslots[i].end(), newtimeslots.begin(), newtimeslots.end());
                }
            }
            next_t=next_t+timeout;
            //Computing slow_tlast for releaseJob
            #if debug_com1==1
            cout<<"before before at time:"<<t<<" next_t is:"<<next_t<<" slowest tlast is:"<<slow_tlast<<endl;
            for(int i=0;i<corenum;i++){
                cout<<"advance "<<i<<": "<<advances[i]<<" running "<<i<<": "<<running[i]<<endl;
            }
            #endif
            // NormalizeByWCP(&readyjobs,advances,running,tlasts,&prev_max_prog,&slow_tlast,tfin,next_t);
            #if debug_com1==1
            cout<<"before: size of readyqueue:"<<readyjobs.size()<<endl;
            for(int i=0;i<corenum;i++){
                cout<<"advance "<<i<<" :"<<advances[i]<<endl;
            }
            #endif
            NormalizeBySlowCore(&readyjobs,advances,running,tlasts,&prev_max_prog,&slow_tlast,tfin,next_t);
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
        }
        while(pos<jobnum && jobs[pos].release<=next_t)
        {
        // cout<<"time: "<<next_t<<endl;
        releaseJobAmin(&readyjobs,releasetimes, tasks,  apis,&prev_max_prog,&slow_tlast , next_t, jobs[pos],EDF,advances,running);
        pos++;
        
        }

        t=min(end_t,next_t);
    }
    return timeslots;
}

/*
Scheduling jobs on all of the cores:
It receives jobs, tasks, and api of the task, and add the tasks to the ready queue of on all of the cores as the time passes from their release time. then it schedule the jobs on each core.
*/
vector<Timeslot>* schedulerAminIdleCom(Job *jobs,Task *tasks,int* apis,int schedulejobnum,bool idlecom, bool EDF){
    vector<Timeslot> *timeslots=new vector<Timeslot>[corenum];
    vector<Timeslot> newtimeslots;
    long end_t;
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
    vector<Job> readyjobs;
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
                if(readyjobs.size()>advances[i]){
                    #if debug_com1==1
                        cout<<endl<<"advance before: "<<advances[i]<<endl;
                        cout<<"t:"<<t<<" next_t:"<<next_t<<"wcet: "<<readyjobs.at(0).wcet<<" aet["<<i<<"]="<<readyjobs.at(0).AETs[i]<<endl;
                    #endif
                    if(t[i]<next_t[i]){
                        newtimeslots=scheduleUntilAmin2(&readyjobs,&(running[i]),&(idle[i]),&(advances[i]),releasetimes,tasks,apis,&(tlasts[i]),slow_tlast,i,&(t[i]),&(next_t[i]),EDF,&(tfin[i]));
                        timeslots[i].insert(timeslots[i].end(), newtimeslots.begin(), newtimeslots.end());
                    }
                    if(idle[i]==false /*|| running[i]==true || advances[i]==readyjobs.size()*/){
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
            if(all_idle==true && idlecom==true){
                NormalizeBySlowCore(&readyjobs,advances,running,tlasts,&prev_max_prog,&slow_tlast,tfin,idle_start);
                for(int i=0;i<corenum;i++){
                    idle[i]=false;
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
        NormalizeByWCP(&readyjobs,advances,running,tlasts,&prev_max_prog,&slow_tlast,tfin,event_t);
        #if debug_com1==1
        cout<<"before: size of readyqueue:"<<readyjobs.size()<<endl;
        for(int i=0;i<corenum;i++){
            cout<<"advance "<<i<<" :"<<advances[i]<<" running "<<i<<": "<<running[i]<<endl;
        }
        #endif

        while(pos<jobnum && jobs[pos].release<=event_t)
        {

        releaseJobAminNoCom(&readyjobs,releasetimes, tasks,  apis,&prev_max_prog,&slow_tlast , event_t, jobs[pos],EDF,advances,running);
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

vector<Timeslot>* schedulerRodriguez(Job *jobs, Task *tasks, int schedulejobnum,int timeout){
    vector<Timeslot> *timeslots=new vector<Timeslot>[corenum];
    vector<Timeslot> newtimeslots;
    long end_t;
    if (schedulejobnum<=jobnum)
        end_t=jobs[schedulejobnum-1].deadline;
    else
        end_t=jobs[jobnum-1].deadline;
    int pos=0;
    vector<Job> readyjobs;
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
            if(readyjobs.size()>advances[i]){
            // cout<<endl<<"advance before: "<<advances[i]<<endl;
            newtimeslots=scheduleUntilRodriguez(&readyjobs,&(running[i]),&(advances[i]),i,t,next_t,jobnum);
            // cout<<endl<<"advance after: "<<advances[i]<<endl;
            timeslots[i].insert(timeslots[i].end(), newtimeslots.begin(), newtimeslots.end());
            }
        }
        //Schedule until timeout
        for(int i=0;i<corenum;i++){
            if(readyjobs.size()>advances[i]){
            newtimeslots=scheduleUntilRodriguez(&readyjobs,&(running[i]),&(advances[i]),i,next_t,next_t+timeout,advances[i]+running[i]);
            timeslots[i].insert(timeslots[i].end(), newtimeslots.begin(), newtimeslots.end());
            }
        }
        next_t=next_t+timeout;
        int sc=findSlowCore(advances,running);
        int min_prog=advances[sc];
        normalizeQueue(&readyjobs,min_prog);
        normalizeProgresses(advances,min_prog);
        while(pos<jobnum && jobs[pos].release<=next_t)
        {
        releaseJobRodriguez(&readyjobs,advances,running,jobs[pos]);
        // cout<<"readyjobs at time "<<next_t<<" are: "<<endl;
        // for(int i=0;i<readyjobs.size();i++){
        //     printJob(&(readyjobs.at(i)));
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


vector<Timeslot>* schedulerDelayWCET(Job *jobs, Task *tasks, int schedulejobnum){


    vector<Timeslot> *timeslots=new vector<Timeslot>[corenum];
    vector<Timeslot> newtimeslots;
    long end_t;
    if (schedulejobnum<=jobnum)
        end_t=jobs[schedulejobnum-1].deadline;
    else
        end_t=jobs[jobnum-1].deadline;
    int pos=0;
    vector<Job> readyjobs;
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
            if(readyjobs.size()>advances[i]){
            // cout<<endl<<"advance before: "<<advances[i]<<endl;
            newtimeslots=scheduleUntilWCET(&readyjobs,tasks,&(running[i]),&(advances[i]),&(idle_until[i]),i,t,next_t);
            // cout<<endl<<"advance after: "<<advances[i]<<endl;
            timeslots[i].insert(timeslots[i].end(), newtimeslots.begin(), newtimeslots.end());
            }
        }
        int sc=findSlowCore(advances,running);
        int min_prog=advances[sc];
        normalizeQueue(&readyjobs,min_prog);
        normalizeProgresses(advances,min_prog);
        while(pos<jobnum && jobs[pos].release<=next_t)
        {
        releaseJobRodriguez(&readyjobs,advances,running,jobs[pos]);
        // cout<<"readyjobs at time "<<next_t<<" are: "<<endl;
        // for(int i=0;i<readyjobs.size();i++){
        //     printJob(&(readyjobs.at(i)));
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


vector<Timeslot>* schedulerWorstCaseResponeTime(Job *fjobs, int schedulejobnum){
    vector<Timeslot> *timeslots=new vector<Timeslot>[corenum];
    vector<Timeslot> newtimeslots;

    Job *jobs=new Job[jobnum];
    for (int i=0;i<schedulejobnum;i++){
        jobs[i]=fjobs[i];
        jobs[i].AETs[0]=jobs[i].wcet;
        }
    long end_t;
    if (schedulejobnum<=jobnum)
        end_t=jobs[schedulejobnum-1].deadline;
    else
        end_t=jobs[jobnum-1].deadline;
    int pos=0;
    vector<Job> readyjobs;
    int advance=0;
    bool running=false;

    long t=0;
    long next_t;
    while(t<end_t){
        if(pos>=jobnum)
            next_t=end_t;
        else
            next_t=jobs[pos].release;
            if(readyjobs.size()>advance){
            newtimeslots=scheduleUntilRodriguez(&readyjobs,&running,&advance,0,t,next_t,jobnum);
            // cout<<endl<<"advance after: "<<advance<<endl;
            for (int i=0;i<corenum;i++)
                timeslots[i].insert(timeslots[i].end(), newtimeslots.begin(), newtimeslots.end());

        }
        while(pos<jobnum && jobs[pos].release<=next_t)
        {
        releaseJobWorstCase(&readyjobs,&advance,running,jobs[pos]);
        // cout<<"readyjobs at time "<<next_t<<" are: "<<endl;
        // for(int i=0;i<readyjobs.size();i++){
        //     printJob(&(readyjobs.at(i)));
        //     cout<<", ";
        // }
        pos++;
        }
        t=min(end_t,next_t);
    }
    return timeslots;
}



vector<Timeslot>* schedulerWang(Job *jobs, int schedulejobnum,Task *tasks,int timeout){
    vector<Timeslot> *timeslots=new vector<Timeslot>[corenum];
    vector<Timeslot> newtimeslots;
    long end_t;
    if (schedulejobnum<=jobnum)
        end_t=jobs[schedulejobnum-1].deadline;
    else
        end_t=jobs[jobnum-1].deadline;
    int pos=0;
    vector<Job> readyjobs;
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
            if(readyjobs.size()>advances[i]){
            // cout<<endl<<"advance before: "<<advances[i]<<endl;
            newtimeslots=scheduleUntilRodriguez(&readyjobs,&(running[i]),&(advances[i]),i,t,next_t,jobnum);
            // cout<<endl<<"advance after: "<<advances[i]<<endl;
            timeslots[i].insert(timeslots[i].end(), newtimeslots.begin(), newtimeslots.end());
            }
        }
        //Scheduele until timeout
        for(int i=0;i<corenum;i++){
            if(readyjobs.size()>advances[i]){
            newtimeslots=scheduleUntilRodriguez(&readyjobs,&(running[i]),&(advances[i]),i,next_t,next_t+timeout,advances[i]+running[i]);
            timeslots[i].insert(timeslots[i].end(), newtimeslots.begin(), newtimeslots.end());
            }
        }
        next_t=next_t+timeout;
        int sc=findSlowCore(advances,running);
        int min_prog=advances[sc];
        normalizeQueue(&readyjobs,min_prog);
        normalizeProgresses(advances,min_prog);
        while(pos<jobnum && jobs[pos].release<=next_t)
        {
        releaseJobWang(&readyjobs,advances,running,jobs[pos],tasks);
        // cout<<"readyjobs at time "<<next_t<<" are: "<<endl;
        // for(int i=0;i<readyjobs.size();i++){
        //     printJob(&(readyjobs.at(i)));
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
    int timeout=10;
    if(argc>=6){
        timeout=atoi(argv[5]);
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

    // printf("\n*********************Scheduling*********************\n");
    printf("\n*********************AMIN*********************\n");
    vector <Timeslot> *timeslotsAmin=schedulerAmin(jobs,tasks,apisRM,schedulejobnum,timeout,false);
    printTimeSlotsInFile(timeslotsAmin,path+"AminTimeline");
    delete [] timeslotsAmin;

    // vector <Timeslot> *timeslotsAminNoCom=schedulerAminIdleCom(jobs,tasks,apisRM,schedulejobnum,false,false);
    // printTimeSlotsInFile(timeslotsAminNoCom,path+"AminNoComTimeline");
    
    // vector <Timeslot> *timeslotsAminIdleCom=schedulerAminIdleCom(jobs,tasks,apisRM,schedulejobnum,true,false);
    // printTimeSlotsInFile(timeslotsAminIdleCom,path+"AminIdleComTimeline");

    printf("\n*********************Rodriguez*********************\n");
    vector <Timeslot> *timeslotsRodriguez=schedulerRodriguez(jobs,tasks,schedulejobnum,timeout);
    printTimeSlotsInFile(timeslotsRodriguez,path+"RodriguezTimeline");
    delete [] timeslotsRodriguez;

    printf("\n*********************Wang*********************\n");
    vector <Timeslot> *timeslotsWang=schedulerWang(jobs,schedulejobnum,tasks,timeout);
    printTimeSlotsInFile(timeslotsWang,path+"WangTimeline");
    delete [] timeslotsWang;

    printf("\n*********************DelayWCET*********************\n");
    vector <Timeslot> *timeslotsDelayWCET=schedulerDelayWCET(jobs,tasks,schedulejobnum);
    printTimeSlotsInFile(timeslotsDelayWCET,path+"DelayWCETTimeline");
    delete [] timeslotsDelayWCET;

    printf("\n*********************WCRT*********************\n");
    vector <Timeslot> *timeslotsWorstCaseResponeTime=schedulerWorstCaseResponeTime(jobs,schedulejobnum);
    printTimeSlotsInFile(timeslotsWorstCaseResponeTime,path+"WCRTTimeline");
    delete [] timeslotsWorstCaseResponeTime;
    

    // printf("\n*********************Printing timelines*********************\n");
    // for(int i=0;i<corenum;i++){
    //     cout<<"core "<<i<<":\n";
    //     printTimeSlots(timeslotsAmin[i]);
    // }
    // Job *jobsEDF=copyJobs(jobs);
    makeEDFPriorities(jobs);
    // printJobs(jobs,jobnum);
    // cout<<"---------------------------------------------------------------"<<endl;
    // printJobs(jobsEDF,jobnum);
    printf("\n*********************AMINEDF*********************\n");
    vector <Timeslot> *timeslotsAminEDF=schedulerAmin(jobs,tasks,apisEDF,schedulejobnum,timeout,true);
    printTimeSlotsInFile(timeslotsAminEDF,path+"AminEDFTimeline");

    // vector <Timeslot> *timeslotsAminNoComEDF=schedulerAminIdleCom(jobsEDF,tasks,apisEDF,schedulejobnum,false,true);
    // printTimeSlotsInFile(timeslotsAminNoComEDF,path+"AminNoComEDFTimeline");

    // vector <Timeslot> *timeslotsAminIdleComEDF=schedulerAminIdleCom(jobsEDF,tasks,apisEDF,schedulejobnum,true,true);
    // printTimeSlotsInFile(timeslotsAminIdleComEDF,path+"AminIdleComEDFTimeline");
    
    printf("\n*********************RodriguezEDF*********************\n");
    vector <Timeslot> *timeslotsRodriguezEDF=schedulerRodriguez(jobs,tasks,schedulejobnum,timeout);
    printTimeSlotsInFile(timeslotsRodriguezEDF,path+"RodriguezEDFTimeline");

    printf("\n*********************WangEDF*********************\n");
    vector <Timeslot> *timeslotsWangEDF=schedulerWang(jobs,schedulejobnum,tasks,timeout);
    printTimeSlotsInFile(timeslotsWangEDF,path+"WangEDFTimeline");

    printf("\n*********************DelayWCETEDF*********************\n");
    vector <Timeslot> *timeslotsDelayWCETEDF=schedulerDelayWCET(jobs,tasks,schedulejobnum);
    printTimeSlotsInFile(timeslotsDelayWCETEDF,path+"DelayWCETEDFTimeline");

    printf("\n*********************WCRTEDF*********************\n");
    vector <Timeslot> *timeslotsWorstCaseResponeTimeEDF=schedulerWorstCaseResponeTime(jobs,schedulejobnum);
    printTimeSlotsInFile(timeslotsWorstCaseResponeTimeEDF,path+"WCRTEDFTimeline");

    #if CALCULATE_OVERHEAD == 1
        printSchedulingOverheadsInFile(&ScheduleO,path+"overhead");
    #endif
    
    return 0;
}
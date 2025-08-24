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
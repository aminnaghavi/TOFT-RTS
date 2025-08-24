#include "WorstCase.h"
#include "Rodrigues.h"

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

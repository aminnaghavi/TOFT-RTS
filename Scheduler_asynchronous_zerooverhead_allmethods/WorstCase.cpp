#include "WorstCase.h"
#include "Rodrigues.h"

void releaseJobWorstCase(vector<ChunkData> *readychunks,int advance,bool running,Job *job){

    int insersion_point=advance+int(running);
    while(insersion_point<(*readychunks).size()){
        if((*readychunks).at(insersion_point).job->priority>job->priority)
            break;
        insersion_point++;
    }

    //Making WCET
    for(int cid=0;cid< job->chunksnum;cid++){
        job->chunksdata->at(cid).aets[0]=job->chunksdata->at(cid).wcet;
    }

    (*readychunks).insert((*readychunks).begin()+insersion_point, job->chunksdata->begin(), job->chunksdata->end());

}

vector<Timeslot>* schedulerWorstCaseResponeTime(Job *jobs,Task *tasks, int schedulejobnum){
    vector<Timeslot> *timeslots=new vector<Timeslot>[corenum];
    vector<Timeslot> newtimeslots;
    long infinit=numeric_limits<long>::max();
    int pos=0;
    vector<ChunkData> readychunks;
    int advance=0;
    bool running=false;

    long t=0;
    long next_t;
    while(pos<=schedulejobnum){
        if(pos>=schedulejobnum)
            next_t=infinit;
        else
            next_t=jobs[pos].release;
        if(readychunks.size()>advance){
            newtimeslots=scheduleUntilRodriguez(&readychunks,&running,&advance,0,t,next_t,jobnum);
            // cout<<endl<<"advance after: "<<advance<<endl;
            for (int i=0;i<corenum;i++)
                timeslots[i].insert(timeslots[i].end(), newtimeslots.begin(), newtimeslots.end());
        }

        if(pos>=schedulejobnum)
            break;

        //Normalize
        readychunks.erase(readychunks.begin(),readychunks.begin()+advance);
        advance=0;

        while(pos<schedulejobnum && jobs[pos].release<=next_t)
        {
        releaseJobWorstCase(&readychunks,advance,running,jobs[pos].copy());
        pos++;
        }
        t=next_t;
    }
    return timeslots;
}

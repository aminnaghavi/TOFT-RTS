#include "common.h"
#include "Data.h"
#include "LPI.h"
#include "LPIAttack.h"
#include "LPINoCom.h"
#include "LPIPeriodicCom.h"
#include "LPIAsync.h"
#include "LPIIdleCom.h"
#include "Rodrigues.h"
#include "Wang.h"
#include "DelayWCET.h"
#include "WorstCase.h"
#include <cstdlib>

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
    string path="";
    if(argc>=3){
        path = std::string(argv[2]);
    }
    if(path==""){
        const int dir_err = system("mkdir -p DATA");
        path="DATA/";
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
    // printf("\n*********************LPI*********************\n");
    vector <Timeslot> *timeslotsLPI=schedulerLPI(jobs,tasks,apisRM,schedulejobnum,false);
    printTimeSlotsInFile(timeslotsLPI,path+"LPITimeline");
    timeslotsLPI->clear();

    // printf("\n*********************LPIAttack*********************\n");
    vector <Timeslot> *timeslotsLPIAttack=schedulerLPIAttack(jobs,tasks,apisRM,schedulejobnum,false);
    printTimeSlotsInFile(timeslotsLPIAttack,path+"LPIAttackTimeline");
    timeslotsLPIAttack->clear();

    // printf("\n*********************LPINoCom*********************\n");
    vector <Timeslot> *timeslotsLPINoCom=schedulerLPINoCom(jobs,tasks,apisRM,schedulejobnum,false);
    printTimeSlotsInFile(timeslotsLPINoCom,path+"LPINoComTimeline");
    timeslotsLPINoCom->clear();

    // printf("\n*********************LPIPeriodicCom*********************\n");
    int timeout=1000;
    int periodcom=100000;
    vector <Timeslot> *timeslotsLPIPeriodicCom=schedulerLPIPeriodicCom(jobs,tasks,apisRM,schedulejobnum,timeout,periodcom,false);
    printTimeSlotsInFile(timeslotsLPIPeriodicCom,path+"LPIPeriodicComTimeline");
    timeslotsLPIPeriodicCom->clear();

    
    // printf("\n*********************LPIAsyncCom*********************\n");
    vector <Timeslot> *timeslotsLPIAsyncCom=schedulerLPIAsyncCom(jobs,tasks,apisRM,schedulejobnum,timeout,false);
    printTimeSlotsInFile(timeslotsLPIAsyncCom,path+"LPIAsyncComTimeline");
    timeslotsLPIAsyncCom->clear();


    // long minint_com=10000;
    // vector <Timeslot> *timeslotsLPIMinIntCom=schedulerLPIMinIntCom(jobs,tasks,apisRM,schedulejobnum,minint_com,false);
    // printTimeSlotsInFile(timeslotsLPIMinIntCom,path+"LPIMinIntComTimeline");
    
    
    vector <Timeslot> *timeslotsLPIIdleCom=schedulerLPIIdleCom(jobs,tasks,apisRM,schedulejobnum,false);
    printTimeSlotsInFile(timeslotsLPIIdleCom,path+"LPIIdleComTimeline");
    timeslotsLPIIdleCom->clear();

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
    // //     printTimeSlots(timeslotsLPI[i]);
    // // }
    Job *jobsEDF=copyJobs(jobs);
    makeEDFPriorities(jobsEDF);
    // // printJobs(jobs,jobnum);
    // // cout<<"---------------------------------------------------------------"<<endl;
    // // printJobs(jobsEDF,jobnum);
    // printf("\n*********************LPIEDF*********************\n");
    vector <Timeslot> *timeslotsLPIEDF=schedulerLPI(jobsEDF,tasks,apisEDF,schedulejobnum,true);
    printTimeSlotsInFile(timeslotsLPIEDF,path+"LPIEDFTimeline");
    timeslotsLPIEDF->clear();

    // printf("\n*********************LPIAttackEDF*********************\n");
    vector <Timeslot> *timeslotsLPIAttackEDF=schedulerLPIAttack(jobsEDF,tasks,apisEDF,schedulejobnum,true);
    printTimeSlotsInFile(timeslotsLPIAttackEDF,path+"LPIAttackEDFTimeline");
    timeslotsLPIAttackEDF->clear();
    
    // printf("\n*********************LPINoComEDF*********************\n");
    vector <Timeslot> *timeslotsLPINoComEDF=schedulerLPINoCom(jobsEDF,tasks,apisEDF,schedulejobnum,true);
    printTimeSlotsInFile(timeslotsLPINoComEDF,path+"LPINoComEDFTimeline");
    timeslotsLPINoCom->clear();

    // printf("\n*********************LPIPeriodicComEDF*********************\n");
    vector <Timeslot> *timeslotsLPIPeriodicComEDF=schedulerLPIPeriodicCom(jobsEDF,tasks,apisEDF,schedulejobnum,timeout,periodcom,true);
    printTimeSlotsInFile(timeslotsLPIPeriodicComEDF,path+"LPIPeriodicComEDFTimeline");
    timeslotsLPIPeriodicComEDF->clear();

    // printf("\n*********************LPIAsyncComEDF*********************\n");
    vector <Timeslot> *timeslotsLPIAsyncComEDF=schedulerLPIAsyncCom(jobsEDF,tasks,apisEDF,schedulejobnum,timeout,true);
    printTimeSlotsInFile(timeslotsLPIAsyncComEDF,path+"LPIAsyncComEDFTimeline");
    timeslotsLPIAsyncComEDF->clear();

    // vector <Timeslot> *timeslotsLPIMinIntComEDF=schedulerLPIMinIntCom(jobsEDF,tasks,apisEDF,schedulejobnum,minint_com,true);
    // printTimeSlotsInFile(timeslotsLPIMinIntComEDF,path+"LPIMinIntComEDFTimeline");

    vector <Timeslot> *timeslotsLPIIdleComEDF=schedulerLPIIdleCom(jobsEDF,tasks,apisEDF,schedulejobnum,true);
    printTimeSlotsInFile(timeslotsLPIIdleComEDF,path+"LPIIdleComEDFTimeline");
    timeslotsLPIIdleComEDF->clear();
    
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
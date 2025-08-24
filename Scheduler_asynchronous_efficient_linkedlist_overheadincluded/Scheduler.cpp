#include "common.h"
#include "Data.h"
#include "LPI.h"
#include "LPINoCom.h"
#include "LPIAsync.h"
#include <cstdlib>

void second_main(int schedulejobnum,string path,string fnt, string fnj, string fnos,string fnoa, int timeout){
int *apisRM,*apisEDF;
    // printf("\n********************Tasks********************\n");
    Task *tasks;
    Job *jobs;
    tasks=getTasksFromCSV(fnt,&apisRM,&apisEDF);
    // printf("\n*********************Jobs*********************\n");
    jobs=getJobsFromCSV(fnj,tasks);
    if (schedulejobnum==0)
        schedulejobnum=jobnum;

    int *schedulingoverhead=getOverheadFromCSV(fnos,tasknum);
    int *agreementoverhead=getOverheadFromCSV(fnoa,tasknum);
    for(int i=0;i<tasknum;i++)
    {
        schedulingoverhead[i]=0;
        agreementoverhead[i]=0;
    }
    
    // printf("\n*********************Jobs Created*********************\n");
    // printf("\n*********************Scheduling*********************\n");
    // printf("\n*********************LPI*********************\n");
    // vector <Timeslot> *timeslotsLPI=schedulerLPI(jobs,tasks,apisRM,schedulejobnum,false);
    // printTimeSlotsInFile(timeslotsLPI,path+"LPITimeline");
    // delete [] timeslotsLPI;

    // printf("\n*********************LPIBlocking*********************\n");
    // vector <Timeslot> *timeslotsLPIBlocking=schedulerLPIBlocking(jobs,tasks,apisRM,schedulejobnum,timeout,false);
    // printTimeSlotsInFile(timeslotsLPIBlocking,path+"LPIBlockingTimeline");
    // delete [] timeslotsLPIBlocking;

    // printf("\n*********************LPIAttack*********************\n");
    // vector <Timeslot> *timeslotsLPIAttack=schedulerLPIAttack(jobs,tasks,apisRM,schedulejobnum,false);
    // printTimeSlotsInFile(timeslotsLPIAttack,path+"LPIAttackTimeline");
    // delete [] timeslotsLPIAttack;

    // printf("\n*********************LPINoCom*********************\n");
    // vector <Timeslot> *timeslotsLPINoCom=schedulerLPINoCom(jobs,tasks,apisRM,schedulejobnum,false);
    // printTimeSlotsInFile(timeslotsLPINoCom,path+"LPINoComTimeline");
    // delete [] timeslotsLPINoCom;

    // printf("\n*********************LPIPeriodicCom*********************\n");
    // int periodcom=100000;
    // vector <Timeslot> *timeslotsLPIPeriodicCom=schedulerLPIPeriodicCom(jobs,tasks,apisRM,schedulejobnum,timeout,periodcom,false);
    // printTimeSlotsInFile(timeslotsLPIPeriodicCom,path+"LPIPeriodicComTimeline");
    // delete [] timeslotsLPIPeriodicCom;
    printf("\n*********************LPIAsyncCom*********************\n");
    #if CALCULATE_OVERHEAD == 1
    vector<Overhead> schedulingO;
    vector<Overhead> agreementO;
    #endif
    #if CALCULATE_OVERHEAD == 1
    vector <Timeslot> *timeslotsLPIAsyncCom=schedulerLPIAsyncCom(jobs,tasks,apisRM,schedulejobnum,timeout,false,schedulingoverhead,agreementoverhead,&schedulingO,&agreementO);
    #endif
    #if CALCULATE_OVERHEAD == 0
    vector <Timeslot> *timeslotsLPIAsyncCom=schedulerLPIAsyncCom(jobs,tasks,apisRM,schedulejobnum,timeout,false)
    #endif
    #if Print_Timeline == 1
    printTimeSlotsInFile(timeslotsLPIAsyncCom,path+"LPIAsyncComTimeline");
    #endif
    delete [] timeslotsLPIAsyncCom;
    #if CALCULATE_OVERHEAD == 1
    printOverheadsInFile(&schedulingO, path+"LPISchedulingO",false);
    printOverheadsInFile(&agreementO,path+"LPIAgreementO",false);
    #endif
    // long minint_com=10000;
    // vector <Timeslot> *timeslotsLPIMinIntCom=schedulerLPIMinIntCom(jobs,tasks,apisRM,schedulejobnum,minint_com,false);
    // printTimeSlotsInFile(timeslotsLPIMinIntCom,path+"LPIMinIntComTimeline");
    
    // printf("\n*********************LPIIdleCom*********************\n");
    // vector <Timeslot> *timeslotsLPIIdleCom=schedulerLPIIdleCom(jobs,tasks,apisRM,schedulejobnum,false);
    // printTimeSlotsInFile(timeslotsLPIIdleCom,path+"LPIIdleComTimeline");
    // delete [] timeslotsLPIIdleCom;

    // printf("\n*********************Rodriguez*********************\n");
    // vector <Timeslot> *timeslotsRodriguez=schedulerRodriguez(jobs,tasks,schedulejobnum,timeout);
    // printTimeSlotsInFile(timeslotsRodriguez,path+"RodriguezTimeline");
    // delete [] timeslotsRodriguez;

    // printf("\n*********************Wang*********************\n");
    // vector <Timeslot> *timeslotsWang=schedulerWang(jobs,tasks,schedulejobnum,timeout);
    // printTimeSlotsInFile(timeslotsWang,path+"WangTimeline");
    // delete [] timeslotsWang;

    // printf("\n*********************DelayWCET*********************\n");
    // vector <Timeslot> *timeslotsDelayWCET=schedulerDelayWCET(jobs,tasks,schedulejobnum);
    // printTimeSlotsInFile(timeslotsDelayWCET,path+"DelayWCETTimeline");
    // delete [] timeslotsDelayWCET;

    // printf("\n*********************WCRT*********************\n");
    // vector <Timeslot> *timeslotsWorstCaseResponeTime=schedulerWorstCaseResponeTime(jobs,tasks,schedulejobnum);
    // printTimeSlotsInFile(timeslotsWorstCaseResponeTime,path+"WCRTTimeline");
    // delete [] timeslotsWorstCaseResponeTime;

    // // // printf("\n*********************Printing timelines*********************\n");
    // // // for(int i=0;i<corenum;i++){
    // // //     cout<<"core "<<i<<":\n";
    // // //     printTimeSlots(timeslotsLPI[i]);
    // // // }
    makeEDFPriorities(jobs);
    // // // printJobs(jobs,jobnum);
    // // // cout<<"---------------------------------------------------------------"<<endl;
    // // // printJobs(jobs,jobnum);
    // printf("\n*********************LPIEDF*********************\n");
    // vector <Timeslot> *timeslotsLPIEDF=schedulerLPI(jobs,tasks,apisEDF,schedulejobnum,true);
    // printTimeSlotsInFile(timeslotsLPIEDF,path+"LPIEDFTimeline");
    // delete [] timeslotsLPIEDF;

    // // printf("\n*********************LPIBlockingEDF*********************\n");
    // // vector <Timeslot> *timeslotsLPIBlockingEDF=schedulerLPIBlocking(jobs,tasks,apisRM,schedulejobnum,timeout,false);
    // // printTimeSlotsInFile(timeslotsLPIBlockingEDF,path+"LPIBlockingEDFTimeline");
    // // delete [] timeslotsLPIBlockingEDF;

    // // printf("\n*********************LPIAttackEDF*********************\n");
    // // vector <Timeslot> *timeslotsLPIAttackEDF=schedulerLPIAttack(jobs,tasks,apisEDF,schedulejobnum,true);
    // // printTimeSlotsInFile(timeslotsLPIAttackEDF,path+"LPIAttackEDFTimeline");
    // // delete [] timeslotsLPIAttackEDF;

    // printf("\n*********************LPINoComEDF*********************\n");
    // vector <Timeslot> *timeslotsLPINoComEDF=schedulerLPINoCom(jobs,tasks,apisEDF,schedulejobnum,true);
    // printTimeSlotsInFile(timeslotsLPINoComEDF,path+"LPINoComEDFTimeline");
    // delete [] timeslotsLPINoComEDF;

    // printf("\n*********************LPIPeriodicComEDF*********************\n");
    // vector <Timeslot> *timeslotsLPIPeriodicComEDF=schedulerLPIPeriodicCom(jobs,tasks,apisEDF,schedulejobnum,timeout,periodcom,true);
    // printTimeSlotsInFile(timeslotsLPIPeriodicComEDF,path+"LPIPeriodicComEDFTimeline");
    // delete [] timeslotsLPIPeriodicComEDF;

    printf("\n*********************LPIAsyncComEDF*********************\n");
    #if CALCULATE_OVERHEAD == 1
    // vector<Overhead> schedulingEDFO;
    // vector<Overhead> agreementEDFO;
    vector <Timeslot> *timeslotsLPIAsyncComEDF=schedulerLPIAsyncCom(jobs,tasks,apisEDF,schedulejobnum,timeout,true,schedulingoverhead,agreementoverhead,&schedulingO,&agreementO);
    #endif
    #if CALCULATE_OVERHEAD == 0
    vector <Timeslot> *timeslotsLPIAsyncComEDF=schedulerLPIAsyncCom(jobs,tasks,apisEDF,schedulejobnum,timeout,true);
    #endif
    #if Print_Timeline == 1
    printTimeSlotsInFile(timeslotsLPIAsyncComEDF,path+"LPIAsyncComEDFTimeline");
    #endif
    delete [] timeslotsLPIAsyncComEDF;
    // #if CALCULATE_OVERHEAD == 1
    // printOverheadsInFile(&schedulingEDFO, path+"LPIEDFSchedulingO",false);
    // printOverheadsInFile(&agreementEDFO,path+"LPIEDFAgreementO",false);
    // #endif
    // // vector <Timeslot> *timeslotsLPIMinIntComEDF=schedulerLPIMinIntCom(jobs,tasks,apisEDF,schedulejobnum,minint_com,true);
    // // printTimeSlotsInFile(timeslotsLPIMinIntComEDF,path+"LPIMinIntComEDFTimeline");

    // printf("\n*********************LPIIdleComEDF*********************\n");
    // vector <Timeslot> *timeslotsLPIIdleComEDF=schedulerLPIIdleCom(jobs,tasks,apisEDF,schedulejobnum,true);
    // printTimeSlotsInFile(timeslotsLPIIdleComEDF,path+"LPIIdleComEDFTimeline");
    // delete [] timeslotsLPIIdleComEDF;
    
    // printf("\n*********************RodriguezEDF*********************\n");
    // vector <Timeslot> *timeslotsRodriguezEDF=schedulerRodriguez(jobs,tasks,schedulejobnum,timeout);
    // printTimeSlotsInFile(timeslotsRodriguezEDF,path+"RodriguezEDFTimeline");
    // delete [] timeslotsRodriguezEDF;

    // printf("\n*********************WangEDF*********************\n");
    // vector <Timeslot> *timeslotsWangEDF=schedulerWang(jobs,tasks,schedulejobnum,timeout);
    // printTimeSlotsInFile(timeslotsWangEDF,path+"WangEDFTimeline");
    // delete [] timeslotsWangEDF;

    // printf("\n*********************DelayWCETEDF*********************\n");
    // vector <Timeslot> *timeslotsDelayWCETEDF=schedulerDelayWCET(jobs,tasks,schedulejobnum);
    // printTimeSlotsInFile(timeslotsDelayWCETEDF,path+"DelayWCETEDFTimeline");
    // delete [] timeslotsDelayWCETEDF;

    // printf("\n*********************WCRTEDF*********************\n");
    // vector <Timeslot> *timeslotsWorstCaseResponeTimeEDF=schedulerWorstCaseResponeTime(jobs,tasks,schedulejobnum);
    // printTimeSlotsInFile(timeslotsWorstCaseResponeTimeEDF,path+"WCRTEDFTimeline");
    // delete [] timeslotsWorstCaseResponeTimeEDF;

    // #if CALCULATE_OVERHEAD == 1
    //     printSchedulingOverheadsInFile(&ScheduleO,path+"overhead");
    // #endif
    cout<<"successfully Executed"<<endl;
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
    int timeout=10;
    if(argc>=6){
        timeout = atoi(argv[5]);
    }

    string fnos="schedulingoverhead.csv";
    string fnoa="agreementoverhead.csv";
    
    // int schedulingoverhead=10, agreementoverhead=20;

    thread R;

    R=thread(second_main,schedulejobnum,path,fnt,fnj,fnos,fnoa,timeout);
    cpu_set_t cpuset;
    CPU_ZERO(&cpuset);
    CPU_SET(1, &cpuset);
    int rc = pthread_setaffinity_np(R.native_handle(),sizeof(cpu_set_t), &cpuset);    
    if (rc != 0) {
        std::cerr << "Error calling pthread_setaffinity_np: " << rc << "\n";
    }
    R.join();
    // second_main(schedulejobnum,path,fnt,fnj);
    return 0;

}
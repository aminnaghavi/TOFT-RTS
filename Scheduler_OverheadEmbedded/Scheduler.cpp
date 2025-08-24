#include "common.h"
#include "Data.h"
#include "LPI.h"
#include "LPINoCom.h"
#include "LPIAsync.h"
#include "Rodrigues.h"
#include "Wang.h"
#include "DelayWCET.h"
#include "WorstCase.h"
#include "RodriguesNP.h"
#include "WangNP.h"

#include <cstdlib>

void second_main(int schedulejobnum,string path,string fnt, string fnj, int timeout=0, string LPIfnos="",string LPIfnoa="",string DWCETfnos="",string DWCETfnoa=""){
    int *apisRM,*apisEDF;
    // printf("\n********************Tasks********************\n");
    Task *tasks;
    Job *jobs;
    tasks=getTasksFromCSV(fnt,&apisRM,&apisEDF);
    // printf("\n*********************Jobs*********************\n");
    jobs=getJobsFromCSV(fnj,tasks);
    if (schedulejobnum==0)
        schedulejobnum=jobnum;
    #if CALCULATE_OVERHEAD==0
    int *LPIschedulingoverhead=getOverheadFromCSV(LPIfnos,tasknum+1);
    int *LPIagreementoverhead=getOverheadFromCSV(LPIfnoa,tasknum+1);
    #endif
    #if CALCULATE_OVERHEAD==0
    int DWCETschedulingoverhead=getOverheadFromCSV(DWCETfnos,tasknum+1)[0];
    int *DWCETagreementoverhead=getOverheadFromCSV(DWCETfnoa,tasknum+1);
    #endif


    int *schedulingoverhead0=new int[tasknum+1];
    int *agreementoverhead0=new int[tasknum+1];
    for(int i=0;i<tasknum+1;i++)
    {
        schedulingoverhead0[i]=0;
        agreementoverhead0[i]=0;
    }
    
    // printf("\n*********************Jobs Created*********************\n");
    // printf("\n*********************Scheduling*********************\n");
    // printf("\n*********************LPINoCom*********************\n");
    // vector <Timeslot> *timeslotsLPINoCom=schedulerLPINoCom(jobs,tasks,apisRM,schedulejobnum,false);
    // printTimeSlotsInFile(timeslotsLPINoCom,path+"LPINoComTimeline");
    // delete [] timeslotsLPINoCom;

    #if LPI_ENABLED==1
    printf("\n*********************LPIAsyncCom*********************\n");
    #if CALCULATE_OVERHEAD == 1
    vector<Overhead> schedulingLPIO;
    vector<Overhead> agreementLPIO;
    std::this_thread::sleep_for(std::chrono::seconds(2));
    vector <Timeslot> *timeslotsLPIAsyncCom=schedulerLPIAsyncCom(jobs,tasks,apisRM,schedulejobnum,timeout,false,schedulingoverhead0,agreementoverhead0,&schedulingLPIO,&agreementLPIO);
    #endif
    #if CALCULATE_OVERHEAD == 0
    vector <Timeslot> *timeslotsLPIAsyncCom=schedulerLPIAsyncCom(jobs,tasks,apisRM,schedulejobnum,timeout,false,LPIschedulingoverhead,LPIagreementoverhead);
    #endif
    #if Print_Timeline == 1
    printTimeSlotsInFile(timeslotsLPIAsyncCom,path+"LPIAsyncComTimeline");
    #endif
    delete [] timeslotsLPIAsyncCom;
    #if CALCULATE_OVERHEAD == 1
    printOverheadsInFile(&schedulingLPIO, path+"LPISchedulingO",false);
    printOverheadsInFile(&agreementLPIO,path+"LPIAgreementO",false);
    #endif
    #endif
    
    #if CALCULATE_OVERHEAD == 0
    #if LPIZERO_ENABLED==1
    printf("\n*********************LPIZeroAsyncCom*********************\n");

    vector <Timeslot> *timeslotsLPIZeroAsyncCom=schedulerLPIAsyncCom(jobs,tasks,apisRM,schedulejobnum,timeout,false,schedulingoverhead0,agreementoverhead0);
    printTimeSlotsInFile(timeslotsLPIZeroAsyncCom,path+"LPIZeroAsyncComTimeline");
    delete [] timeslotsLPIZeroAsyncCom;
    #endif

    #if RODRIGUEZ_ENABLED==1
    printf("\n*********************Rodriguez*********************\n");
    vector <Timeslot> *timeslotsRodriguez=schedulerRodriguez(jobs,tasks,schedulejobnum,timeout);
    printTimeSlotsInFile(timeslotsRodriguez,path+"RodriguezTimeline");
    delete [] timeslotsRodriguez;
    #endif

    #if RODRIGUEZNP_ENABLED==1
    printf("\n*********************RodriguezNP*********************\n");
    vector <Timeslot> *timeslotsRodriguezNP=schedulerRodriguezNP(jobs, tasks, schedulejobnum);
    printTimeSlotsInFile(timeslotsRodriguezNP,path+"RodriguezNPTimeline");
    delete [] timeslotsRodriguezNP;
    #endif

    #if WANG_ENABLED==1
    printf("\n*********************Wang*********************\n");
    vector <Timeslot> *timeslotsWang=schedulerWang(jobs,tasks,schedulejobnum,timeout);
    printTimeSlotsInFile(timeslotsWang,path+"WangTimeline");
    delete [] timeslotsWang;
    #endif

    #if WANGNP_ENABLED==1
    printf("\n*********************WangNP*********************\n");
    vector <Timeslot> *timeslotsWangNP=schedulerWangNP(jobs, tasks, schedulejobnum);
    printTimeSlotsInFile(timeslotsWangNP,path+"WangNPTimeline");
    delete [] timeslotsWangNP;
    #endif

    #endif

    #if DELAYWCET_ENABLED==1
    printf("\n*********************DelayWCET*********************\n");
    #if CALCULATE_OVERHEAD == 1
    vector<Overhead> schedulingDWCETO;
    vector<Overhead> agreementDWCETO;
    std::this_thread::sleep_for(std::chrono::seconds(2));
    vector <Timeslot> *timeslotsDelayWCET=schedulerDelayWCET(jobs,tasks,schedulejobnum,0,agreementoverhead0,&schedulingDWCETO,&agreementDWCETO);
    #endif
    #if CALCULATE_OVERHEAD == 0
    vector <Timeslot> *timeslotsDelayWCET=schedulerDelayWCET(jobs,tasks,schedulejobnum,DWCETschedulingoverhead,DWCETagreementoverhead);
    #endif
    #if Print_Timeline == 1
    printTimeSlotsInFile(timeslotsDelayWCET,path+"DelayWCETTimeline");
    delete [] timeslotsDelayWCET;
    #endif
    #if CALCULATE_OVERHEAD == 1
        printOverheadsInFile(&schedulingDWCETO, path+"DWCETSchedulingO",false);
        printOverheadsInFile(&agreementDWCETO,path+"DWCETAgreementO",false);
    #endif
    #endif

    #if CALCULATE_OVERHEAD == 0

    #if WCRT_ENABLED==1
    printf("\n*********************WCRT*********************\n");
    vector <Timeslot> *timeslotsWorstCaseResponeTime=schedulerWorstCaseResponeTime(jobs,tasks,schedulejobnum);
    printTimeSlotsInFile(timeslotsWorstCaseResponeTime,path+"WCRTTimeline");
    delete [] timeslotsWorstCaseResponeTime;
    #endif

    #endif
    // // // printf("\n*********************Printing timelines*********************\n");
    // // // for(int i=0;i<corenum;i++){
    // // //     cout<<"core "<<i<<":\n";
    // // //     printTimeSlots(timeslotsLPI[i]);
    // // // }

    #if EDF_ENABLED==1
    makeEDFPriorities(jobs);



    // // // printJobs(jobs,jobnum);
    // // // cout<<"---------------------------------------------------------------"<<endl;
    // // // printJobs(jobs,jobnum);

    // printf("\n*********************LPINoComEDF*********************\n");
    // vector <Timeslot> *timeslotsLPINoComEDF=schedulerLPINoCom(jobs,tasks,apisEDF,schedulejobnum,true);
    // printTimeSlotsInFile(timeslotsLPINoComEDF,path+"LPINoComEDFTimeline");
    // delete [] timeslotsLPINoComEDF;

    #if LPI_ENABLED==1
    printf("\n*********************LPIAsyncComEDF*********************\n");
    #if CALCULATE_OVERHEAD == 1
    vector<Overhead> schedulingEDFO;
    vector<Overhead> agreementEDFO;
    std::this_thread::sleep_for(std::chrono::seconds(2));
    vector <Timeslot> *timeslotsLPIAsyncComEDF=schedulerLPIAsyncCom(jobs,tasks,apisEDF,schedulejobnum,timeout,true,schedulingoverhead,agreementoverhead,&schedulingEDFO,&agreementEDFO);
    #endif
    #if CALCULATE_OVERHEAD == 0
    vector <Timeslot> *timeslotsLPIAsyncComEDF=schedulerLPIAsyncCom(jobs,tasks,apisEDF,schedulejobnum,timeout,true,LPIschedulingoverhead,LPIagreementoverhead);
    #endif
    #if Print_Timeline == 1
    printTimeSlotsInFile(timeslotsLPIAsyncComEDF,path+"LPIAsyncComEDFTimeline");
    #endif
    delete [] timeslotsLPIAsyncComEDF;
    #if CALCULATE_OVERHEAD == 0
    #if CALCULATE_OVERHEAD == 1
    printOverheadsInFile(&schedulingEDFO, path+"LPIEDFSchedulingO",false);
    printOverheadsInFile(&agreementEDFO,path+"LPIEDFAgreementO",false);
    #endif
    #endif

    #if LPIZERO_ENABLED==1
    printf("\n*********************LPIZeroAsyncComEDF*********************\n");

    vector <Timeslot> *timeslotsLPIZeroAsyncComEDF=schedulerLPIAsyncCom(jobs,tasks,apisEDF,schedulejobnum,timeout,true,schedulingoverhead0,agreementoverhead0);
    printTimeSlotsInFile(timeslotsLPIZeroAsyncComEDF,path+"LPIZeroAsyncComEDFTimeline");
    delete [] timeslotsLPIZeroAsyncComEDF;
    #endif
    
    #if RODRIGUEZ_ENABLED==1
    printf("\n*********************RodriguezEDF*********************\n");
    vector <Timeslot> *timeslotsRodriguezEDF=schedulerRodriguez(jobs,tasks,schedulejobnum,timeout);
    printTimeSlotsInFile(timeslotsRodriguezEDF,path+"RodriguezEDFTimeline");
    delete [] timeslotsRodriguezEDF;
    #endif

    #if RODRIGUEZNP_ENABLED==1
    printf("\n*********************RodriguezNPEDF*********************\n");
    vector <Timeslot> *timeslotsRodriguezNPEDF=schedulerRodriguezNP(jobs, tasks, schedulejobnum);
    printTimeSlotsInFile(timeslotsRodriguezNPEDF,path+"RodriguezNPEDFTimeline");
    delete [] timeslotsRodriguezNPEDF;
    #endif

    #if WANG_ENABLED==1
    printf("\n*********************WangEDF*********************\n");
    vector <Timeslot> *timeslotsWangEDF=schedulerWang(jobs,tasks,schedulejobnum,timeout);
    printTimeSlotsInFile(timeslotsWangEDF,path+"WangEDFTimeline");
    delete [] timeslotsWangEDF;
    #endif

    #if WANGNP_ENABLED==1
    printf("\n*********************WangNPEDF*********************\n");
    vector <Timeslot> *timeslotsWangNPEDF=schedulerWangNP(jobs, tasks, schedulejobnum);
    printTimeSlotsInFile(timeslotsWangNPEDF,path+"WangNPEDFTimeline");
    delete [] timeslotsWangNPEDF;
    #endif

    #endif

    #if DELAYWCET_ENABLED==1
    printf("\n*********************DelayWCETEDF*********************\n");
    
    #if CALCULATE_OVERHEAD == 1
    vector<Overhead> schedulingDWCETO;
    vector<Overhead> agreementDWCETO;
    std::this_thread::sleep_for(std::chrono::seconds(2));
    vector <Timeslot> *timeslotsDelayWCETEDF=schedulerDelayWCET(jobs,tasks,schedulejobnum,0,agreementoverhead0,schedulingDWCETO,agreementDWCETO);
    #endif
    #if CALCULATE_OVERHEAD == 0
    vector <Timeslot> *timeslotsDelayWCETEDF=schedulerDelayWCET(jobs,tasks,schedulejobnum,DWCETschedulingoverhead,DWCETagreementoverhead);
    printTimeSlotsInFile(timeslotsDelayWCETEDF,path+"DelayWCETEDFTimeline");
    delete [] timeslotsDelayWCETEDF;
    #endif
    #endif

    #if WCRT_ENABLED==1
    printf("\n*********************WCRTEDF*********************\n");
    vector <Timeslot> *timeslotsWorstCaseResponeTimeEDF=schedulerWorstCaseResponeTime(jobs,tasks,schedulejobnum);
    printTimeSlotsInFile(timeslotsWorstCaseResponeTimeEDF,path+"WCRTEDFTimeline");
    delete [] timeslotsWorstCaseResponeTimeEDF;
    #endif
    
    // #if CALCULATE_OVERHEAD == 1
    //     printSchedulingOverheadsInFile(&ScheduleO,path+"overhead");
    // #endif

    #endif
    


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
    string LPIfnos="LPIschedulingoverhead.csv";
    if(argc>=7){
        LPIfnos=std::string(argv[6]);
    }
    string LPIfnoa="LPIagreementoverhead.csv";
    if(argc>=8){
        LPIfnoa=std::string(argv[7]);
    }
    string DWCETfnos="DWCETschedulingoverhead.csv";
    if(argc>=9){
        DWCETfnos=std::string(argv[8]);
    }
    string DWCETfnoa="DWCETagreementoverhead.csv";
    if(argc>=10){
        DWCETfnoa=std::string(argv[9]);
    }

    thread R;

    R=thread(second_main,schedulejobnum,path,fnt,fnj,timeout,LPIfnos,LPIfnoa,DWCETfnos,DWCETfnoa);

    #if CALCULATE_OVERHEAD == 1
    cpu_set_t cpuset;
    CPU_ZERO(&cpuset);
    CPU_SET(1, &cpuset);
    int rc = pthread_setaffinity_np(R.native_handle(),sizeof(cpu_set_t), &cpuset);    
    if (rc != 0) {
        std::cerr << "Error calling pthread_setaffinity_np: " << rc << "\n";
    }
    #endif
    
    R.join();
    // second_main(schedulejobnum,path,fnt,fnj);
    return 0;

}
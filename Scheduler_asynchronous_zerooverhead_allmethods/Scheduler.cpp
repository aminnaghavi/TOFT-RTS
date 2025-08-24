#include "common.h"
#include "Data.h"
#include "LPI.h"
#include "LPINoCom.h"
#include "LPIAsync.h"
#include "Rodrigues.h"
#include "Wang.h"
#include "DelayWCET.h"
#include "DelayWCETNP.h"
#include "WorstCase.h"
#include "RodriguesNP.h"
#include "WangNP.h"
#include "Amin.h"
#include <cstdlib>

void second_main(int schedulejobnum,string path,string fnt, string fnj, std::map<std::string, bool> enabled_methods, int timeout=0, string LPIfnos="",string LPIfnoa="",string DWCETfnos="",string DWCETfnoa=""){
    int *apisRM,*apisEDF;
    // printf("\n********************Tasks********************\n");
    Task *tasks;
    Job *jobs;
    int maxChunk=0;
    tasks=getTasksFromCSV(fnt,&apisRM,&apisEDF);
    for(int i=0;i<tasknum;i++){
        for (int j=0;j<tasks[i].chunk_wcets.size();j++){
            if(maxChunk < tasks[i].chunk_wcets[j]){
                maxChunk=tasks[i].chunk_wcets[j];
            }
        }
    }
    if(maxChunk==0)
        maxChunk=999999999;
    // printf("\n*********************Jobs*********************\n");
    jobs=getJobsFromCSV(fnj,tasks);
    if (schedulejobnum==0)
        schedulejobnum=jobnum;
    #if CALCULATE_OVERHEAD==0
    vector<int> *LPIschedulingoverhead=getOverheadFromCSV(LPIfnos);
    vector<int> *LPIagreementoverhead=getOverheadFromCSV(LPIfnoa);
    #endif
    #if CALCULATE_OVERHEAD==0
    int DWCETschedulingoverhead=getOverheadFromCSV(DWCETfnos)->at(0);
    vector<int> *DWCETagreementoverhead=getOverheadFromCSV(DWCETfnoa);
    #endif


    vector<int> schedulingoverhead0(tasknum,0);
    vector<int> agreementoverhead0(tasknum,0);
    
    // printf("\n*********************Jobs Created*********************\n");
    // printf("\n*********************Scheduling*********************\n");
    // printf("\n*********************LPINoCom*********************\n");
    // vector <Timeslot> *timeslotsLPINoCom=schedulerLPINoCom(jobs,tasks,apisRM,schedulejobnum,false);
    // printTimeSlotsInFile(timeslotsLPINoCom,path+"LPINoComTimeline");
    // delete [] timeslotsLPINoCom;

    if (enabled_methods["LPIOVERHEAD"]==true){
    printf("\n*********************LPIAsyncCom*********************\n");
    #if CALCULATE_OVERHEAD == 1
    vector<Overhead> schedulingLPIO;
    vector<Overhead> agreementLPIO;
    std::this_thread::sleep_for(std::chrono::seconds(2));
    vector <Timeslot> *timeslotsLPIAsyncCom=schedulerLPIAsyncCom(jobs,tasks,apisRM,schedulejobnum,timeout,maxChunk,false,&schedulingoverhead0,&agreementoverhead0,&schedulingLPIO,&agreementLPIO);
    #endif
    #if CALCULATE_OVERHEAD == 0
    vector <Timeslot> *timeslotsLPIAsyncCom=schedulerLPIAsyncCom(jobs,tasks,apisRM,schedulejobnum,timeout,maxChunk,false,LPIschedulingoverhead,LPIagreementoverhead);
    #endif
    #if Print_Timeline == 1
    printTimeSlotsInFile(timeslotsLPIAsyncCom,path+"LPIAsyncComTimeline");
    #endif
    delete [] timeslotsLPIAsyncCom;
    #if CALCULATE_OVERHEAD == 1
    printOverheadsInFile(&schedulingLPIO, path+"LPISchedulingO",false);
    printOverheadsInFile(&agreementLPIO,path+"LPIAgreementO",false);
    schedulingLPIO.clear();
    agreementLPIO.clear();
    #endif
    }
    
    #if CALCULATE_OVERHEAD == 0




    if (enabled_methods["LPI"]==true){
    printf("\n*********************LPI*********************\n");

    vector <Timeslot> *timeslotsLPIAsyncCom=schedulerLPIAsyncCom(jobs,tasks,apisRM,schedulejobnum,timeout,maxChunk,false,&schedulingoverhead0,&agreementoverhead0);
    printTimeSlotsInFile(timeslotsLPIAsyncCom,path+"LPIAsyncComTimeline");
    delete [] timeslotsLPIAsyncCom;
    }

    if (enabled_methods["AMIN"]==true){
    printf("\n*********************Amin*********************\n");

    vector <Timeslot> *timeslotsAmin=schedulerAmin(jobs,tasks,apisRM,schedulejobnum,timeout,false);
    printTimeSlotsInFile(timeslotsAmin,path+"AminTimeline");
    delete [] timeslotsAmin;
    }

    if (enabled_methods["RODRIGUEZ"]==true){
    printf("\n*********************Rodriguez*********************\n");
    vector <Timeslot> *timeslotsRodriguez=schedulerRodriguez(jobs,tasks,schedulejobnum,timeout);
    printTimeSlotsInFile(timeslotsRodriguez,path+"RodriguezTimeline");
    delete [] timeslotsRodriguez;
    }

    if (enabled_methods["RODRIGUEZNP"]==true){
    printf("\n*********************RodriguezNP*********************\n");
    vector <Timeslot> *timeslotsRodriguezNP=schedulerRodriguezNP(jobs, tasks, schedulejobnum,timeout);
    printTimeSlotsInFile(timeslotsRodriguezNP,path+"RodriguezNPTimeline");
    delete [] timeslotsRodriguezNP;
    }

    if (enabled_methods["WANG"]==true){
    printf("\n*********************Wang*********************\n");
    vector <Timeslot> *timeslotsWang=schedulerWang(jobs,tasks,schedulejobnum,timeout);
    printTimeSlotsInFile(timeslotsWang,path+"WangTimeline");
    delete [] timeslotsWang;
    }

    if (enabled_methods["WANGNP"]==true){
    printf("\n*********************WangNP*********************\n");
    vector <Timeslot> *timeslotsWangNP=schedulerWangNP(jobs, tasks, schedulejobnum,timeout);
    printTimeSlotsInFile(timeslotsWangNP,path+"WangNPTimeline");
    delete [] timeslotsWangNP;
    }
    #endif

    if (enabled_methods["DELAYWCETOVERHEAD"]==true){
    printf("\n*********************DelayWCETOVERHEAD*********************\n");
    #if CALCULATE_OVERHEAD == 1
    vector<Overhead> schedulingDWCETO;
    vector<Overhead> agreementDWCETO;
    std::this_thread::sleep_for(std::chrono::seconds(2));
    vector <Timeslot> *timeslotsDelayWCETOverhead=schedulerDelayWCET(jobs,tasks,schedulejobnum,0,&agreementoverhead0,&schedulingDWCETO,&agreementDWCETO);
    #endif
    #if CALCULATE_OVERHEAD == 0
    vector <Timeslot> *timeslotsDelayWCETOverhead=schedulerDelayWCET(jobs,tasks,schedulejobnum,DWCETschedulingoverhead,DWCETagreementoverhead);
    #endif
    #if Print_Timeline == 1
    printTimeSlotsInFile(timeslotsDelayWCETOverhead,path+"DelayWCETTimeline");
    delete [] timeslotsDelayWCETOverhead;
    #endif
    #if CALCULATE_OVERHEAD == 1
        printOverheadsInFile(&schedulingDWCETO, path+"DWCETSchedulingO",false);
        printOverheadsInFile(&agreementDWCETO,path+"DWCETAgreementO",false);
        schedulingDWCETO.clear();
        agreementDWCETO.clear();
    #endif
    }


    #if CALCULATE_OVERHEAD == 0
    if (enabled_methods["DELAYWCET"]==true){
    printf("\n*********************DelayWCET*********************\n");

    vector <Timeslot> *timeslotsDelayWCET=schedulerDelayWCET(jobs,tasks,schedulejobnum,0,&agreementoverhead0);
    printTimeSlotsInFile(timeslotsDelayWCET,path+"DelayWCETTimeline");
    delete [] timeslotsDelayWCET;
    }

    if (enabled_methods["DELAYWCETNP"]==true){
        printf("\n*********************DelayWCETNP*********************\n");
        vector <Timeslot> *timeslotsDelayWCETNP=schedulerDelayWCETNP(jobs, tasks, schedulejobnum,DWCETschedulingoverhead,DWCETagreementoverhead);
        printTimeSlotsInFile(timeslotsDelayWCETNP,path+"DelayWCETNPTimeline");
        delete [] timeslotsDelayWCETNP;
    }

    if (enabled_methods["WCRT"]==true){
    printf("\n*********************WCRT*********************\n");
    vector <Timeslot> *timeslotsWorstCaseResponeTime=schedulerWorstCaseResponeTime(jobs,tasks,schedulejobnum);
    printTimeSlotsInFile(timeslotsWorstCaseResponeTime,path+"WCRTTimeline");
    delete [] timeslotsWorstCaseResponeTime;
    }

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

    if (enabled_methods["LPIOVERHEAD"]==true){
    printf("\n*********************LPIOVERHEADEDF*********************\n");
    #if CALCULATE_OVERHEAD == 1
    vector<Overhead> schedulingEDFO;
    vector<Overhead> agreementEDFO;
    std::this_thread::sleep_for(std::chrono::seconds(2));
    vector <Timeslot> *timeslotsLPIAsyncComOverheadEDF=schedulerLPIAsyncCom(jobs,tasks,apisEDF,schedulejobnum,timeout,maxChunk,true,&schedulingoverhead0,&agreementoverhead0,&schedulingEDFO,&agreementEDFO);
    #endif
    #if CALCULATE_OVERHEAD == 0
    vector <Timeslot> *timeslotsLPIAsyncComOverheadEDF=schedulerLPIAsyncCom(jobs,tasks,apisEDF,schedulejobnum,timeout,maxChunk,true,LPIschedulingoverhead,LPIagreementoverhead);
    #endif
    #if Print_Timeline == 1
    printTimeSlotsInFile(timeslotsLPIAsyncComOverheadEDF,path+"LPIAsyncComEDFTimeline");
    #endif
    delete [] timeslotsLPIAsyncComOverheadEDF;
    #if CALCULATE_OVERHEAD == 1
    printOverheadsInFile(&schedulingEDFO, path+"LPIEDFSchedulingO",false);
    printOverheadsInFile(&agreementEDFO,path+"LPIEDFAgreementO",false);
    schedulingEDFO.clear();
    agreementEDFO.clear();
    #endif
    }

    #if CALCULATE_OVERHEAD == 0
    if (enabled_methods["LPI"]==true){
    printf("\n*********************LPIEDF*********************\n");

    vector <Timeslot> *timeslotsLPIAsyncComEDF=schedulerLPIAsyncCom(jobs,tasks,apisEDF,schedulejobnum,timeout,maxChunk,true,&schedulingoverhead0,&agreementoverhead0);
    printTimeSlotsInFile(timeslotsLPIAsyncComEDF,path+"LPIAsyncComEDFTimeline");
    delete [] timeslotsLPIAsyncComEDF;
    }
    
    if (enabled_methods["AMIN"]==true){
    printf("\n*********************AminEDF*********************\n");

    vector <Timeslot> *timeslotsAminEDF=schedulerAmin(jobs,tasks,apisEDF,schedulejobnum,timeout,true);
    printTimeSlotsInFile(timeslotsAminEDF,path+"AminEDFTimeline");
    delete [] timeslotsAminEDF;
    }

    if (enabled_methods["RODRIGUEZ"]==true){
    printf("\n*********************RodriguezEDF*********************\n");
    vector <Timeslot> *timeslotsRodriguezEDF=schedulerRodriguez(jobs,tasks,schedulejobnum,timeout);
    printTimeSlotsInFile(timeslotsRodriguezEDF,path+"RodriguezEDFTimeline");
    delete [] timeslotsRodriguezEDF;
    }

    if (enabled_methods["RODRIGUEZNP"]==true){
    printf("\n*********************RodriguezNPEDF*********************\n");
    vector <Timeslot> *timeslotsRodriguezNPEDF=schedulerRodriguezNP(jobs, tasks, schedulejobnum,timeout);
    printTimeSlotsInFile(timeslotsRodriguezNPEDF,path+"RodriguezNPEDFTimeline");
    delete [] timeslotsRodriguezNPEDF;
    }

    if (enabled_methods["WANG"]==true){
    printf("\n*********************WangEDF*********************\n");
    vector <Timeslot> *timeslotsWangEDF=schedulerWang(jobs,tasks,schedulejobnum,timeout);
    printTimeSlotsInFile(timeslotsWangEDF,path+"WangEDFTimeline");
    delete [] timeslotsWangEDF;
    }

    if (enabled_methods["WANGNP"]==true){
    printf("\n*********************WangNPEDF*********************\n");
    vector <Timeslot> *timeslotsWangNPEDF=schedulerWangNP(jobs, tasks, schedulejobnum,timeout);
    printTimeSlotsInFile(timeslotsWangNPEDF,path+"WangNPEDFTimeline");
    delete [] timeslotsWangNPEDF;
    }
    #endif

    if (enabled_methods["DELAYWCETOVERHEAD"]==true){
    printf("\n*********************DelayWCETOVERHEADEDF*********************\n");
    
    #if CALCULATE_OVERHEAD == 1
    vector<Overhead> schedulingDWCETEDFO;
    vector<Overhead> agreementDWCETEDFO;
    std::this_thread::sleep_for(std::chrono::seconds(2));
    vector <Timeslot> *timeslotsDelayWCETEDF=schedulerDelayWCET(jobs,tasks,schedulejobnum,0,agreementoverhead0,&schedulingDWCETEDFO,&agreementDWCETEDFO);
    #endif
    #if CALCULATE_OVERHEAD == 0
    vector <Timeslot> *timeslotsDelayWCETOverheadEDF=schedulerDelayWCET(jobs,tasks,schedulejobnum,DWCETschedulingoverhead,DWCETagreementoverhead);
    printTimeSlotsInFile(timeslotsDelayWCETOverheadEDF,path+"DelayWCETOverheadEDFTimeline");
    delete [] timeslotsDelayWCETOverheadEDF;
    #endif
    }
    
    #if CALCULATE_OVERHEAD == 0
    if (enabled_methods["DELAYWCET"]==true){
    printf("\n*********************DelayWCETEDF*********************\n");
    
    vector <Timeslot> *timeslotsDelayWCETEDF=schedulerDelayWCET(jobs,tasks,schedulejobnum,0,&agreementoverhead0);
    printTimeSlotsInFile(timeslotsDelayWCETEDF,path+"DelayWCETEDFTimeline");
    delete [] timeslotsDelayWCETEDF;
    }

    if (enabled_methods["DELAYWCETNP"]==true){
    printf("\n*********************DelayWCETNPEDF*********************\n");
    vector <Timeslot> *timeslotsDelayWCETNPEDF=schedulerDelayWCETNP(jobs, tasks, schedulejobnum,DWCETschedulingoverhead,DWCETagreementoverhead);
    printTimeSlotsInFile(timeslotsDelayWCETNPEDF,path+"DelayWCETNPEDFTimeline");
    delete [] timeslotsDelayWCETNPEDF;
    }

    if (enabled_methods["WCRT"]==true){
    printf("\n*********************WCRTEDF*********************\n");
    vector <Timeslot> *timeslotsWorstCaseResponeTimeEDF=schedulerWorstCaseResponeTime(jobs,tasks,schedulejobnum);
    printTimeSlotsInFile(timeslotsWorstCaseResponeTimeEDF,path+"WCRTEDFTimeline");
    delete [] timeslotsWorstCaseResponeTimeEDF;
    }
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
    std::map<std::string, bool> enabled_methods;
    enabled_methods["LPI"]=LPI_ENABLED;
    enabled_methods["LPIOVERHEAD"]=LPIOVERHEAD_ENABLED;
    enabled_methods["AMIN"]=AMIN_ENABLED;
    enabled_methods["RODRIGUEZ"]=RODRIGUEZ_ENABLED;
    enabled_methods["RODRIGUEZNP"]=RODRIGUEZNP_ENABLED;
    enabled_methods["WANG"]=WANG_ENABLED;
    enabled_methods["WANGNP"]=WANGNP_ENABLED;
    enabled_methods["DELAYWCET"]=DELAYWCET_ENABLED;
    enabled_methods["DELAYWCETOVERHEAD"]=DELAYWCETOVERHEAD_ENABLED;
    enabled_methods["DELAYWCETNP"]=DELAYWCETNP_ENABLED;
    enabled_methods["WCRT"]=WCRT_ENABLED;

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
    int timeout=100;
    if(argc>=6){
        timeout = atoi(argv[5]);
    }
    string LPIfnos="LPIschedulingoverhead.csv";
    if(argc>=7 && std::string(argv[6])!=""){
        LPIfnos=std::string(argv[6]);
    }
    string LPIfnoa="LPIagreementoverhead.csv";
    if(argc>=8 && std::string(argv[7])!=""){
        LPIfnoa=std::string(argv[7]);
    }
    string DWCETfnos="DWCETschedulingoverhead.csv";
    if(argc>=9 && std::string(argv[8])!=""){
        DWCETfnos=std::string(argv[8]);
    }
    string DWCETfnoa="DWCETagreementoverhead.csv";
    if(argc>=10 && std::string(argv[9])!=""){
        DWCETfnoa=std::string(argv[9]);
    }
    string methods;
    if(argc>=11 && std::string(argv[10])!=""){
        methods=std::string(argv[10]);
        enabled_methods["LPI"]=(methods.find("LPI")!= string::npos);
        enabled_methods["LPIOVERHEAD"]=(methods.find("LPIOVERHEAD")!= string::npos);
        enabled_methods["AMIN"]=(methods.find("AMIN")!= string::npos);
        enabled_methods["RODRIGUEZ"]=(methods.find("RODRIGUEZ")!= string::npos);
        enabled_methods["RODRIGUEZNP"]=(methods.find("RNP")!= string::npos);
        enabled_methods["WANG"]=(methods.find("WANG")!= string::npos);
        enabled_methods["WANGNP"]=(methods.find("WNP")!= string::npos);
        enabled_methods["DELAYWCET"]=(methods.find("DELAYWCET")!= string::npos);
        enabled_methods["DELAYWCETOVERHEAD"]=(methods.find("DWCETOVERHEAD")!= string::npos);
        enabled_methods["DELAYWCETNP"]=(methods.find("DNP")!= string::npos);
        enabled_methods["WCRT"]=(methods.find("WCRT")!= string::npos);
    }

    thread R;

    R=thread(second_main,schedulejobnum,path,fnt,fnj,enabled_methods,timeout,LPIfnos,LPIfnoa,DWCETfnos,DWCETfnoa);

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
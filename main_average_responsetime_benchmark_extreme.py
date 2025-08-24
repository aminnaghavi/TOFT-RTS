from importlib.metadata import distribution
from random import sample
from datetime import datetime
from EventGenerator import EventGenerator
from Schedulability import Schedulability
import subprocess
from Analysis import Analysis
from TaskSet import *
from excel import *
import sys
import matplotlib.pyplot as plt
from itertools import chain
import seaborn as sns
import numpy as np
import pandas as pd
from Plot import *
from datetime import datetime
import WCET

UVs=[0.95,0.85,0.75,0.65,0.55,0.45,0.35,0.25,0.15,0.05]
# UVs=[0.9,0.8,0.7,0.6,0.5,0.4,0.3,0.2,0.1]
# UVs=[0.9,0.8,0.7,0.6,0.5]
# UVs=[0.95]
AETdist='random' #or 'Normal'

regulator=10
timeout_us=100
timeout=timeout_us*regulator
corenom=5
samplenom=100
tasknom=100
numjobs=100000
release_probability=1
Cmin=100
Cmax=100000
Prmin=1000
Prmax=10000000
Preemption=True
MinChunk=100
MaxChunk=120
UtilMinGranularity=10
UtilMaxGranularity=10

LPIInsertionOverheadfile="LPIagreementoverhead"
t,overheadwcets=WCET.getWCETs(path=LPIInsertionOverheadfile,scalemult=0.001,regulator=regulator)
insertionoverheadwcet=max(overheadwcets)
insertionoverheadwcet_us=insertionoverheadwcet/regulator

cats=[[0],[4]]
cat_titles=["fast","slow"]
minaet=[0.2,0.2,0.2,1,1]
maxaet=[0.2,0.2,0.2,1,1]

AET_mius=None
AET_Sigmas=None


bcetratio=0


SchedulerFolder="Scheduler_asynchronous_zerooverhead_allmethods"
now = datetime.now()
folder_name = now.strftime("R%d%m%Y-%H%M%S")
try:
    os.mkdir(SchedulerFolder+"/"+folder_name)
except:
    print("could not make the folder")
    pass


notes = '''
Benchmark
ExperimentFolder={folder_name}
Scheduler = {SchedulerFolder}
number of samples = {samplenom}
number of tasks = {tasknom}
release problability = {release_probability}
least num of jobs = {numjobs}
regulator = {regulator}
timeout = {timeout_us}
Cmin = {Cmin}
Cmax = {Cmax}
Prmin = {Prmin}
Prmax = {Prmax}
Preemption = {Preemption}
MinChunk = {MinChunk}
MaxChunk = {MaxChunk}
InsertionOverhead={insertionoverheadwcet_us}
UtilMinGranularity = {UtilMinGranularity}
UtilMaxGranularity = {UtilMaxGranularity}
best to worst ratio={bcetratio}
number of cores = {corenom}
'''.format(folder_name=folder_name,SchedulerFolder=SchedulerFolder,corenom=corenom,samplenom=samplenom,tasknom=tasknom,release_probability=release_probability,numjobs=numjobs,regulator=regulator,timeout_us = timeout_us,Cmin = Cmin, Cmax = Cmax,Prmin=Prmin, Prmax=Prmax, Preemption=Preemption,MinChunk=MinChunk, MaxChunk=MaxChunk,insertionoverheadwcet_us=insertionoverheadwcet_us ,UtilMinGranularity = UtilMinGranularity, UtilMaxGranularity = UtilMaxGranularity, bcetratio=bcetratio)


for i in range(corenom):
    notes+="AET core "+str(i)+": min =" + str(minaet[i])+ ", max ="+ str(maxaet[i])+"\n"
if(AETdist=='normal'):
    for i in range(corenom):
        notes+="noraml core "+str(i)+": miu =" + str(AET_mius[i])+ ", sigma ="+ str(AET_Sigmas[i])+"\n"
writeNote(SchedulerFolder+"/"+folder_name+"/Specs.txt",notes)


# titles=['LPIRM','LPINoComRM','LPIPeriodicComRM','LPIAsyncComRM','RodriguezRM','WangRM','DelayWcetRM','WCRTRM','LPIEDF','LPINoComEDF','LPIPeriodicComEDF','LPIAsyncComEDF','RodriguezEDF','WangEDF','DelayWcetEDF','WCRTEDF']
# filenames=['LPITimeline','LPINoComTimeline','LPIPeriodicComTimeline','LPIAsyncComTimeline','RodriguezTimeline','WangTimeline','DelayWCETTimeline','WCRTTimeline','LPIEDFTimeline','LPINoComEDFTimeline','LPIPeriodicComEDFTimeline','LPIAsyncComEDFTimeline','RodriguezEDFTimeline','WangEDFTimeline','DelayWCETEDFTimeline','WCRTEDFTimeline']
# resultsnames=['LPIResponseTimes','LPINoComResponseTimes','LPIPeriodicComResponseTimes','LPIAsyncComResponseTimes','RodriguezResponseTimes','WangResponseTimes','DelayWCETResponseTimes','WCRTResponseTimes','LPIEDFResponseTimes','LPINoComEDFResponseTimes','LPIPeriodicComEDFResponseTimes','LPIAsyncComEDFResponseTimes','RodriguezEDFResponseTimes','WangEDFResponseTimes','DelayWCETEDFResponseTimes','WCRTEDFResponseTimes']

titles=['LPIAsyncComRM','AminRM','RodriguezRM','WangRM','DelayWcetRM','WCRTRM']+['LPIAsyncComEDF','AminEDF','RodriguezEDF', 'WangEDF','DelayWcetEDF','WCRTEDF']

filenames=['LPIAsyncComTimeline','AminTimeline','RodriguezTimeline','WangTimeline','DelayWCETTimeline','WCRTTimeline']+['LPIAsyncComEDFTimeline','AminEDFTimeline','RodriguezEDFTimeline','WangEDFTimeline','DelayWCETEDFTimeline','WCRTEDFTimeline']

resultsnames=['LPIAsyncComResponseTimes','AminResponseTimes','RodriguezResponseTimes','WangResponseTimes','DelayWCETResponseTimes','WCRTResponseTimes']+['LPIAsyncComEDFResponseTimes','AminEDFResponseTimes','RodriguezEDFResponseTimes','WangEDFResponseTimes','DelayWCETEDFResponseTimes','WCRTEDFResponseTimes']

averageRTs=[[[] for i in range(len(filenames))] for cat in cats]

averageAverageRTs=[[[] for i in range(len(filenames))] for cat in cats]
worstRTs=[[[] for i in range(len(filenames))] for cat in cats]

averageAverageNormalizedRTs=[[[] for i in range(len(filenames))] for cat in cats]
worstNormalizedRTs=[[[] for i in range(len(filenames))] for cat in cats]

sampleDMCounts=[[[] for i in range(len(filenames))] for cat in cats]
averageDMCounts=[[[] for i in range(len(filenames))] for cat in cats]

Overheadfns=["LPIschedulingoverhead","LPIagreementoverhead","DWCETschedulingoverhead","DWCETagreementoverhead"]

for overheadfns in Overheadfns:
    WCETtitles,wcets=WCET.getWCETs(path=overheadfns,scalemult=0.001,regulator=regulator)
    WCET.printWCETs(path=SchedulerFolder+"/"+overheadfns,titles=WCETtitles,wcets=wcets)

# titles=['LPIAsyncComRM','LPIZeroAsyncComRM','LPIAsyncComEDF','LPIZeroAsyncComEDF']

# filenames=['LPIAsyncComTimeline','LPIZeroAsyncComTimeline','LPIAsyncComEDFTimeline','LPIZeroAsyncComEDFTimeline']

# resultsnames=['LPIAsyncComResponseTimes','LPIZeroAsyncComResponseTimes','LPIAsyncComEDFResponseTimes','LPIZeroAsyncComEDFResponseTimes']

# titles=['LPIRM','LPIEDF']
# filenames=['LPITimeline','LPIEDFTimeline']
# resultsnames=['LPIResponseTimes','LPIEDFResponseTimes']

for u in UVs:
    RTcount=[[0 for f in filenames] for cat in cats]
    RTsum=[[0 for f in filenames] for cat in cats]

    sum_ART=[[0 for f in filenames] for cat in cats]
    sum_WRT=[[0 for f in filenames] for cat in cats]

    sum_Normalized_ART=[[0 for f in filenames] for cat in cats]
    sum_Normalized_WRT=[[0 for f in filenames] for cat in cats]

    RTDMcount=[[0 for f in filenames] for cat in cats]

    DMScenariocount=[[0 for f in filenames] for cat in cats]

    Sum_ART_pertask=[[[0 for i in range(tasknom)] for f in filenames] for cat in cats]
    Sum_WRT_pertask=[[[0 for i in range(tasknom)] for f in filenames] for cat in cats]

    Sum_normalized_ART_pertask=[[[0 for i in range(tasknom)] for f in filenames] for cat in cats]
    Sum_normalized_WRT_pertask=[[[0 for i in range(tasknom)] for f in filenames] for cat in cats]

    Ave_ART_pertask=[[[0 for i in range(tasknom)] for f in filenames] for cat in cats]
    Ave_WRT_pertask=[[[0 for i in range(tasknom)] for f in filenames] for cat in cats]

    Ave_normalized_ART_pertask=[[[0 for i in range(tasknom)] for f in filenames] for cat in cats]
    Ave_normalized_WRT_pertask=[[[0 for i in range(tasknom)] for f in filenames] for cat in cats]

    WRTsum=[[0 for f in filenames] for cat in cats]

    s=0
    try:
        os.mkdir(SchedulerFolder+"/"+folder_name+"/U"+str(u))
    except:
        print("could not make the folder")
        pass
    while (s<samplenom):
        try:
            os.mkdir(SchedulerFolder+"/"+folder_name+"/U"+str(u)+"/"+"S"+str(s))
            subfolder="/U"+str(u)+"/"+"S"+str(s)
        except:
            print("could not make the folder")
            pass
        TS=TaskSet()
        TS.generateTasksFromFile(tasknom,u,"./ExecutionTimes",priorities='RM',Cmin=Cmin,Cmax=Cmax,Prmin=Prmin,Prmax=Prmax,Preemption=Preemption,MinChunk=MinChunk,MaxChunk=MaxChunk,bcetratio=bcetratio,adjustperiods=True,regulator=regulator,UtilMinGranularity = UtilMinGranularity, UtilMaxGranularity = UtilMaxGranularity)
        # TS.updateTaskSpecs(insertionoverheadwcet=insertionoverheadwcet)
        # TS.getAllAPIsOverhead(overhead=insertionoverheadwcet)
        # TS.getAllAPIsEDFOverhead(overhead=insertionoverheadwcet)
        TS.getAllAPIsOverhead(overhead=insertionoverheadwcet)
        TS.getAllAPIsEDFOverhead(overhead=insertionoverheadwcet)

        Sh=Schedulability(TS)
        if(Sh.checkSchedulabilityAminEDF() and Sh.checkSchedulabilityAminRM()):
            print("sample ",s)
            Ev=EventGenerator(TS.tasks,cnum=corenom)
            # release_period=max(task.period for task in TS.tasks)*minnumjobs
            # Ev.generateAllRandomJobs(0,release_period,[release_probability]*tasknom,mius=AET_mius,sigmas=AET_Sigmas)#with bcet
            # Ev.generateAllRandomJobsbyNumber(number=numjobs,probabilities=1,AETdist='normal',mius=AET_mius,sigmas=AET_Sigmas,minaet=minaet,maxaet=maxaet)
            Ev.generateAllRandomJobsbyNumber(number=numjobs,probabilities=1,AETdist='random',minaet=minaet,maxaet=maxaet)
            TS.printToFile(SchedulerFolder+"/"+folder_name+subfolder+"/tasks")
            Ev.printToFile(SchedulerFolder+"/"+folder_name+subfolder+"/jobs")
            
            #RUN IT
            command_run = subprocess.call(['./Scheduler', '0', folder_name+"/",folder_name+subfolder+"/tasks.csv",folder_name+subfolder+"/jobs.csv",str(timeout)],cwd='./'+SchedulerFolder)
            #res = subprocess.Popen(['xls','-al','/home'],stdout=subprocess.PIPE);
            if command_run != 0:
                print ("There was a problem!")
                exit()
                # continue
            analysis=[]
            
            
            for i in range(len(filenames)):
                analysis.append(Analysis(TS=TS,jobs=Ev.jobs))
                analysis[i].get_responsetime_timeline(SchedulerFolder+"/"+folder_name+"/"+filenames[i])
                # analysis[i].printToFile(SchedulerFolder+"/"+folder_name+subfolder+"/"+resultsnames[i])
                # analysis[i].normalizeByDeadline()
                #MAX RT
                for catid in range(len(cats)):
                    taskWRT=[0]*tasknom
                    taskART=[0]*tasknom
                    
                    for t in range(tasknom):
                        taskARTnum=0
                        taskARTsum=0
                        for c in cats[catid]:
                            taskWRT[t]=max(max(analysis[i].response_times[c][t][:]),taskWRT[t])
                            taskARTsum=taskARTsum+sum(analysis[i].response_times[c][t][:])
                            taskARTnum=taskARTnum+len(analysis[i].response_times[c][t][:])
                        taskART[t]=taskARTsum/taskARTnum
                        Sum_WRT_pertask[catid][i][t]+=taskWRT[t]
                        Sum_ART_pertask[catid][i][t]+=taskART[t]
                        
                        Sum_normalized_ART_pertask[catid][i][t]+=(taskART[t]/analysis[i].TS.tasks[t].deadline)
                        Sum_normalized_WRT_pertask[catid][i][t]+=(taskWRT[t]/analysis[i].TS.tasks[t].deadline)
                    sum_WRT[catid][i]=sum_WRT[catid][i]+sum(taskWRT)/tasknom
                    sum_ART[catid][i]=sum_ART[catid][i]+sum(taskART)/tasknom

                    sum_Normalized_WRT[catid][i]=sum_Normalized_WRT[catid][i]+sum([taskWRT[t]/analysis[i].TS.tasks[t].deadline for t in range(tasknom)])/tasknom
                    sum_Normalized_ART[catid][i]=sum_Normalized_ART[catid][i]+sum([taskART[t]/analysis[i].TS.tasks[t].deadline for t in range(tasknom)])/tasknom

                    #end of Max RT
                    RTs=analysis[i].flattenResponseTime(cats[catid])

                    WRTsum[catid][i]+= max(RTs)
                    RTsum[catid][i]+= sum(RTs)
                    RTcount[catid][i]+= len(RTs)
                    dmcount=analysis[i].countDeadlineMisses(cats[catid])
                    RTDMcount[catid][i]+= dmcount
                    if(dmcount>0):
                        DMScenariocount[catid][i]+=1
                
            s+=1

    for catid in range(len(cats)):
        for i in range(len(filenames)):
            for t in range(tasknom):
                Ave_ART_pertask[catid][i][t]=(Sum_ART_pertask[catid][i][t]/samplenom)/regulator
                Ave_WRT_pertask[catid][i][t]=(Sum_WRT_pertask[catid][i][t]/samplenom)/regulator
                Ave_normalized_ART_pertask[catid][i][t]=(Sum_normalized_ART_pertask[catid][i][t]/samplenom)
                Ave_normalized_WRT_pertask[catid][i][t]=(Sum_normalized_WRT_pertask[catid][i][t]/samplenom)
            writeExelByRow(SchedulerFolder+"/"+folder_name+"/TaskAverageRTs"+str(u)+"_"+cat_titles[catid],['taskid']+titles,[[i for i in range(tasknom)]]+Ave_ART_pertask[catid])
            writeExelByRow(SchedulerFolder+"/"+folder_name+"/TaskWorstRTs"+str(u)+"_"+cat_titles[catid],['taskid']+titles,[[i for i in range(tasknom)]]+Ave_WRT_pertask[catid])
            writeExelByRow(SchedulerFolder+"/"+folder_name+"/TaskAverageNormalizedRTs"+str(u)+"_"+cat_titles[catid],['taskid']+titles,[[i for i in range(tasknom)]]+Ave_normalized_ART_pertask[catid])
            writeExelByRow(SchedulerFolder+"/"+folder_name+"/TaskWorstNormalizedRTs"+str(u)+"_"+cat_titles[catid],['taskid']+titles,[[i for i in range(tasknom)]]+Ave_normalized_WRT_pertask[catid])

            worstRTs[catid][i].append((sum_WRT[catid][i]/samplenom)/regulator)
            averageAverageRTs[catid][i].append((sum_ART[catid][i]/samplenom)/regulator)
            sampleDMCounts[catid][i].append(DMScenariocount[catid][i])

            worstNormalizedRTs[catid][i].append(sum_Normalized_WRT[catid][i]/samplenom)
            averageAverageNormalizedRTs[catid][i].append(sum_Normalized_ART[catid][i]/samplenom)    

            averageRTs[catid][i].append((RTsum[catid][i]/RTcount[catid][i])/regulator)
            averageDMCounts[catid][i].append(RTDMcount[catid][i]/samplenom)


        writeExelByRow(SchedulerFolder+"/"+folder_name+"/AverageAverageRTs"+"_"+cat_titles[catid],['Ubounds']+titles,[UVs]+averageAverageRTs[catid],notes=notes)
        writeExelByRow(SchedulerFolder+"/"+folder_name+"/AverageWorstRTs"+"_"+cat_titles[catid],['Ubounds']+titles,[UVs]+averageAverageRTs[catid],notes=notes)
        writeExelByRow(SchedulerFolder+"/"+folder_name+"/FailedSamples"+"_"+cat_titles[catid],['Ubounds']+titles,[UVs]+sampleDMCounts[catid],notes=notes)

        writeExelByRow(SchedulerFolder+"/"+folder_name+"/AverageAverageNormalizedRTs"+"_"+cat_titles[catid],['Ubounds']+titles,[UVs]+averageAverageNormalizedRTs[catid],notes=notes)
        writeExelByRow(SchedulerFolder+"/"+folder_name+"/AverageWorstNormalizedRTs"+"_"+cat_titles[catid],['Ubounds']+titles,[UVs]+worstNormalizedRTs[catid],notes=notes)

        writeExelByRow(SchedulerFolder+"/"+folder_name+"/AverageRTs"+"_"+cat_titles[catid],['Ubounds']+titles,[UVs]+averageRTs[catid],notes=notes)
        writeExelByRow(SchedulerFolder+"/"+folder_name+"/DeadlineMisses"+"_"+cat_titles[catid],['Ubounds']+titles,[UVs]+averageDMCounts[catid],notes=notes)





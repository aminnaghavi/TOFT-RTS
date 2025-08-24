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
# UVs=[0.9,0.8,0.7,0.6,0.5,0.4,0.3,0.2,0.1] #list of total utilizations that we want to measure the response times for
# UVs=[0.9,0.8,0.7,0.6,0.5]
# UVs=[0.95]
AETdist='random' #or 'Normal'

regulator=10 #to increase the precision (if set to 10, every microsecond will be considered as 10, therefore the overall precision increases)
timeout_us=100 #communication timeout
timeout=timeout_us*regulator
corenom=5 #number of the cores
samplenom=100 #number of the task sets
tasknom=100 #number of tasks per task set
numjobs=100000 #number of jobs per task set
release_probability=1 #The probablity of a job releases (if set to 1, it tries to put at least on job between T and 2T)
Cmin=100 #the minimum WCET
Cmax=100000 #the maximum WCET
Prmin=1000 #the minimum period
Prmax=10000000 #the maximum period
Preemption=True #it set to True to consider preemption
MinChunk=100 #the WCET of the smallest chunk
MaxChunk=120 #the WCET of the biggest chunk
UtilMinGranularity=10 #The ratio of the minimum task utiliztion to total_utilization/num_of_tasks
UtilMaxGranularity=10 #The ratio of the maximum task utiliztion to total_utilization/num_of_tasks

LPIInsertionOverheadfile="LPIagreementoverhead" #files where the overheads of the release of our method is stored (for schedulability test).
t,overheadwcets=WCET.getWCETs(path=LPIInsertionOverheadfile,scalemult=0.001,regulator=regulator)
insertionoverheadwcet=max(overheadwcets)
insertionoverheadwcet_us=insertionoverheadwcet/regulator

Overheadfns=["LPIschedulingoverhead","LPIagreementoverhead","DWCETschedulingoverhead","DWCETagreementoverhead"] #files where the scheduling and release overheads of different methods are stored.


minaet=[0.2,0.2,0.2,0.2,0.2] #The minimum execution time of each task divided by its WCET on each node 
maxaet=[1,1,1,1,1] #The maximum execution time of each task divided by its WCET on each node 

#for using normal distribution to get the execution times
# AET_mius=None # 0 is minaet*wcet 1 is maxaet*wcet
# AET_Sigmas=None # 0 is narrow 1 is wide


bcetratio=0


SchedulerFolder="Scheduler_asynchronous_zerooverhead_allmethods"
now = datetime.now()
folder_name = now.strftime("R%d%m%Y-%H%M%S")
try:
    os.mkdir(SchedulerFolder+"/"+folder_name)
except:
    print("could not make the folder")
    pass

for overheadfns in Overheadfns:
    WCETtitles,wcets=WCET.getWCETs(path=overheadfns,scalemult=0.001,regulator=regulator)
    WCET.printWCETs(path=SchedulerFolder+"/"+overheadfns,titles=WCETtitles,wcets=wcets)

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

averageRTs=[[] for i in range(len(filenames))]

averageAverageRTs=[[] for i in range(len(filenames))]
worstRTs=[[] for i in range(len(filenames))]

averageAverageNormalizedRTs=[[] for i in range(len(filenames))]
worstNormalizedRTs=[[] for i in range(len(filenames))]

sampleDMCounts=[[] for i in range(len(filenames))]
averageDMCounts=[[] for i in range(len(filenames))]

# titles=['LPIAsyncComRM','LPIZeroAsyncComRM','LPIAsyncComEDF','LPIZeroAsyncComEDF']

# filenames=['LPIAsyncComTimeline','LPIZeroAsyncComTimeline','LPIAsyncComEDFTimeline','LPIZeroAsyncComEDFTimeline']

# resultsnames=['LPIAsyncComResponseTimes','LPIZeroAsyncComResponseTimes','LPIAsyncComEDFResponseTimes','LPIZeroAsyncComEDFResponseTimes']

# titles=['LPIRM','LPIEDF']
# filenames=['LPITimeline','LPIEDFTimeline']
# resultsnames=['LPIResponseTimes','LPIEDFResponseTimes']

for u in UVs:
    RTcount=[0 for f in filenames]
    RTsum=[0 for f in filenames]

    sum_ART=[0 for f in filenames]
    sum_WRT=[0 for f in filenames]

    sum_Normalized_ART=[0 for f in filenames]
    sum_Normalized_WRT=[0 for f in filenames]

    WRT=[[0 for i in range(tasknom)] for f in filenames]
    RTDMcount=[0 for f in filenames]

    DMScenariocount=[0 for f in filenames]

    Sum_ART_pertask=[[0 for i in range(tasknom)] for f in filenames]
    Sum_WRT_pertask=[[0 for i in range(tasknom)] for f in filenames]

    Sum_normalized_ART_pertask=[[0 for i in range(tasknom)] for f in filenames]
    Sum_normalized_WRT_pertask=[[0 for i in range(tasknom)] for f in filenames]

    Ave_ART_pertask=[[0 for i in range(tasknom)] for f in filenames]
    Ave_WRT_pertask=[[0 for i in range(tasknom)] for f in filenames]

    Ave_normalized_ART_pertask=[[0 for i in range(tasknom)] for f in filenames]
    Ave_normalized_WRT_pertask=[[0 for i in range(tasknom)] for f in filenames]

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
                taskWRT=[0]*tasknom
                taskART=[0]*tasknom
                
                for t in range(tasknom):
                    taskARTnum=0
                    taskARTsum=0
                    for c in range(corenom):
                        taskWRT[t]=max(max(analysis[i].response_times[c][t][:]),taskWRT[t])
                        taskARTsum=taskARTsum+sum(analysis[i].response_times[c][t][:])
                        taskARTnum=taskARTnum+len(analysis[i].response_times[c][t][:])
                    taskART[t]=taskARTsum/taskARTnum
                    Sum_WRT_pertask[i][t]+=taskWRT[t]
                    Sum_ART_pertask[i][t]+=taskART[t]
                    
                    Sum_normalized_ART_pertask[i][t]+=(taskART[t]/TS.tasks[t].deadline)
                    Sum_normalized_WRT_pertask[i][t]+=(taskWRT[t]/TS.tasks[t].deadline)
                sum_WRT[i]=sum_WRT[i]+sum(taskWRT)/tasknom
                sum_ART[i]=sum_ART[i]+sum(taskART)/tasknom

                sum_Normalized_WRT[i]=sum_Normalized_WRT[i]+sum([taskWRT[t]/TS.tasks[t].deadline for t in range(tasknom)])/tasknom
                sum_Normalized_ART[i]=sum_Normalized_ART[i]+sum([taskART[t]/TS.tasks[t].deadline for t in range(tasknom)])/tasknom

                #end of Max RT
                RTs=analysis[i].flattenResponseTime()
                RTsum[i]+= sum(RTs)
                RTcount[i]+= len(RTs)
                
                dmcount= analysis[i].countDeadlineMisses()
                RTDMcount[i]+= dmcount
                if(dmcount>0):
                    DMScenariocount[i]=DMScenariocount[i]+1
            s+=1


    for i in range(len(filenames)):
        for t in range(tasknom):
            Ave_ART_pertask[i][t]=(Sum_ART_pertask[i][t]/samplenom)/regulator
            Ave_WRT_pertask[i][t]=(Sum_WRT_pertask[i][t]/samplenom)/regulator
            Ave_normalized_ART_pertask[i][t]=(Sum_normalized_ART_pertask[i][t]/samplenom)
            Ave_normalized_WRT_pertask[i][t]=(Sum_normalized_WRT_pertask[i][t]/samplenom)
        writeExelByRow(SchedulerFolder+"/"+folder_name+"/TaskAverageRTs"+str(u),['taskid']+titles,[[i for i in range(tasknom)]]+Ave_ART_pertask,notes=notes)
        writeExelByRow(SchedulerFolder+"/"+folder_name+"/TaskWorstRTs"+str(u),['taskid']+titles,[[i for i in range(tasknom)]]+Ave_WRT_pertask,notes=notes)
        writeExelByRow(SchedulerFolder+"/"+folder_name+"/TaskAverageNormalizedRTs"+str(u),['taskid']+titles,[[i for i in range(tasknom)]]+Ave_normalized_ART_pertask,notes=notes)
        writeExelByRow(SchedulerFolder+"/"+folder_name+"/TaskWorstNormalizedRTs"+str(u),['taskid']+titles,[[i for i in range(tasknom)]]+Ave_normalized_WRT_pertask,notes=notes)

        worstRTs[i].append((sum_WRT[i]/samplenom)/regulator)
        averageAverageRTs[i].append((sum_ART[i]/samplenom)/regulator)
        sampleDMCounts[i].append(DMScenariocount[i])

        worstNormalizedRTs[i].append(sum_Normalized_WRT[i]/samplenom)
        averageAverageNormalizedRTs[i].append(sum_Normalized_ART[i]/samplenom)    

        averageRTs[i].append((RTsum[i]/RTcount[i])/regulator)
        averageDMCounts[i].append(RTDMcount[i]/samplenom)


    writeExelByRow(SchedulerFolder+"/"+folder_name+"/AverageAverageRTs",['Ubounds']+titles,[UVs]+averageAverageRTs,notes=notes)
    writeExelByRow(SchedulerFolder+"/"+folder_name+"/AverageWorstRTs",['Ubounds']+titles,[UVs]+averageAverageRTs,notes=notes)
    writeExelByRow(SchedulerFolder+"/"+folder_name+"/FailedSamples",['Ubounds']+titles,[UVs]+sampleDMCounts,notes=notes)

    writeExelByRow(SchedulerFolder+"/"+folder_name+"/AverageAverageNormalizedRTs",['Ubounds']+titles,[UVs]+averageAverageNormalizedRTs,notes=notes)
    writeExelByRow(SchedulerFolder+"/"+folder_name+"/AverageWorstNormalizedRTs",['Ubounds']+titles,[UVs]+worstNormalizedRTs,notes=notes)

    writeExelByRow(SchedulerFolder+"/"+folder_name+"/AverageRTs",['Ubounds']+titles,[UVs]+averageRTs,notes=notes)
    writeExelByRow(SchedulerFolder+"/"+folder_name+"/DeadlineMisses",['Ubounds']+titles,[UVs]+averageDMCounts,notes=notes)



    

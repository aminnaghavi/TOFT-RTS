from importlib.metadata import distribution
from random import sample
from datetime import datetime
from numpy import Infinity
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
import matplotlib.pyplot as plt
from openpyxl import load_workbook

# UVs=[0.1,0.2,0.3,0.4,0.5,0.6,0.7,0.8,0.9]
u=0.9
AETdist='random' #or 'Normal'

regulator=10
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

overheads_us=[12,100]+[i*1000 for i in range(1,10)]
# overheads_us=[0,12,100,1000,10000]
overheads=[overhead*regulator for overhead in overheads_us]
# overheads=[10,100]
minaet=[0.2,0.2,0.2,0.2,0.2]
maxaet=[1,1,1,1,1]
# AET_mius=[0.3,0.3,0.3] # 0 is minaet*wcet 1 is maxaet*wcet
# AET_Sigmas=[0.5,0.5,0.5] #0 is narrow 1 is wide
AET_mius=None
AET_Sigmas=None

LPIInsertionOverheadfile="LPIagreementoverhead"
t,overheadwcets=WCET.getWCETs(path=LPIInsertionOverheadfile,scalemult=0.001,regulator=regulator)
insertionoverheadwcet=max(overheadwcets)
insertionoverheadwcet_us=insertionoverheadwcet/regulator

bcetratio=0


SchedulerFolder="Scheduler_asynchronous_overheadincluded_allmethods"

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
Cmin = {Cmin}
Cmax = {Cmax}
Prmin = {Prmin}
Prmax = {Prmax}
Preemption = {Preemption}
MinChunk = {MinChunk}
MaxChunk = {MaxChunk}
InsertionOverhead= {insertionoverheadwcet_us}
UtilMinGranularity = {UtilMinGranularity}
UtilMaxGranularity = {UtilMaxGranularity}
best to worst ratio={bcetratio}
number of cores = {corenom}
'''.format(folder_name=folder_name,SchedulerFolder=SchedulerFolder,corenom=corenom,samplenom=samplenom,tasknom=tasknom,release_probability=release_probability,numjobs=numjobs,regulator=regulator,Cmin = Cmin, Cmax = Cmax,Prmin=Prmin, Prmax=Prmax, Preemption=Preemption,MinChunk=MinChunk, MaxChunk=MaxChunk ,insertionoverheadwcet_us=insertionoverheadwcet_us, UtilMinGranularity = UtilMinGranularity, UtilMaxGranularity = UtilMaxGranularity, bcetratio=bcetratio)

for i in range(corenom):
    notes+="AET core "+str(i)+": min =" + str(minaet[i])+ ", max ="+ str(maxaet[i])+"\n"
if(AETdist=='normal'):
    for i in range(corenom):
        notes+="noraml core "+str(i)+": miu =" + str(AET_mius[i])+ ", sigma ="+ str(AET_Sigmas[i])+"\n"

# Creating dataset

# data=[]
counts=[]
titles=['LPIAsyncComRM','LPIZeroAsyncComRM','DelayWcetRM','DelayWcetNPRM','WCRTRM']+['LPIAsyncComEDF','LPIZeroAsyncComEDF','DelayWcetEDF','DelayWcetNPEDF','WCRTEDF']

filenames=['LPIAsyncComTimeline','LPIZeroAsyncComTimeline','DelayWCETTimeline','DelayWCETNPTimeline','WCRTTimeline']+['LPIAsyncComEDFTimeline','LPIZeroAsyncComEDFTimeline','DelayWCETEDFTimeline','DelayWCETNPEDFTimeline','WCRTEDFTimeline']

resultsnames=['LPIAsyncComResponseTimes','LPIZeroAsyncComResponseTimes','DelayWCETResponseTimes','DelayWCETNPResponseTimes','WCRTResponseTimes']+['LPIAsyncComEDFResponseTimes','LPIZeroAsyncComEDFResponseTimes','DelayWCETEDFResponseTimes','DelayWCETNPEDFResponseTimes','WCRTEDFResponseTimes']

methods="LPI,LZERO,DELAYWCET,DNP,WCRT"

Overheadfns=["LPIschedulingoverhead","LPIagreementoverhead","DWCETschedulingoverhead","DWCETagreementoverhead"]

for overheadfns in Overheadfns:
    WCETtitles,wcets=WCET.getWCETs(path=overheadfns,scalemult=0.001,regulator=regulator)
    WCET.printWCETs(path=SchedulerFolder+"/"+overheadfns,titles=WCETtitles,wcets=wcets)

averageRTs=[[] for i in range(len(filenames))]

averageAverageRTs=[[] for i in range(len(filenames))]
worstRTs=[[] for i in range(len(filenames))]

averageAverageNormalizedRTs=[[] for i in range(len(filenames))]
worstNormalizedRTs=[[] for i in range(len(filenames))]

sampleDMCounts=[[] for i in range(len(filenames))]
averageDMCounts=[[] for i in range(len(filenames))]

Overheadfns=["LPIschedulingoverhead","LPIagreementoverhead","DWCETschedulingoverhead","DWCETagreementoverhead"]

s=0
taskfolder="/TasksJobs/"
try:
    os.mkdir(SchedulerFolder+"/"+folder_name+"/TasksJobs")
except:
    print("could not make the folder")
analysis=[]
while (s<samplenom):
    samplefolder="S"+str(s)
    try:
        os.mkdir(SchedulerFolder+"/"+folder_name+taskfolder+"S"+str(s))
    except:
        print("could not make the folder")
    TS=TaskSet()
    TS.generateTasksFromFile(tasknom,u,"./ExecutionTimes",priorities='RM',Cmin=Cmin,Cmax=Cmax,Prmin=Prmin,Prmax=Prmax,Preemption=Preemption,MinChunk=MinChunk,MaxChunk=MaxChunk,bcetratio=bcetratio,adjustperiods=True,regulator=regulator,UtilMinGranularity = UtilMinGranularity, UtilMaxGranularity = UtilMaxGranularity)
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
        TS.printToFile(SchedulerFolder+"/"+folder_name+taskfolder+samplefolder+"/tasks")
        Ev.printToFile(SchedulerFolder+"/"+folder_name+taskfolder+samplefolder+"/jobs")
        analysis.append(Analysis(TS=TS,jobs=Ev.jobs))
        s+=1
    
for o in range(len(overheads)):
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

    print("overhead ",overheads[o])
    overheadfolder="/o"+str(overheads[o])+"/"
    try:
        os.mkdir(SchedulerFolder+"/"+folder_name+"/o"+str(overheads[o]))
    except:
            print("could not make the folder")
    for s in range(samplenom):  

        samplefolder="S"+str(s)
        try:
            os.mkdir(SchedulerFolder+"/"+folder_name+overheadfolder+samplefolder)
        except:
            print("could not make the folder")
        #RUN IT
        print("sample ",s)
        
        command_run = subprocess.call(['./Scheduler', '0', folder_name+"/",folder_name+taskfolder+samplefolder+"/tasks.csv",folder_name+taskfolder+samplefolder+"/jobs.csv",str(overheads[o]),"","","","",methods],cwd='./'+SchedulerFolder)
        if command_run != 0:
            print ("There was a problem!")
            exit()
        #res = subprocess.Popen(['xls','-al','/home'],stdout=subprocess.PIPE);

        current_analysis=analysis[s]
        for i in range(len(filenames)):
            current_analysis.get_responsetime_timeline(SchedulerFolder+"/"+folder_name+"/"+filenames[i])
            # current_analysis.printToFile(SchedulerFolder+"/"+folder_name+overheadfolder+samplefolder+"/"+resultsnames[i])
            
            taskWRT=[0]*tasknom
            taskART=[0]*tasknom
            
            for t in range(tasknom):
                taskARTnum=0
                taskARTsum=0
                for c in range(corenom):
                    taskWRT[t]=max(max(current_analysis.response_times[c][t][:]),taskWRT[t])
                    taskARTsum=taskARTsum+sum(current_analysis.response_times[c][t][:])
                    taskARTnum=taskARTnum+len(current_analysis.response_times[c][t][:])
                taskART[t]=taskARTsum/taskARTnum
                Sum_WRT_pertask[i][t]+=taskWRT[t]
                Sum_ART_pertask[i][t]+=taskART[t]
                
                Sum_normalized_ART_pertask[i][t]+=(taskART[t]/current_analysis.TS.tasks[t].deadline)
                Sum_normalized_WRT_pertask[i][t]+=(taskWRT[t]/current_analysis.TS.tasks[t].deadline)
            sum_WRT[i]=sum_WRT[i]+sum(taskWRT)/tasknom
            sum_ART[i]=sum_ART[i]+sum(taskART)/tasknom

            sum_Normalized_WRT[i]=sum_Normalized_WRT[i]+sum([taskWRT[t]/current_analysis.TS.tasks[t].deadline for t in range(tasknom)])/tasknom
            sum_Normalized_ART[i]=sum_Normalized_ART[i]+sum([taskART[t]/current_analysis.TS.tasks[t].deadline for t in range(tasknom)])/tasknom

            #end of Max RT
            RTs=current_analysis.flattenResponseTime()
            RTsum[i]+= sum(RTs)
            RTcount[i]+= len(RTs)
            
            dmcount= current_analysis.countDeadlineMisses()
            RTDMcount[i]+= dmcount
            if(dmcount>0):
                DMScenariocount[i]=DMScenariocount[i]+1
    # data.append(resdata)
    
    for i in range(len(filenames)):
        for t in range(tasknom):
            Ave_ART_pertask[i][t]=(Sum_ART_pertask[i][t]/samplenom)/regulator
            Ave_WRT_pertask[i][t]=(Sum_WRT_pertask[i][t]/samplenom)/regulator
            Ave_normalized_ART_pertask[i][t]=(Sum_normalized_ART_pertask[i][t]/samplenom)
            Ave_normalized_WRT_pertask[i][t]=(Sum_normalized_WRT_pertask[i][t]/samplenom)
        writeExelByRow(SchedulerFolder+"/"+folder_name+"/TaskAverageRTs"+str(o),['taskid']+titles,[[i for i in range(tasknom)]]+Ave_ART_pertask,notes=notes)
        writeExelByRow(SchedulerFolder+"/"+folder_name+"/TaskWorstRTs"+str(o),['taskid']+titles,[[i for i in range(tasknom)]]+Ave_WRT_pertask,notes=notes)
        writeExelByRow(SchedulerFolder+"/"+folder_name+"/TaskAverageNormalizedRTs"+str(o),['taskid']+titles,[[i for i in range(tasknom)]]+Ave_normalized_ART_pertask,notes=notes)
        writeExelByRow(SchedulerFolder+"/"+folder_name+"/TaskWorstNormalizedRTs"+str(o),['taskid']+titles,[[i for i in range(tasknom)]]+Ave_normalized_WRT_pertask,notes=notes)

        worstRTs[i].append((sum_WRT[i]/samplenom)/regulator)
        averageAverageRTs[i].append((sum_ART[i]/samplenom)/regulator)
        sampleDMCounts[i].append(DMScenariocount[i])

        worstNormalizedRTs[i].append(sum_Normalized_WRT[i]/samplenom)
        averageAverageNormalizedRTs[i].append(sum_Normalized_ART[i]/samplenom)    

        averageRTs[i].append((RTsum[i]/RTcount[i])/regulator)
        averageDMCounts[i].append(RTDMcount[i]/samplenom)


    writeExelByRow(SchedulerFolder+"/"+folder_name+"/AverageAverageRTs",['Overheads']+titles,[overheads_us]+averageAverageRTs,notes=notes)
    writeExelByRow(SchedulerFolder+"/"+folder_name+"/AverageWorstRTs",['Overheads']+titles,[overheads_us]+averageAverageRTs,notes=notes)
    writeExelByRow(SchedulerFolder+"/"+folder_name+"/FailedSamples",['Overheads']+titles,[overheads_us]+sampleDMCounts,notes=notes)

    writeExelByRow(SchedulerFolder+"/"+folder_name+"/AverageAverageNormalizedRTs",['Overheads']+titles,[overheads_us]+averageAverageNormalizedRTs,notes=notes)
    writeExelByRow(SchedulerFolder+"/"+folder_name+"/AverageWorstNormalizedRTs",['Overheads']+titles,[overheads_us]+worstNormalizedRTs,notes=notes)

    writeExelByRow(SchedulerFolder+"/"+folder_name+"/AverageRTs",['Overheads']+titles,[overheads_us]+averageRTs,notes=notes)
    writeExelByRow(SchedulerFolder+"/"+folder_name+"/DeadlineMisses",['Overheads']+titles,[overheads_us]+averageDMCounts,notes=notes)
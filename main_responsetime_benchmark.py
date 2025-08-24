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

# UBs=[0.1,0.2,0.3,0.4,0.5,0.6,0.7,0.8,0.9]
UBs=[0.9,0.8,0.7,0.6,0.5]
# UBs=[0.95]
AETdist='random' #or 'Normal'

regulator=10
timeout_us=10
timeout=timeout_us*regulator
corenom=5
samplenom=1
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

minaet=[0.2,0.2,0.2,0.2,0.2]
maxaet=[1,1,1,1,1]
# AET_mius=[0.3,0.3,0.3] # 0 is minaet*wcet 1 is maxaet*wcet
# AET_Sigmas=[0.5,0.5,0.5] #0 is narrow 1 is wide
AET_mius=None
AET_Sigmas=None


bcetratio=0


SchedulerFolder="Scheduler_asynchronous_timeout_allmethods"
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


# Creating dataset

data=[]
counts=[]

# titles=['LPIRM','LPINoComRM','LPIPeriodicComRM','LPIAsyncComRM','RodriguezRM','WangRM','DelayWcetRM','WCRTRM','LPIEDF','LPINoComEDF','LPIPeriodicComEDF','LPIAsyncComEDF','RodriguezEDF','WangEDF','DelayWcetEDF','WCRTEDF']
# filenames=['LPITimeline','LPINoComTimeline','LPIPeriodicComTimeline','LPIAsyncComTimeline','RodriguezTimeline','WangTimeline','DelayWCETTimeline','WCRTTimeline','LPIEDFTimeline','LPINoComEDFTimeline','LPIPeriodicComEDFTimeline','LPIAsyncComEDFTimeline','RodriguezEDFTimeline','WangEDFTimeline','DelayWCETEDFTimeline','WCRTEDFTimeline']
# resultsnames=['LPIResponseTimes','LPINoComResponseTimes','LPIPeriodicComResponseTimes','LPIAsyncComResponseTimes','RodriguezResponseTimes','WangResponseTimes','DelayWCETResponseTimes','WCRTResponseTimes','LPIEDFResponseTimes','LPINoComEDFResponseTimes','LPIPeriodicComEDFResponseTimes','LPIAsyncComEDFResponseTimes','RodriguezEDFResponseTimes','WangEDFResponseTimes','DelayWCETEDFResponseTimes','WCRTEDFResponseTimes']

titles=['LPIAsyncComRM','LPIZeroAsyncComRM','RodriguezRM','RodriguezNPRM','WangRM','WangNPRM','DelayWcetRM','DelayWcetNPRM','WCRTRM']+['LPIAsyncComEDF','LPIZeroAsyncComEDF','RodriguezEDF','RodriguezNPEDF','WangEDF','WangNPEDF','DelayWcetEDF','DelayWcetNPEDF','WCRTEDF']

filenames=['LPIAsyncComTimeline','LPIZeroAsyncComTimeline','RodriguezTimeline','RodriguezNPTimeline','WangTimeline','WangNPTimeline','DelayWCETTimeline','DelayWCETNPTimeline','WCRTTimeline']+['LPIAsyncComEDFTimeline','LPIZeroAsyncComEDFTimeline','RodriguezEDFTimeline','RodriguezNPEDFTimeline','WangEDFTimeline','WangNPEDFTimeline','DelayWCETEDFTimeline','DelayWCETNPEDFTimeline','WCRTEDFTimeline']

resultsnames=['LPIAsyncComResponseTimes','LPIZeroAsyncComResponseTimes','RodriguezResponseTimes','RodriguezNPResponseTimes','WangResponseTimes','WangNPResponseTimes','DelayWCETResponseTimes','DelayWCETNPResponseTimes','WCRTResponseTimes']+['LPIAsyncComEDFResponseTimes','LPIZeroAsyncComEDFResponseTimes','RodriguezEDFResponseTimes','RodriguezNPEDFResponseTimes','WangEDFResponseTimes','WangNPEDFResponseTimes','DelayWCETEDFResponseTimes','DelayWCETNPEDFResponseTimes','WCRTEDFResponseTimes']

averageRTs=[[] for i in range(len(filenames))]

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
for u in UBs:
    resdata=[[] for x in range(len(filenames))]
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
                # analysis[i].get_responsetime_timeline(SchedulerFolder+"/"+folder_name+"/"+filenames[i],regulator=regulator)
                analysis[i].get_responsetime_timeline(SchedulerFolder+"/"+folder_name+"/"+filenames[i])
                analysis[i].printToFile(SchedulerFolder+"/"+folder_name+subfolder+"/"+resultsnames[i])
                # analysis[i].normalizeByDeadline()
                resdata[i]+= analysis[i].flattenResponseTime()
            s+=1
    data.append(resdata)
    plot=PlotColumns(data[-1],titles)
    counts.append(plot.getCounts(binwidth=0.0001))
    plot.printCounts(SchedulerFolder+"/"+folder_name+"/Counts"+str(u))
    for i in range(len(filenames)):
        averageRTs[i].append(np.mean(resdata[i]))
        print(filenames[i],' ',averageRTs[i])

    writeExelByRow(SchedulerFolder+"/"+folder_name+"/AverageRTs",['Ubounds']+titles,[UBs]+averageRTs,notes=notes)

# Mplot = MultiPlot(counts=counts,plottitles=UBs)
# Mplot.heatmapplot()
# Mplot.show()
# plot =PlotColumns(data,titles)
# plot.heatmapplot(samplenom=1000)
# plot.boxplot(samplenom=1000)
# plot.violinplot(samplenom=1000)
# plot.stripplot(samplenom=1000)
# plot.densityplot(samplenom=1000)
# plot.scatterplot(samplenom=1000)
# plot.show()
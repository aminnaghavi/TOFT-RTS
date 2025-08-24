from importlib.metadata import distribution
from random import sample
from datetime import datetime
from numpy import Infinity
from EventGenerator import EventGenerator
from Schedulability import Schedulability
import subprocess
from Analysis import Analysis
from TaskSet2 import *
from excel import *
import sys
import matplotlib.pyplot as plt
from itertools import chain
import seaborn as sns
import numpy as np
import pandas as pd
from Plot import *
from datetime import datetime

# UVs=[0.1,0.2,0.3,0.4,0.5,0.6,0.7,0.8,0.9]
UVs=[0.8]
# UVs=[0.9]
AETdist='random' #or 'Normal'

corenom=5
samplenom=10
tasknom=100
numjobs=100000
release_probability=1
Cmin=1000
Cmax=100000
Prmin=1000
Prmax=10000000
Preemption=True
MinChunk=1000
MaxChunk=10000
UtilMinGranularity=10
UtilMaxGranularity=10

minaet=[0.2,0.2,0.2,0.2,0.2]
maxaet=[1,1,1,1,1]
# AET_mius=[0.3,0.3,0.3] # 0 is minaet*wcet 1 is maxaet*wcet
# AET_Sigmas=[0.5,0.5,0.5] #0 is narrow 1 is wide
AET_mius=None
AET_Sigmas=None


bcetratio=0


SchedulerFolder="Scheduler_asynchronous_max_chunk"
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
Cmin = {Cmin}
Cmax = {Cmax}
Prmin = {Prmin}
Prmax = {Prmax}
Preemption = {Preemption}
MinChunk = {MinChunk}
MaxChunk = {MaxChunk}
UtilMinGranularity = {UtilMinGranularity}
UtilMaxGranularity = {UtilMaxGranularity}
best to worst ratio={bcetratio}
number of cores = {corenom}
'''.format(folder_name=folder_name,SchedulerFolder=SchedulerFolder,corenom=corenom,samplenom=samplenom,tasknom=tasknom,release_probability=release_probability,numjobs=numjobs,Cmin = Cmin, Cmax = Cmax,Prmin=Prmin, Prmax=Prmax, Preemption=Preemption,MinChunk=MinChunk, MaxChunk=MaxChunk ,UtilMinGranularity = UtilMinGranularity, UtilMaxGranularity = UtilMaxGranularity, bcetratio=bcetratio)

for i in range(corenom):
    notes+="AET core "+str(i)+": min =" + str(minaet[i])+ ", max ="+ str(maxaet[i])+"\n"
if(AETdist=='normal'):
    for i in range(corenom):
        notes+="noraml core "+str(i)+": miu =" + str(AET_mius[i])+ ", sigma ="+ str(AET_Sigmas[i])+"\n"
writeNote(SchedulerFolder+"/"+folder_name+"/Specs.txt",notes)


# Creating dataset

data=[]
counts=[]
titles=['CritixRM','CritixNoComRM','CritixPeriodicComRM','LPIAsyncComRM','RodriguezRM','WangRM','DelayWcetRM','WCRTRM','CritixEDF','CritixNoComEDF','CritixPeriodicComEDF','LPIAsyncComEDF','RodriguezEDF','WangEDF','DelayWcetEDF','WCRTEDF']
filenames=['LPITimeline','LPINoComTimeline','LPIPeriodicComTimeline','LPIAsyncComTimeline','RodriguezTimeline','WangTimeline','DelayWCETTimeline','WCRTTimeline','LPIEDFTimeline','LPINoComEDFTimeline','LPIPeriodicComEDFTimeline','LPIAsyncComEDFTimeline','RodriguezEDFTimeline','WangEDFTimeline','DelayWCETEDFTimeline','WCRTEDFTimeline']
resultsnames=['LPIResponseTimes','LPINoComResponseTimes','LPIPeriodicComResponseTimes','LPIAsyncComResponseTimes','RodriguezResponseTimes','WangResponseTimes','DelayWCETResponseTimes','WCRTResponseTimes','LPIEDFResponseTimes','LPINoComEDFResponseTimes','LPIPeriodicComEDFResponseTimes','LPIAsyncComEDFResponseTimes','RodriguezEDFResponseTimes','WangEDFResponseTimes','DelayWCETEDFResponseTimes','WCRTEDFResponseTimes']

# titles=['CritixRM','CritixEDF']
# filenames=['LPITimeline','LPIEDFTimeline']
# resultsnames=['LPIResponseTimes','LPIEDFResponseTimes']

for u in UVs:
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
        TS.generateTasksFromFile(tasknom,u,"./ExecutionTimes.csv",priorities='RM',Cmin=Cmin,Cmax=Cmax,Prmin=Prmin,Prmax=Prmax,Preemption=Preemption,MinChunk=MinChunk,MaxChunk=MaxChunk,bcetratio=bcetratio,adjustperiods=True,Regulator=1,UtilMinGranularity = UtilMinGranularity, UtilMaxGranularity = UtilMaxGranularity)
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
            command_run = subprocess.call(['./Scheduler', '0', folder_name+"/",folder_name+subfolder+"/tasks.csv",folder_name+subfolder+"/jobs.csv"],cwd='./'+SchedulerFolder)
            #res = subprocess.Popen(['xls','-al','/home'],stdout=subprocess.PIPE);
            if command_run != 0:
                print ("There was a problem!")
                # continue
            analysis=[]

            for i in range(len(filenames)):
                analysis.append(Analysis(TS=TS,jobs=Ev.jobs))
                analysis[i].get_responsetime_timeline(SchedulerFolder+"/"+folder_name+"/"+filenames[i])
                analysis[i].printToFile(SchedulerFolder+"/"+folder_name+subfolder+"/"+resultsnames[i])
                analysis[i].normalizeByDeadline()
                resdata[i]+= analysis[i].flattenResponseTime()
            s+=1
    data.append(resdata)
    plot=PlotColumns(data[-1],titles)
    counts.append(plot.getCounts(binwidth=0.0001))
    plot.printCounts(SchedulerFolder+"/"+folder_name+"/Counts"+str(u))


# Mplot = MultiPlot(counts=counts,plottitles=UVs)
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
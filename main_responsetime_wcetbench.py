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

# UVs=[0.1,0.2,0.3,0.4,0.5,0.6,0.7,0.8,0.9]
UVs=[0.9]
# UVs=[0.9]
AETdist='random' #or 'Normal'

corenom=5
samplenom=100
tasknom=100
numjobs=100000
release_probability=1
prmincmaxratio=2
prmaxcmaxratio=10
minaet=[0.2,0.2,0.2,1,1]
maxaet=[0.2,0.2,0.2,1,1]
# AET_mius=[0.3,0.3,0.3] # 0 is minaet*wcet 1 is maxaet*wcet
# AET_Sigmas=[0.5,0.5,0.5] #0 is narrow 1 is wide
AET_mius=None
AET_Sigmas=None

Cmin=1000
Cmax=1000000
bcetratio=0


SchedulerFolder="Scheduler_release"
now = datetime.now()
folder_name = now.strftime("R%d%m%Y-%H%M%S")
try:
    os.mkdir(SchedulerFolder+"/"+folder_name)
except:
    print("could not make the folder")
    pass


notes = '''
Benchmark All WCETs
ExperimentFolder={folder_name}
Scheduler = {SchedulerFolder}
number of samples = {samplenom}
number of tasks = {tasknom}
release problability = {release_probability}
least num of jobs = {numjobs}
Cmin = {Cmin}
Cmax = {Cmax}
prmincmaxratio = {prmincmaxratio}
prmaxcmaxratio = {prmaxcmaxratio}
best to worst ratio={bcetratio}
number of cores = {corenom}
'''.format(folder_name=folder_name,SchedulerFolder=SchedulerFolder,corenom=corenom,samplenom=samplenom,tasknom=tasknom,release_probability=release_probability,numjobs=numjobs,Cmin = Cmin, Cmax = Cmax,prmincmaxratio=prmincmaxratio, prmaxcmaxratio=prmaxcmaxratio, bcetratio=bcetratio)

for i in range(corenom):
    notes+="AET core "+str(i)+": min =" + str(minaet[i])+ ", max ="+ str(maxaet[i])+"\n"
if(AETdist=='normal'):
    for i in range(corenom):
        notes+="noraml core "+str(i)+": miu =" + str(AET_mius[i])+ ", sigma ="+ str(AET_Sigmas[i])+"\n"
writeNote(SchedulerFolder+"/"+folder_name+"/Specs.txt",notes)


# Creating dataset

data=[]
counts=[]
titles=['CritixRM','CritixAttackRM','RodriguezRM','WangRM','DelayWcetRM','WCRTRM','CritixEDF','CritixAttackEDF','RodriguezEDF','WangEDF','DelayWcetEDF','WCRTEDF']
filenames=['AminTimeline','AminAttackTimeline','RodriguezTimeline','WangTimeline','DelayWCETTimeline','WCRTTimeline','AminEDFTimeline','AminAttackEDFTimeline','RodriguezEDFTimeline','WangEDFTimeline','DelayWCETEDFTimeline','WCRTEDFTimeline']
resultsnames=['AminResponseTimes','AminAttackResponseTimes','RodriguezResponseTimes','WangResponseTimes','DelayWCETResponseTimes','WCRTResponseTimes','AminEDFResponseTimes','AminAttackEDFResponseTimes','RodriguezEDFResponseTimes','WangEDFResponseTimes','DelayWCETEDFResponseTimes','WCRTEDFResponseTimes']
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
        TS.generateTasksByBenchWCET(tasknom,u,"./ExecutionTimes.csv",priorities='RM',Cmin=Cmin,Cmax=Cmax,bcetratio=bcetratio,adjustperiods=True,Regulator=1,prmincmaxratio=prmincmaxratio,prmaxcmaxratio=prmaxcmaxratio)
        Sh=Schedulability(TS)
        if(Sh.checkSchedulabilityAminEDF() and Sh.checkSchedulabilityAminRM()):
            print("sample ",s)
            Ev=EventGenerator(TS.tasks,cnum=corenom)
            # release_period=max(task.period for task in TS.tasks)*minnumjobs
            # Ev.generateAllRandomJobs(0,release_period,[release_probability]*tasknom,mius=AET_mius,sigmas=AET_Sigmas)#with bcet
            # Ev.generateAllRandomJobsbyNumber(number=numjobs,probabilities=1,AETdist='normal',mius=AET_mius,sigmas=AET_Sigmas,minaet=minaet,maxaet=maxaet)
            Ev.generateAllRandomJobsbyNumber(number=numjobs,probabilities=1,AETdist='random',minaet=minaet,maxaet=maxaet)
            TS.printToFile(SchedulerFolder+"/"+folder_name+subfolder+"/tasks.csv")
            Ev.printToFile(SchedulerFolder+"/"+folder_name+subfolder+"/jobs.csv")
            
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
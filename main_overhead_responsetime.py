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
samplenom=1
tasknom=100
numjobs=100000
release_probability=1
Cmin=100
Cmax=100000
Prmin=Cmin
Prmax=10000000
Preemption=True
MinChunk=100
MaxChunk=120
UtilMinGranularity=10
UtilMaxGranularity=10

overheads_us=[i*1000 for i in range(0,100)]
# overheads_us=[100,10000]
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
titles=['LPIAsyncComRM','LPIZeroAsyncComRM','RodriguezRM','RodriguezNPRM','WangRM','WangNPRM','DelayWcetRM','DelayWcetNPRM','WCRTRM']+['LPIAsyncComEDF','LPIZeroAsyncComEDF','RodriguezEDF','RodriguezNPEDF','WangEDF','WangNPEDF','DelayWcetEDF','DelayWcetNPEDF','WCRTEDF']

filenames=['LPIAsyncComTimeline','LPIZeroAsyncComTimeline','RodriguezTimeline','RodriguezNPTimeline','WangTimeline','WangNPTimeline','DelayWCETTimeline','DelayWCETNPTimeline','WCRTTimeline']+['LPIAsyncComEDFTimeline','LPIZeroAsyncComEDFTimeline','RodriguezEDFTimeline','RodriguezNPEDFTimeline','WangEDFTimeline','WangNPEDFTimeline','DelayWCETEDFTimeline','DelayWCETNPEDFTimeline','WCRTEDFTimeline']

resultsnames=['LPIAsyncComResponseTimes','LPIZeroAsyncComResponseTimes','RodriguezResponseTimes','RodriguezNPResponseTimes','WangResponseTimes','WangNPResponseTimes','DelayWCETResponseTimes','DelayWCETNPResponseTimes','WCRTResponseTimes']+['LPIAsyncComEDFResponseTimes','LPIZeroAsyncComEDFResponseTimes','RodriguezEDFResponseTimes','RodriguezNPEDFResponseTimes','WangEDFResponseTimes','WangNPEDFResponseTimes','DelayWCETEDFResponseTimes','DelayWCETNPEDFResponseTimes','WCRTEDFResponseTimes']

Overheadfns=["LPIschedulingoverhead","LPIagreementoverhead","DWCETschedulingoverhead","DWCETagreementoverhead"]

for overheadfns in Overheadfns:
    WCETtitles,wcets=WCET.getWCETs(path=overheadfns,scalemult=0.001,regulator=regulator)
    WCET.printWCETs(path=SchedulerFolder+"/"+overheadfns,titles=WCETtitles,wcets=wcets)

exeltitles=["Overheads"]+titles
writeExelByRow(SchedulerFolder+"/"+folder_name+"/OverheadResponsetime",exeltitles,[],notes=notes)
wb= load_workbook(SchedulerFolder+"/"+folder_name+"/OverheadResponsetime.xlsx")
sheet = wb.active

writeExelByRow(SchedulerFolder+"/"+folder_name+"/OverheadResponsetimeNotNormalized",exeltitles,[],notes=notes)
wbNotNormalized= load_workbook(SchedulerFolder+"/"+folder_name+"/OverheadResponsetimeNotNormalized.xlsx")
sheetNotNormalized = wbNotNormalized.active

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
    resdata=[[] for x in range(len(filenames))]
    resdataNotNormalized=[[] for x in range(len(filenames))]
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
        
        command_run = subprocess.call(['./Scheduler', '0', folder_name+"/",folder_name+taskfolder+samplefolder+"/tasks.csv",folder_name+taskfolder+samplefolder+"/jobs.csv",str(overheads[o])],cwd='./'+SchedulerFolder)
        if command_run != 0:
            print ("There was a problem!")
            exit()
        #res = subprocess.Popen(['xls','-al','/home'],stdout=subprocess.PIPE);

        
        for i in range(len(filenames)):
            analysis[s].get_responsetime_timeline(SchedulerFolder+"/"+folder_name+"/"+filenames[i],regulator=regulator)
            analysis[s].printToFile(SchedulerFolder+"/"+folder_name+overheadfolder+samplefolder+"/"+resultsnames[i])
            resdataNotNormalized[i]+= analysis[s].flattenResponseTime();
            analysis[s].normalizeByDeadline()
            resdata[i]+= analysis[s].flattenResponseTime()
    # data.append(resdata)
    plot=PlotColumns(resdata,titles)
    counts.append(plot.getCounts(binwidth=0.0001))
    plot.printCounts(SchedulerFolder+"/"+folder_name+overheadfolder+"Counts"+str(u))

    medians=[]
    for d in resdata:
        medians.append(np.median(d))
    sheet.append([overheads[o]]+medians)
    wb.save(SchedulerFolder+"/"+folder_name+"/OverheadResponsetime.xlsx")

    mediansNotNormalized=[]
    for d in resdataNotNormalized:
        mediansNotNormalized.append(np.median(d))
    sheetNotNormalized.append([overheads[o]]+mediansNotNormalized)
    wbNotNormalized.save(SchedulerFolder+"/"+folder_name+"/OverheadResponsetimeNotNormalized.xlsx")
    # plt.plot(overheads,medians[i])

# plt.show()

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
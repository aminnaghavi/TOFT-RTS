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

UVs=[0.9]
regulator=10
tasknum=100
corenom=5
samplenom=3
# cores=[3,4]
cores=range(corenom)
folder_name='./Scheduler_asynchronous_overheadincluded_allmethods/R16022024-121839'
AverageRT_fn="/AverageRTs_Slow"
WorstRT_fn="/WorstRTs_Slow"
CountDM_fn="/DeadlineMisses_Slow"
ScenarioDM_fn="/FailedScenarios_Slow"
AverageRT_Pertask_fn="/AverageRTPerTask"

titles=['LPIAsyncComRM','LPIZeroAsyncComRM','RodriguezRM','RodriguezNPRM','WangRM','WangNPRM','DelayWcetRM','DelayWcetNPRM','WCRTRM']+['LPIAsyncComEDF','LPIZeroAsyncComEDF','RodriguezEDF','RodriguezNPEDF','WangEDF','WangNPEDF','DelayWcetEDF','DelayWcetNPEDF','WCRTEDF']

filenames=['LPIAsyncComResponseTimes','LPIZeroAsyncComResponseTimes','RodriguezResponseTimes','RodriguezNPResponseTimes','WangResponseTimes','WangNPResponseTimes','DelayWCETResponseTimes','DelayWCETNPResponseTimes','WCRTResponseTimes']+['LPIAsyncComEDFResponseTimes','LPIZeroAsyncComEDFResponseTimes','RodriguezEDFResponseTimes','RodriguezNPEDFResponseTimes','WangEDFResponseTimes','WangNPEDFResponseTimes','DelayWCETEDFResponseTimes','DelayWCETNPEDFResponseTimes','WCRTEDFResponseTimes']

averageRTs=[[] for i in range(len(filenames))]

averageAverageRTs=[[] for i in range(len(filenames))]
worstRTs=[[] for i in range(len(filenames))]

averageAverageNormalizedRTs=[[] for i in range(len(filenames))]
worstNormalizedRTs=[[] for i in range(len(filenames))]

sampleDMCounts=[[] for i in range(len(filenames))]
averageDMCounts=[[] for i in range(len(filenames))]

# titles=['CritixEDF','RodriguezEDF','WangEDF','DelayWcetEDF']
# filenames=['AminEDFResponseTimes','RodriguezEDFResponseTimes','WangEDFResponseTimes','DelayWCETEDFResponseTimes']
# filenames=['AminResponseTimes','AminAttackResponseTimes','RodriguezResponseTimes','WangResponseTimes','DelayWCETResponseTimes','AminEDFResponseTimes','AminAttackEDFResponseTimes','RodriguezEDFResponseTimes','WangEDFResponseTimes','DelayWCETEDFResponseTimes']
for u in UVs:
    RTcount=[0 for f in filenames]
    RTsum=[0 for f in filenames]
    RTDMcount=[0 for f in filenames]
    DMScenariocount=[0 for f in filenames]
    AvgRTperTasks=[[0 for x in range(tasknum)] for i in range(len(filenames))]
    normidRM=8
    normidEDF=17

    WRTsum=[0 for f in filenames]

    for s in range(samplenom):
        print(s)
        subfolder="/U"+str(u)+"/"+"S"+str(s)
        analysis=[]
        resdata=[[] for x in range(len(filenames))]
        for i in range(len(filenames)):
            analysis.append(Analysis(corenum=corenom))
            analysis[i].get_tasks(folder_name+subfolder+"/tasks")
            analysis[i].get_responsetime(folder_name+subfolder+"/"+filenames[i])

            RTs=analysis[i].flattenResponseTime(cores)

            WRTsum[i]+= max(RTs)
            RTsum[i]+= sum(RTs)
            RTcount[i]+= len(RTs)
            dmcount=analysis[i].countDeadlineMisses(cores)
            RTDMcount[i]+= dmcount
            if(dmcount>0):
                DMScenariocount[i]+=1
            
        SumRTperTasks=[[0 for x in range(tasknum)] for i in range(len(filenames))]
        SumJobsperTasks=[[0 for x in range(tasknum)] for i in range(len(filenames))]
        for i in range(len(filenames)):
            for t in range(analysis[i].tasknum):
                for c in range(analysis[i].corenum):
                    if(i<=normidRM):
                        SumRTperTasks[i][t]+= sum([i / j if j != 0 else 0 for i, j in zip(analysis[i].response_times[c][t],  analysis[normidRM].response_times[c][t])])
                        SumJobsperTasks[i][t]+=sum(1 for element in analysis[normidRM].response_times[c][t] if element != 0)#length of non-zero
                    else:
                        SumRTperTasks[i][t]+= sum([i / j if j != 0 else 0 for i, j in zip(analysis[i].response_times[c][t],  analysis[normidEDF].response_times[c][t])])
                        SumJobsperTasks[i][t]+=sum(1 for element in analysis[normidEDF].response_times[c][t] if element != 0)#length of non-zero
                AvgRTperTasks[i][t]+=((SumRTperTasks[i][t]/SumJobsperTasks[i][t]))/samplenom
       
    for i in range(len(filenames)):
        averageRTs[i].append((RTsum[i]/RTcount[i])/regulator)
        averageDMCounts[i].append(RTDMcount[i]/samplenom)
        worstRTs[i].append((WRTsum[i]/samplenom)/regulator)
        ScenarioDMCount[i].append(DMScenariocount[i])

    writeExelByRow(folder_name+AverageRT_fn,['Ubounds']+titles,[UVs]+averageRTs)
    writeExelByRow(folder_name+WorstRT_fn,['Ubounds']+titles,[UVs]+worstRTs)
    writeExelByRow(folder_name+CountDM_fn,['Ubounds']+titles,[UVs]+averageDMCounts)
    writeExelByRow(folder_name+ScenarioDM_fn,['Ubounds']+titles,[UVs]+ScenarioDMCount)
    writeExelByRow(folder_name+AverageRT_Pertask_fn+str(u),['taskid']+titles,[[i for i in range(100)]]+AvgRTperTasks)

# Mplot.show()
# plot =PlotColumns(data,titles)
# plot.heatmapplot(anot=False,percent=True)
# plot.histplot(yticks=0.04)
# plot.boxplot(samplenom=1000)
# plot.violinplot(samplenom=1000)
# plot.stripplot(samplenom=1000)
# plot.densityplot(samplenom=1000)
# plot.scatterplot(samplenom=1000)
# plot.show()
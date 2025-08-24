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

# UVs=[0.9] # list of utilizations
UVs=[0.9,0.8,0.7,0.6,0.5,0.4,0.3,0.2,0.1] # list of utilizations
regulator=10 # should be set to the same regulator that is assigned during the measurments
tasknom=100 # number of tasks
corenom=5 # number of nodes
samplenom=100 # number of tasksets
cats=[[0],[4]] # set of nodes that we want to get their response time separately
cat_titles=["fast","slow"] # title for the sets of nodes
folder_name='./Scheduler_asynchronous_overheadincluded_allmethods/R16022024-121839' # the folder of the response time results

titles=['LPIAsyncComRM','LPIZeroAsyncComRM','RodriguezRM','RodriguezNPRM','WangRM','WangNPRM','DelayWcetRM','DelayWcetNPRM','WCRTRM']+['LPIAsyncComEDF','LPIZeroAsyncComEDF','RodriguezEDF','RodriguezNPEDF','WangEDF','WangNPEDF','DelayWcetEDF','DelayWcetNPEDF','WCRTEDF']

filenames=['LPIAsyncComResponseTimes','LPIZeroAsyncComResponseTimes','RodriguezResponseTimes','RodriguezNPResponseTimes','WangResponseTimes','WangNPResponseTimes','DelayWCETResponseTimes','DelayWCETNPResponseTimes','WCRTResponseTimes']+['LPIAsyncComEDFResponseTimes','LPIZeroAsyncComEDFResponseTimes','RodriguezEDFResponseTimes','RodriguezNPEDFResponseTimes','WangEDFResponseTimes','WangNPEDFResponseTimes','DelayWCETEDFResponseTimes','DelayWCETNPEDFResponseTimes','WCRTEDFResponseTimes']

averageRTs=[[[] for i in range(len(filenames))] for cat in cats]

averageAverageRTs=[[[] for i in range(len(filenames))] for cat in cats]
worstRTs=[[] for i in range(len(filenames))]

averageAverageNormalizedRTs=[[[] for i in range(len(filenames))] for cat in cats]
worstNormalizedRTs=[[[] for i in range(len(filenames))] for cat in cats]

sampleDMCounts=[[] for i in range(len(filenames))]
averageDMCounts=[[] for i in range(len(filenames))]

# titles=['CritixEDF','RodriguezEDF','WangEDF','DelayWcetEDF']
# filenames=['AminEDFResponseTimes','RodriguezEDFResponseTimes','WangEDFResponseTimes','DelayWCETEDFResponseTimes']
# filenames=['AminResponseTimes','AminAttackResponseTimes','RodriguezResponseTimes','WangResponseTimes','DelayWCETResponseTimes','AminEDFResponseTimes','AminAttackEDFResponseTimes','RodriguezEDFResponseTimes','WangEDFResponseTimes','DelayWCETEDFResponseTimes']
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

    for s in range(samplenom):
        print(s)
        subfolder="/U"+str(u)+"/"+"S"+str(s)
        analysis=[]
        for i in range(len(filenames)):
            analysis.append(Analysis(corenum=corenom))
            analysis[i].get_tasks(folder_name+subfolder+"/tasks")
            analysis[i].get_responsetime(folder_name+subfolder+"/"+filenames[i])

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
            writeExelByRow(folder_name+"/TaskAverageRTs"+str(u)+"_"+cat_titles[catid],['taskid']+titles,[[i for i in range(tasknom)]]+Ave_ART_pertask[catid])
            writeExelByRow(folder_name+"/TaskWorstRTs"+str(u)+"_"+cat_titles[catid],['taskid']+titles,[[i for i in range(tasknom)]]+Ave_WRT_pertask[catid])
            writeExelByRow(folder_name+"/TaskAverageNormalizedRTs"+str(u)+"_"+cat_titles[catid],['taskid']+titles,[[i for i in range(tasknom)]]+Ave_normalized_ART_pertask[catid])
            writeExelByRow(folder_name+"/TaskWorstNormalizedRTs"+str(u)+"_"+cat_titles[catid],['taskid']+titles,[[i for i in range(tasknom)]]+Ave_normalized_WRT_pertask[catid])

            worstRTs[i].append((sum_WRT[catid][i]/samplenom)/regulator)
            averageAverageRTs[i].append((sum_ART[catid][i]/samplenom)/regulator)
            sampleDMCounts[i].append(DMScenariocount[catid][i])

            worstNormalizedRTs[i].append(sum_Normalized_WRT[catid][i]/samplenom)
            averageAverageNormalizedRTs[i].append(sum_Normalized_ART[catid][i]/samplenom)    

            averageRTs[i].append((RTsum[catid][i]/RTcount[catid][i])/regulator)
            averageDMCounts[i].append(RTDMcount[catid][i]/samplenom)
            print(filenames[i],' ',averageRTs[i])


        writeExelByRow(folder_name+"/AverageAverageRTs"+"_"+cat_titles[catid],['Ubounds']+titles,[UVs]+averageAverageRTs)
        writeExelByRow(folder_name+"/AverageWorstRTs"+"_"+cat_titles[catid],['Ubounds']+titles,[UVs]+averageAverageRTs)
        writeExelByRow(folder_name+"/FailedSamples"+"_"+cat_titles[catid],['Ubounds']+titles,[UVs]+sampleDMCounts)

        writeExelByRow(folder_name+"/AverageAverageNormalizedRTs"+"_"+cat_titles[catid],['Ubounds']+titles,[UVs]+averageAverageNormalizedRTs)
        writeExelByRow(folder_name+"/AverageWorstNormalizedRTs"+"_"+cat_titles[catid],['Ubounds']+titles,[UVs]+worstNormalizedRTs)

        writeExelByRow(folder_name+"/AverageRTs"+"_"+cat_titles[catid],['Ubounds']+titles,[UVs]+averageRTs)
        writeExelByRow(folder_name+"/DeadlineMisses"+"_"+cat_titles[catid],['Ubounds']+titles,[UVs]+averageDMCounts)





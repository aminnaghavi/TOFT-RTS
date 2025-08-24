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

PLOT=False
UVs=[0.9]
corenom=3
tasknum=100
samplenom=10
extra=False
cores=range(corenom)
folder_name='Results_for_Paper/Computational_Overhead/R30092023-183429/U0.9'
# titles=['CritixRM','CritixAttackRM','RodriguezRM','WangRM','DelayWcetRM','CritixEDF','CritixAttackEDF','RodriguezEDF','WangEDF','DelayWcetEDF']
# filenames=['AminResponseTimes','AminAttackResponseTimes','RodriguezResponseTimes','WangResponseTimes','DelayWCETResponseTimes','AminEDFResponseTimes','AminAttackEDFResponseTimes','RodriguezEDFResponseTimes','WangEDFResponseTimes','DelayWCETEDFResponseTimes']
filename='LPIAgreementO'
outname="Agreement99"
# filenames=['AminResponseTimes','AminAttackResponseTimes','RodriguezResponseTimes','WangResponseTimes','DelayWCETResponseTimes','AminEDFResponseTimes','AminAttackEDFResponseTimes','RodriguezEDFResponseTimes','WangEDFResponseTimes','DelayWCETEDFResponseTimes']
overheads_data=[]
imminenttasksnum_data=[]
queuetasks_data=[]
taskschunks_data=[]
queuechunks_data=[]
if extra:
    events_ddata=[]
    event_end_ddata=[]
for s in range(samplenom):
    print(s)
    subfolder="S"+str(s)
    
    analysis=Analysis()

    overheads,imminenttasksnum,queuetasks,taskschunks,queuechunks=analysis.getOverheads(folder_name+"/"+subfolder+"/"+filename)
    queuetasks_data+=queuetasks
    imminenttasksnum_data+=imminenttasksnum
    overheads_data+=overheads
    taskschunks_data+=taskschunks
    queuechunks_data+=queuechunks

print(len(overheads_data))
data=[overheads_data,imminenttasksnum_data,queuetasks_data,taskschunks_data,queuechunks_data]
titles=['Overhead(ns)','Imminent Tasks','Queue Tasks','Task Chunks','Queue Chunks']
plot2=PlotAxes(data=data,titles=titles)
plotnonzero=PlotAxes(df=plot2.removeVals('Queue Tasks',[0]))
plotzero=PlotAxes(df=plot2.removeDataFrame(plotnonzero.pda))

plotimminentfixed=PlotAxes(df=plotnonzero.findVals('Imminent Tasks',range(0,tasknum)))
if(~PLOT):
    plotnonzero.printPrecentile(folder_name+'/'+outname+'NonZeroOverhead_Precentile','Imminent Tasks','Overhead(ns)',0.99)
    plotnonzero.printConfidenceInterval(folder_name+'/'+outname+'NonZeroOverhead',column='Imminent Tasks')
    plotnonzero.printCountPlot(folder_name+'/'+outname+'NonZeroCounts','Imminent Tasks')
    # plotzero.printConfidenceInterval(folder_name+'/'+outname+'ZeroOverhead',column='Imminent Tasks')
    # plotzero.printCountPlot(folder_name+'/'+outname+'ZeroCounts','Imminent Tasks')
    plotnonzero.printConfidenceInterval(folder_name+'/'+outname+'NonZero_TasksQueue_Imminent',column='Imminent Tasks',value='Task Chunks',pivot='median')
    plotimminentfixed.printCountPlot(folder_name+'/'+outname+'Counts_QueueTasks','Queue Tasks')
    plotimminentfixed.printConfidenceInterval(folder_name+'/'+outname+'Overhead_QueueTasks',column='Queue Tasks')
    plotimminentfixed.printCountPlot(folder_name+'/'+outname+'Counts_TaskChunks','Task Chunks')
    plotimminentfixed.printConfidenceInterval(folder_name+'/'+outname+'Overhead_TaskChunks',column='Task Chunks')
# else:
#     # plot2.removeVals('Cumulative HP Progress',[0])
#     # plot2.removeVals('Ready jobs',[0,1])
    
#     plot2.plotMinAveMax('Imminent Tasks','Overhead(ns)')
#     # plot2.plotValueCountBar('Imminent Tasks','Ready jobs',[0,1],new=True,shift=-0.2,width=0.4)
#     # plot2.plotValueCountBar('Imminent Tasks','Ready jobs',range(2,tasknum),new=False,shift=0.2,width=0.4)
#     plot2.countplot('Imminent Tasks',normalize=False)
#     # plot2.countplotCondition('Imminent Tasks',normalize=False)
#     xticks=5
#     # yticks=200
#     plot2.boxplot('Ready jobs','Overhead(ns)',x_range=tasknum,xticks=xticks,x_title='Number of executed jobs ahead of slowest replica')
#     plot2.boxplot('Imminent Tasks','Overhead(ns)',x_range=tasknum,xticks=xticks,x_title='Number of imminnent tasks')
#     # plot2.boxplot('Imminent HP tasks','Overhead(ns)',x_range=tasknum,xticks=xticks,x_title='Number of imminnent Higher Priority tasks')

#     plotnonzero.boxplot('Ready jobs','Overhead(ns)',x_range=tasknum,xticks=xticks,x_title='Number of executed jobs ahead of slowest replica')
#     plotnonzero.boxplot('Imminent Tasks','Overhead(ns)',x_range=tasknum,xticks=xticks,x_title='Number of imminnent tasks')

#     plotzero.boxplot('Ready jobs','Overhead(ns)',x_range=tasknum,xticks=xticks,x_title='Number of executed jobs ahead of slowest replica')
#     plotzero.boxplot('Imminent Tasks','Overhead(ns)',x_range=tasknum,xticks=xticks,x_title='Number of imminnent tasks')

#     plotnonzero.plotMinAveMax('Imminent Tasks','Overhead(ns)',funcs=['min','mean','max'],labels=['non-zero overhead minimum','non-zero overhead average','non-zero overhead maximum'],new=True)
#     plotzero.plotMinAveMax('Imminent Tasks','Overhead(ns)',funcs=['min','mean','max'],labels=['zero overhead minimum','zero overhead average','zero overhead maximum'],new=False)

#     plotnonzero.plotMinAveMax('Imminent Tasks','Overhead(ns)',funcs=['mean'],labels=['non-zero overhead average'],new=True)
#     plotzero.plotMinAveMax('Imminent Tasks','Overhead(ns)',funcs=['mean'],labels=['zero overhead average'],new=False)

#     plotnonzero.countplot('Imminent Tasks',kind='line',new=True,label='non-zero overhead')
#     plotzero.countplot('Imminent Tasks',kind='line',new=False,label='zero overhead')

#     plotnonzero.plotConfidenceInterval('Imminent Tasks','Overhead(ns)',label='non-zero',pivot='mean',new=True)
#     plotzero.plotConfidenceInterval('Imminent Tasks','Overhead(ns)',label='zero',pivot='mean',new=False)

#     plotnonzero.plotConfidenceInterval('Imminent Tasks','Overhead(ns)',label='non-zero',pivot='median',new=True)
#     plotzero.plotConfidenceInterval('Imminent Tasks','Overhead(ns)',label='zero',pivot='median',new=False)

#     plotnonzero.plotConfidenceInterval('Imminent Tasks','Overhead(ns)',label='non-zero',pivot='mean',new=True)
#     plotnonzero.countplot('Imminent Tasks',kind='line',label='non-zero overhead',new=False,right=True)

#     plotzero.plotConfidenceInterval('Imminent Tasks','Overhead(ns)',label='zero',pivot='mean',new=True)
#     plotzero.countplot('Imminent Tasks',kind='line',label='non-zero overhead',new=False,right=True)

#     plotnonzero.boxplot('Imminent Tasks','Overhead(ns)',x_range=tasknum,xticks=xticks,x_title='Number of imminnent tasks')
#     plotnonzero.countplot('Imminent Tasks',kind='line',label='Number of occurence non-zero',new=False,right=True)
#     plotzero.countplot('Imminent Tasks',kind='line',label='Number of occurence zero',new=False,mixlegends=True)

#     plotnonzero.plotConfidenceInterval('Imminent Tasks','Overhead(ns)',label='non-zero',pivot='mean',new=True)
#     plotnonzero.countplot('Imminent Tasks',kind='line',label='Number of occurence non-zero',new=False,right=True)
#     plotzero.countplot('Imminent Tasks',kind='line',label='Number of occurence zero',new=False,mixlegends=True)
#     plotimminentfixed.plotConfidenceInterval('Progress','Overhead(ns)',label='non-zero',pivot='mean',new=True)
#     # plotzero.countplot('Imminent Tasks',kind='line',label='non-zero overhead',new=False,color=True)
#     # plot2.stripplot('Imminent Tasks','Overhead(ns)',samplenom=10000)
#     # plot2.heatmap('Imminent Tasks','Overhead(ns)',samplenom=1000)
#     # plot2.scatterplot3D('Ready jobs',"Imminent Tasks",'Overhead(ns)',samplenom=1000)
#     # plot2.surfaceplot3D('Ready jobs',"Imminent Tasks",'Overhead(ns)',samplenom=10000)
#     # plot2.heatmapplotMean('Ready jobs','Imminent Tasks','Overhead(ns)')
#     # plot2.surfaceplotMean3D('Ready jobs','Imminent Tasks','Overhead(ns)')
#     # plot2.barplotMean3D('Ready jobs',"Imminent Tasks",'Overhead(ns)')

#     plot2.show()

#     # plot3=PlotColumns(data,titles)
#     # plot3.getCounts()

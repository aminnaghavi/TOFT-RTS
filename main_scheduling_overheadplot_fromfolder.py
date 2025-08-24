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
samplenom=100
extra=False
cores=range(corenom)
folder_name='Results_for_Paper/Computational_Overhead/R29072023-072346/U0.9'
# titles=['CritixRM','CritixAttackRM','RodriguezRM','WangRM','DelayWcetRM','CritixEDF','CritixAttackEDF','RodriguezEDF','WangEDF','DelayWcetEDF']
# filenames=['AminResponseTimes','AminAttackResponseTimes','RodriguezResponseTimes','WangResponseTimes','DelayWCETResponseTimes','AminEDFResponseTimes','AminAttackEDFResponseTimes','RodriguezEDFResponseTimes','WangEDFResponseTimes','DelayWCETEDFResponseTimes']
filename='LPISchedulingO'
# filenames=['AminResponseTimes','AminAttackResponseTimes','RodriguezResponseTimes','WangResponseTimes','DelayWCETResponseTimes','AminEDFResponseTimes','AminAttackEDFResponseTimes','RodriguezEDFResponseTimes','WangEDFResponseTimes','DelayWCETEDFResponseTimes']
overheads_data=[]
imminenttasksnum_data=[]
readyjobsnum_data=[]
progress_data=[]
aheadmax_data=[]
if extra:
    events_ddata=[]
    event_end_ddata=[]
for s in range(samplenom):
    print(s)
    subfolder="S"+str(s)
    
    analysis=Analysis()

    overheads,imminenttasksnum,progress,readyjobsnum,aheadmax=analysis.getOverheads(folder_name+"/"+subfolder+"/"+filename)
    readyjobsnum_data+=readyjobsnum
    imminenttasksnum_data+=imminenttasksnum
    overheads_data+=overheads
    progress_data+=progress
    aheadmax_data+=aheadmax
print(len(overheads_data))
data=[overheads_data,imminenttasksnum_data,progress_data,readyjobsnum_data,aheadmax_data]
titles=['Overhead(ns)','Imminent tasks','Progress','Ready jobs','Ahead of max']
plot2=PlotAxes(data=data,titles=titles)
plotnonzero=PlotAxes(df=plot2.findVals('Ahead of max',range(0,10000)))
plotnonzero.pda=plotnonzero.removeVals('Ready jobs',[0])
plotzero=PlotAxes(df=plot2.removeDataFrame(plotnonzero.pda))

plotimminentfixed=PlotAxes(df=plotnonzero.findVals('Imminent tasks',range(0,tasknum)))
if(~PLOT):
    plotnonzero.printPrecentile(folder_name+'/'+'SchedulingNonZeroOverhead_Precentile','Imminent tasks','Overhead(ns)',0.999)
    plotnonzero.printConfidenceInterval(folder_name+'/'+'SchedulingNonZeroOverhead',column='Imminent tasks')
    plotnonzero.printCountPlot(folder_name+'/'+'SchedulingNonZeroCounts','Imminent tasks')
    plotzero.printConfidenceInterval(folder_name+'/'+'SchedulingZeroOverhead',column='Imminent tasks')
    plotzero.printCountPlot(folder_name+'/'+'SchedulingZeroCounts','Imminent tasks')
    plotnonzero.printConfidenceInterval(folder_name+'/'+'SchedulingNonZero_Ready_Imminent',column='Imminent tasks',value='Ready jobs',pivot='median')
    plotnonzero.printConfidenceInterval(folder_name+'/'+'SchedulingNonZero_Cumulative_Imminent',column='Imminent tasks',value='Progress',pivot='median')
    plotimminentfixed.printCountPlot(folder_name+'/'+'SchedulingCounts_ReadyJobs','Ready jobs')
    plotimminentfixed.printConfidenceInterval(folder_name+'/'+'SchedulingOverhead_Readyjobs',column='Ready jobs')
    plotimminentfixed.printCountPlot(folder_name+'/'+'SchedulingCounts_Progress','Progress')
    plotimminentfixed.printConfidenceInterval(folder_name+'/'+'SchedulingOverhead_Progress',column='Progress')
else:
    # plot2.removeVals('Cumulative HP Progress',[0])
    # plot2.removeVals('Ready jobs',[0,1])
    
    plot2.plotMinAveMax('Imminent tasks','Overhead(ns)')
    # plot2.plotValueCountBar('Imminent tasks','Ready jobs',[0,1],new=True,shift=-0.2,width=0.4)
    # plot2.plotValueCountBar('Imminent tasks','Ready jobs',range(2,tasknum),new=False,shift=0.2,width=0.4)
    plot2.countplot('Imminent tasks',normalize=False)
    # plot2.countplotCondition('Imminent tasks',normalize=False)
    plot2.stripplot('Imminent HP tasks','Overhead(ns)',samplenom=10000)
    xticks=5
    # yticks=200
    plot2.boxplot('Ready jobs','Overhead(ns)',x_range=tasknum,xticks=xticks,x_title='Number of executed jobs ahead of slowest replica')
    plot2.boxplot('Imminent tasks','Overhead(ns)',x_range=tasknum,xticks=xticks,x_title='Number of imminnent tasks')
    # plot2.boxplot('Imminent HP tasks','Overhead(ns)',x_range=tasknum,xticks=xticks,x_title='Number of imminnent Higher Priority tasks')

    plotnonzero.boxplot('Ready jobs','Overhead(ns)',x_range=tasknum,xticks=xticks,x_title='Number of executed jobs ahead of slowest replica')
    plotnonzero.boxplot('Imminent tasks','Overhead(ns)',x_range=tasknum,xticks=xticks,x_title='Number of imminnent tasks')

    plotzero.boxplot('Ready jobs','Overhead(ns)',x_range=tasknum,xticks=xticks,x_title='Number of executed jobs ahead of slowest replica')
    plotzero.boxplot('Imminent tasks','Overhead(ns)',x_range=tasknum,xticks=xticks,x_title='Number of imminnent tasks')

    plotnonzero.plotMinAveMax('Imminent tasks','Overhead(ns)',funcs=['min','mean','max'],labels=['non-zero overhead minimum','non-zero overhead average','non-zero overhead maximum'],new=True)
    plotzero.plotMinAveMax('Imminent tasks','Overhead(ns)',funcs=['min','mean','max'],labels=['zero overhead minimum','zero overhead average','zero overhead maximum'],new=False)

    plotnonzero.plotMinAveMax('Imminent tasks','Overhead(ns)',funcs=['mean'],labels=['non-zero overhead average'],new=True)
    plotzero.plotMinAveMax('Imminent tasks','Overhead(ns)',funcs=['mean'],labels=['zero overhead average'],new=False)

    plotnonzero.countplot('Imminent tasks',kind='line',new=True,label='non-zero overhead')
    plotzero.countplot('Imminent tasks',kind='line',new=False,label='zero overhead')

    plotnonzero.plotConfidenceInterval('Imminent tasks','Overhead(ns)',label='non-zero',pivot='mean',new=True)
    plotzero.plotConfidenceInterval('Imminent tasks','Overhead(ns)',label='zero',pivot='mean',new=False)

    plotnonzero.plotConfidenceInterval('Imminent tasks','Overhead(ns)',label='non-zero',pivot='median',new=True)
    plotzero.plotConfidenceInterval('Imminent tasks','Overhead(ns)',label='zero',pivot='median',new=False)

    plotnonzero.plotConfidenceInterval('Imminent tasks','Overhead(ns)',label='non-zero',pivot='mean',new=True)
    plotnonzero.countplot('Imminent tasks',kind='line',label='non-zero overhead',new=False,right=True)

    plotzero.plotConfidenceInterval('Imminent tasks','Overhead(ns)',label='zero',pivot='mean',new=True)
    plotzero.countplot('Imminent tasks',kind='line',label='non-zero overhead',new=False,right=True)

    plotnonzero.boxplot('Imminent tasks','Overhead(ns)',x_range=tasknum,xticks=xticks,x_title='Number of imminnent tasks')
    plotnonzero.countplot('Imminent tasks',kind='line',label='Number of occurence non-zero',new=False,right=True)
    plotzero.countplot('Imminent tasks',kind='line',label='Number of occurence zero',new=False,mixlegends=True)

    plotnonzero.plotConfidenceInterval('Imminent tasks','Overhead(ns)',label='non-zero',pivot='mean',new=True)
    plotnonzero.countplot('Imminent tasks',kind='line',label='Number of occurence non-zero',new=False,right=True)
    plotzero.countplot('Imminent tasks',kind='line',label='Number of occurence zero',new=False,mixlegends=True)
    plotimminentfixed.plotConfidenceInterval('Progress','Overhead(ns)',label='non-zero',pivot='mean',new=True)
    # plotzero.countplot('Imminent tasks',kind='line',label='non-zero overhead',new=False,color=True)
    # plot2.stripplot('Imminent tasks','Overhead(ns)',samplenom=10000)
    # plot2.heatmap('Imminent tasks','Overhead(ns)',samplenom=1000)
    # plot2.scatterplot3D('Ready jobs',"Imminent tasks",'Overhead(ns)',samplenom=1000)
    # plot2.surfaceplot3D('Ready jobs',"Imminent tasks",'Overhead(ns)',samplenom=10000)
    # plot2.heatmapplotMean('Ready jobs','Imminent tasks','Overhead(ns)')
    # plot2.surfaceplotMean3D('Ready jobs','Imminent tasks','Overhead(ns)')
    # plot2.barplotMean3D('Ready jobs',"Imminent tasks",'Overhead(ns)')

    plot2.show()

    # plot3=PlotColumns(data,titles)
    # plot3.getCounts()

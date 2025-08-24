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
corenom=5
samplenom=100
cores=range(corenom)
folder_name='./Scheduler_asynchronous_overheadincluded_allmethods/R10102023-134513'

# titles=['CritixRM','RodriguezRM','WangRM','DelayWcetRM']
# filenames=['AminResponseTimes','RodriguezResponseTimes','WangResponseTimes','DelayWCETResponseTimes']

titles=['LPIAsyncComRM','LPIZeroAsyncComRM','RodriguezRM','RodriguezNPRM','WangRM','WangNPRM','DelayWcetRM','DelayWcetNPRM','WCRTRM']+['LPIAsyncComEDF','LPIZeroAsyncComEDF','RodriguezEDF','RodriguezNPEDF','WangEDF','WangNPEDF','DelayWcetEDF','DelayWcetNPEDF','WCRTEDF']

filenames=['LPIAsyncComResponseTimes','LPIZeroAsyncComResponseTimes','RodriguezResponseTimes','RodriguezNPResponseTimes','WangResponseTimes','WangNPResponseTimes','DelayWCETResponseTimes','DelayWCETNPResponseTimes','WCRTResponseTimes']+['LPIAsyncComEDFResponseTimes','LPIZeroAsyncComEDFResponseTimes','RodriguezEDFResponseTimes','RodriguezNPEDFResponseTimes','WangEDFResponseTimes','WangNPEDFResponseTimes','DelayWCETEDFResponseTimes','DelayWCETNPEDFResponseTimes','WCRTEDFResponseTimes']

data=[]
for u in UVs:
    resdata=[[] for x in range(len(filenames))]
    for s in range(samplenom):
        print(s)
        subfolder="/U"+str(u)+"/"+"S"+str(s)
        
        analysis=[]
        for i in range(len(filenames)):
            analysis.append(Analysis(corenum=corenom))
            analysis[-1].get_tasks(folder_name+subfolder+"/tasks")
            analysis[-1].get_responsetime(folder_name+subfolder+"/"+filenames[i])
            analysis[-1].normalizeByDeadline()
            resdata[i]+= analysis[-1].flattenResponseTime(cores)

    data.append(resdata)
    plot=PlotColumns(resdata,titles)
    # plot.getCounts()
    # plot.heatmapplot()
    # plot.densityplot(samplenom=100000)
    plot.stepplot(fill=False,type="poly",binwidth=0.001)

plot.show()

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
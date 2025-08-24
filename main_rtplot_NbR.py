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
cores=range(corenom)
samplenom=10

folder_name='Results_For_Paper/ResponseTime/5_3f2s/R12102022-154501'
# titles=['CritixRM','CritixAttackRM','RodriguezRM','WangRM','DelayWcetRM','CritixEDF','CritixAttackEDF','RodriguezEDF','WangEDF','DelayWcetEDF']
# titles=['CritixRM','DelayWcetRM','CritixEDF','DelayWcetEDF']
titles=['CritixRM','RodriguezRM','WangRM','DelayWcetRM']
filenames=['AminResponseTimes','RodriguezResponseTimes','WangResponseTimes','DelayWCETResponseTimes']
fileWCRTRM='WCRTResponseTimes'
fileWCRTEDF='WCRTEDFResponseTimes'
# filenamesRM=['AminResponseTimes','AminAttackResponseTimes','RodriguezResponseTimes','WangResponseTimes','DelayWCETResponseTimes']
# filenamesEDF=['AminEDFResponseTimes','AminAttackEDFResponseTimes','RodriguezEDFResponseTimes','WangEDFResponseTimes','DelayWCETEDFResponseTimes']
filenamesRM=['AminResponseTimes','RodriguezResponseTimes','WangResponseTimes','DelayWCETResponseTimes']
filenamesEDF=[]
data=[]
for u in UVs:
    resdata=[[] for x in range(len(filenamesRM)+len(filenamesEDF))]
    for s in range(samplenom):
        subfolder="/U"+str(u)+"/"+"S"+str(s)
        
        WCRT=Analysis(corenum=corenom)
        WCRT.get_tasks(folder_name+subfolder+"/tasks")
        res_WCRTRM=WCRT.get_responsetime(folder_name+subfolder+"/"+fileWCRTRM)
        analysis=[]
        for i in range(len(filenamesRM)):
            analysis.append(Analysis(TS=WCRT.TS,corenum=corenom,tasknum=WCRT.tasknum))
            analysis[-1].get_responsetime(folder_name+subfolder+"/"+filenamesRM[i])
            analysis[-1].normalizeByWCRT(res_WCRTRM)
            resdata[i]+= analysis[-1].flattenResponseTime(cores)

        res_WCRTEDF=WCRT.get_responsetime(folder_name+subfolder+"/"+fileWCRTEDF)
        for i in range(len(filenamesEDF)):
            analysis.append(Analysis(TS=WCRT.TS,corenum=corenom,tasknum=WCRT.tasknum))
            analysis[-1].get_responsetime(folder_name+subfolder+"/"+filenamesEDF[i])
            analysis[-1].normalizeByWCRT(res_WCRTEDF)
            resdata[len(filenamesRM)+i]+= analysis[-1].flattenResponseTime(cores)

    data.append(resdata)
    plot=PlotColumns(resdata,titles)
    # plot.getCounts()
    # plot.heatmapplot()
    plot.densityplot(samplenom=1000)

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
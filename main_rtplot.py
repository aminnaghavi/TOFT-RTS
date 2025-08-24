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

UVs=[0.8,0.9]
corenom=3
samplenom=3
tasknom=100
NRT=np.arange(0.0,2.01,0.01)
minnumjobs=10
release_probability=1
prmincmaxratio=2
folder_name='R26072022-161811'
AET_mius=[0,0.4,1] # 0 is bcet 1 is wcet
AET_Sigmas=[0,0.3,0] #0 is narrow 1 is wide

Cmin=100
Cmax=1000000
bcetratio=0.2
try:
    os.mkdir("Scheduler_attack/"+folder_name)
except:
    pass

data=[]
for u in UVs:
    Amin_resdata=[]
    AminAttack_resdata=[]
    Rodriguez_resdata=[]
    Wang_resdata=[]
    Wcet_resdata=[]
    AminEDF_resdata=[]
    AminAttackEDF_resdata=[]
    RodriguezEDF_resdata=[]
    WangEDF_resdata=[]
    WcetEDF_resdata=[]
    for s in range(samplenom):
        subfolder="/U"+str(u)+"/"+"S"+str(s)
        Amin_resdata=[]
        AminAttack_resdata=[]
        Rodriguez_resdata=[]
        Wang_resdata=[]
        Wcet_resdata=[]
        AminEDF_resdata=[]
        AminAttackEDF_resdata=[]
        RodriguezEDF_resdata=[]
        WangEDF_resdata=[]
        WcetEDF_resdata=[]

        Amin = Analysis(corenum=corenom)
        Amin.get_tasks("Scheduler_attack/"+folder_name+subfolder+"/tasks")
        
        AminAttack = Analysis(TS=Amin.TS, corenum=corenom)
        Rodriguez = Analysis(TS=Amin.TS, corenum=corenom)
        Wang = Analysis(TS=Amin.TS, corenum=corenom)
        Wcet = Analysis(TS=Amin.TS, corenum=corenom)
        
        AminEDF= Analysis(TS=Amin.TS, corenum=corenom)
        AminAttackEDF = Analysis(TS=Amin.TS, corenum=corenom)
        RodriguezEDF= Analysis(TS=Amin.TS, corenum=corenom)
        WangEDF= Analysis(TS=Amin.TS, corenum=corenom)
        WcetEDF= Analysis(TS=Amin.TS, corenum=corenom)

        Amin.get_responsetime("Scheduler_attack/"+folder_name+subfolder+"/AminResponseTimes")
        AminAttack.get_responsetime("Scheduler_attack/"+folder_name+subfolder+"/AminAttackResponseTimes")
        Rodriguez.get_responsetime("Scheduler_attack/"+folder_name+subfolder+"/RodriguezResponseTimes")
        Wang.get_responsetime("Scheduler_attack/"+folder_name+subfolder+"/WangResponseTimes")
        Wcet.get_responsetime("Scheduler_attack/"+folder_name+subfolder+"/WcetResponseTimes")
        AminEDF.get_responsetime("Scheduler_attack/"+folder_name+subfolder+"/AminEDFResponseTimes")
        AminAttackEDF.get_responsetime("Scheduler_attack/"+folder_name+subfolder+"/AminAttackEDFResponseTimes")
        RodriguezEDF.get_responsetime("Scheduler_attack/"+folder_name+subfolder+"/RodriguezResponseTimes")
        WangEDF.get_responsetime("Scheduler_attack/"+folder_name+subfolder+"/WangEDFResponseTimes")
        WcetEDF.get_responsetime("Scheduler_attack/"+folder_name+subfolder+"/WcetEDFResponseTimes")
        
        # Amin.normalizeByWCRT(Wcet.response_times)
        # Rodriguez.normalizeByWCRT(Wcet.response_times)

        # AminEDF.normalizeByWCRT(WcetEDF.response_times)
        # RodriguezEDF.normalizeByWCRT(WcetEDF.response_times)
        
        Amin.normalizeByDeadline()
        AminAttack.normalizeByDeadline()
        Rodriguez.normalizeByDeadline()
        Wang.normalizeByDeadline()
        Wcet.normalizeByDeadline()

        AminEDF.normalizeByDeadline()
        AminAttackEDF.normalizeByDeadline()
        RodriguezEDF.normalizeByDeadline()
        WangEDF.normalizeByDeadline()
        WcetEDF.normalizeByDeadline()


        Amin_resdata += Amin.flattenResponseTime()
        AminAttack_resdata += AminAttack.flattenResponseTime()
        Rodriguez_resdata += Rodriguez.flattenResponseTime()
        Wang_resdata += Wang.flattenResponseTime()
        Wcet_resdata += Wcet.flattenResponseTime()
        AminEDF_resdata += AminEDF.flattenResponseTime()
        AminAttackEDF_resdata += AminAttackEDF.flattenResponseTime()
        RodriguezEDF_resdata += RodriguezEDF.flattenResponseTime()
        WangEDF_resdata += WangEDF.flattenResponseTime()
        WcetEDF_resdata += WcetEDF.flattenResponseTime()

    data.append([Amin_resdata,
        AminAttack_resdata,
        Rodriguez_resdata,
        Wang_resdata,
        Wcet_resdata,
        AminEDF_resdata,
        AminAttackEDF_resdata,
        RodriguezEDF_resdata,
        WangEDF_resdata,
        WcetEDF_resdata
        ])

titles=['amin','aminattack','rodriguez','wang','wcet','aminEDF','aminattackEDF','rodriguezEDF','wangEDF','wcetEDF']

Mplot = MultiPlot(data,titles,UVs)
Mplot.getCounts()
Mplot.printCounts("Scheduler_attack/"+folder_name+"/Counts")
Mplot.heatmapplot()
Mplot.show()

# plot =PlotColumns(data,titles)
# plot.heatmapplot(anot=False,percent=True)
# plot.histplot(yticks=0.04)
# plot.boxplot(samplenom=1000)
# plot.violinplot(samplenom=1000)
# plot.stripplot(samplenom=1000)
# plot.densityplot(samplenom=1000)
# plot.scatterplot(samplenom=1000)
# plot.show()
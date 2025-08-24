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
corenom=3
samplenom=5
tasknom=100
NRT=np.arange(0.0,2.01,0.01)
minnumjobs=2
release_probability=1
prmincmaxratio=2
folder_name='responsetime'
AET_mius=[0,0.4,1] # 0 is bcet 1 is wcet
AET_Sigmas=[0,0.3,0] #0 is narrow 1 is wide

Cmin=1000
Cmax=1000000
bcetratio=0.2
try:
    os.mkdir("Scheduler_attack/"+folder_name)
except:
    pass

u=UVs[0]
# Creating dataset
s=0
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
while (s<samplenom):

    TS=TaskSet()
    TS.generateTasksFromFile(tasknom,u,"./ExecutionTimes.csv",priorities='RM',Cmin=Cmin,Cmax=Cmax,bcetratio=bcetratio,normalizewcets=True,Regulator=10,prmincmaxratio=prmincmaxratio)
    Sh=Schedulability(TS)
    if(Sh.checkSchedulabilityAminEDF() and Sh.checkSchedulabilityAminRM()):
        print("sample ",s)
        Ev=EventGenerator(TS.tasks,cnum=corenom)
        release_period=max(task.period for task in TS.tasks)*minnumjobs
        Ev.generateAllRandomJobs(0,release_period,[release_probability]*tasknom,mius=AET_mius,sigmas=AET_Sigmas)#with bcet
        TS.printToFile("Scheduler_attack/"+folder_name+"/tasks.csv")
        Ev.printToFile("Scheduler_attack/"+folder_name+"/jobs.csv")
        
        #RUN IT
        command_run = subprocess.call(['./Scheduler', '0', folder_name+"/"],cwd='./Scheduler_attack')
        #res = subprocess.Popen(['xls','-al','/home'],stdout=subprocess.PIPE);
        if command_run != 0:
            print ("There was a problem!")
            # continue

        Amin = Analysis(TS=TS,jobs=Ev.jobs)
        AminAttack = Analysis(TS=TS,jobs=Ev.jobs)
        Rodriguez = Analysis(TS=TS,jobs=Ev.jobs)
        Wang = Analysis(TS=TS,jobs=Ev.jobs)
        Wcet = Analysis(TS=TS,jobs=Ev.jobs)
        
        AminEDF= Analysis(TS=TS,jobs=Ev.jobs)
        AminAttackEDF = Analysis(TS=TS,jobs=Ev.jobs)
        RodriguezEDF= Analysis(TS=TS,jobs=Ev.jobs)
        WangEDF= Analysis(TS=TS,jobs=Ev.jobs)
        WcetEDF= Analysis(TS=TS,jobs=Ev.jobs)

        Amin.get_responsetime("Scheduler_attack/"+folder_name+"/timelineAmin")
        AminAttack.get_responsetime("Scheduler_attack/"+folder_name+"/timelineAminAttack")
        Rodriguez.get_responsetime("Scheduler_attack/"+folder_name+"/timelineRodriguez")
        Wang.get_responsetime("Scheduler_attack/"+folder_name+"/timelineWang")
        Wcet.get_responsetime("Scheduler_attack/"+folder_name+"/timelineWorstCase")

        AminEDF.get_responsetime("Scheduler_attack/"+folder_name+"/timelineAminEDF")
        AminAttackEDF.get_responsetime("Scheduler_attack/"+folder_name+"/timelineAminAttackEDF")
        RodriguezEDF.get_responsetime("Scheduler_attack/"+folder_name+"/timelineRodriguezEDF")
        WangEDF.get_responsetime("Scheduler_attack/"+folder_name+"/timelineWangEDF")
        WcetEDF.get_responsetime("Scheduler_attack/"+folder_name+"/timelineWorstCaseEDF")
        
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
        s+=1
titles=['amin','aminattack','rodriguez','wang','wcet','aminEDF','aminattackEDF','rodriguezEDF','wangEDF','wcetEDF']

data = [Amin_resdata,
        AminAttack_resdata,
        Rodriguez_resdata,
        Wang_resdata,
        Wcet_resdata,
        AminEDF_resdata,
        AminAttackEDF_resdata,
        RodriguezEDF_resdata,
        WangEDF_resdata,
        WcetEDF_resdata
        ]
plot =PlotColumns(data,titles)
plot.boxplot(samplenom=1000)
plot.violinplot(samplenom=1000)
plot.stripplot(samplenom=1000)
plot.densityplot(samplenom=1000)
plot.scatterplot(samplenom=1000)
plot.show()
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
u=UVs[0]
# Creating dataset
TS=TaskSet()
TS.generateTasksFromFile(tasknom,u,"./ExecutionTimes.csv",priorities='RM',Cmin=Cmin,Cmax=Cmax,bcetratio=bcetratio,normalizewcets=True,Regulator=10,prmincmaxratio=prmincmaxratio)
Sh=Schedulability(TS)
if(Sh.checkSchedulabilityAminEDF() and Sh.checkSchedulabilityAminRM()):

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
    
    titles=['amin','aminattack','rodriguez','wang','wcet','aminEDF','aminattackEDF','rodriguezEDF','wangEDF','wcetEDF']

    data = [Amin.flattenResponseTime(),
            AminAttack.flattenResponseTime(),
            Rodriguez.flattenResponseTime(),
            Wang.flattenResponseTime(),
            Wcet.flattenResponseTime(),
            AminEDF.flattenResponseTime(),
            AminAttackEDF.flattenResponseTime(),
            RodriguezEDF.flattenResponseTime(),
            WangEDF.flattenResponseTime(),
            WcetEDF.flattenResponseTime()
            ]
    plot =PlotColumns(data,titles)
    plot.heatmapplot(anot=False,percent=True)
    plot.histplot(yticks=0.04)
    plot.boxplot(samplenom=1000)
    plot.violinplot(samplenom=1000)
    plot.stripplot(samplenom=1000)
    plot.densityplot(samplenom=1000)
    plot.scatterplot(samplenom=1000)
    plot.show()
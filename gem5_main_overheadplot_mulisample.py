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
from gem5_getoverhead import *

# UVs=[0.1,0.2,0.3,0.4,0.5,0.6,0.7,0.8,0.9]
UVs=[0.9]
# UVs=[0.9]
AETdist='random' #or 'Normal'

corenom=3
samplenom=100
tasknom=100
numjobs=1000
release_probability=1
prmincmaxratio=2
prmaxcmaxratio=None
minaet=[0.2,0.2,0.2]
maxaet=[1,1,1]
# AET_mius=[0.3,0.3,0.3] # 0 is minaet*wcet 1 is maxaet*wcet
# AET_Sigmas=[0.5,0.5,0.5] #0 is narrow 1 is wide
AET_mius=None
AET_Sigmas=None

Cmin=1000
Cmax=1000000
bcetratio=0

now = datetime.now()
base_folder="Data/"
folder_name = now.strftime("R%d%m%Y-%H%M%S")
try:
    os.mkdir(base_folder+folder_name)
except:
    print("could not make the folder")
    pass
folder_name=base_folder+folder_name
u=UVs[0]
# Creating dataset
s=0
overheads_data=[]
imminenttasksnum_data=[]
readyjobsnum_data=[]
while (s<samplenom):
    TS=TaskSet()
    TS.generateTasksFromFile(tasknom,u,"./ExecutionTimes.csv",priorities='RM',Cmin=Cmin,Cmax=Cmax,bcetratio=bcetratio,normalizewcets=True,Regulator=1,prmincmaxratio=prmincmaxratio,prmaxcmaxratio=prmaxcmaxratio,normalizeby=100)
    Sh=Schedulability(TS)
    if(Sh.checkSchedulabilityAminEDF() and Sh.checkSchedulabilityAminRM()):
        print("sample ",s)
        Ev=EventGenerator(TS.tasks,cnum=corenom)
        Ev.generateAllRandomJobsbyNumber(number=numjobs,probabilities=1,AETdist='random',minaet=minaet,maxaet=maxaet)
        TS.printToFile(folder_name+"/tasks.csv")
        Ev.printToFile(folder_name+"/jobs.csv")
        
        #RUN IT
        RunOnGem5(filename='gem5/my_benchmarks/Scheduler_release_efficient/Scheduler',arguments='0 '+folder_name+"/ "+folder_name+"/tasks.csv "+folder_name+"/jobs.csv")

        Amin = Analysis(TS=TS,jobs=Ev.jobs)

        readyjobsnum,imminenttasksnum,overheads=Amin.getSchedulingOverheads(folder_name+"/overhead")

        overheads_data=overheads_data+overheads
        imminenttasksnum_data=imminenttasksnum_data+imminenttasksnum
        readyjobsnum_data=readyjobsnum + readyjobsnum_data

        s+=1

data=[overheads_data,imminenttasksnum_data,readyjobsnum_data]
print(len(overheads_data))
print(len(imminenttasksnum_data))
print(len(readyjobsnum_data))
titles2=['Overhead','Imminent tasks','Ready jobs']
plot2=PlotAxes(data,titles2)
plot2.printToFile(folder_name+"/alloverheads")
# plot2.scatterplotXY('Ready jobs','Overhead')
# plot2.scatterplotXY('Imminent tasks','Overhead')
plot2.countplot('Imminent tasks')
plot2.stripplot('Ready jobs','Overhead',samplenom=10000)
plot2.stripplot('Imminent tasks','Overhead',samplenom=10000)
plot2.heatmap('Imminent tasks','Overhead',samplenom=1000)
plot2.scatterplot3D('Ready jobs',"Imminent tasks",'Overhead',samplenom=1000)
plot2.surfaceplot3D('Ready jobs',"Imminent tasks",'Overhead',samplenom=10000)
plot2.heatmapplotMean('Ready jobs','Imminent tasks','Overhead')
plot2.surfaceplotMean3D('Ready jobs','Imminent tasks','Overhead')
plot2.barplotMean3D('Ready jobs',"Imminent tasks",'Overhead')

plot2.show()

plot3=PlotColumns(data,titles2)
plot3.getCounts()
from importlib.metadata import distribution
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
from datetime import datetime

# UVs=[0.1,0.2,0.3,0.4,0.5,0.6,0.7,0.8,0.9]
# UVs=[0.95]
UVs=[0.9]
AETdist='random' #or 'Normal'

timeout=10
corenom=3
samplenom=500
tasknom=100
numjobs=100000
release_probability=1
Cmin=100
Cmax=100000
Prmin=1000
Prmax=10000000
Preemption=True
MinChunk=100
MaxChunk=120
UtilMinGranularity=10
UtilMaxGranularity=10

minaet=[0.2,0.2,0.2]
maxaet=[1,1,1]
# AET_mius=[0.3,0.3,0.3] # 0 is minaet*wcet 1 is maxaet*wcet
# AET_Sigmas=[0.5,0.5,0.5] #0 is narrow 1 is wide
AET_mius=None
AET_Sigmas=None


bcetratio=0


SchedulerFolder="Scheduler_RPISetting"
now = datetime.now()
folder_name = now.strftime("R%d%m%Y-%H%M%S")
try:
    os.mkdir(SchedulerFolder+"/"+folder_name)
except:
    print("could not make the folder")
    pass


notes = '''
Benchmark
ExperimentFolder={folder_name}
Scheduler = {SchedulerFolder}
number of samples = {samplenom}
number of tasks = {tasknom}
release problability = {release_probability}
least num of jobs = {numjobs}
timeout = {timeout}
Cmin = {Cmin}
Cmax = {Cmax}
Prmin = {Prmin}
Prmax = {Prmax}
Preemption = {Preemption}
MinChunk = {MinChunk}
MaxChunk = {MaxChunk}
UtilMinGranularity = {UtilMinGranularity}
UtilMaxGranularity = {UtilMaxGranularity}
best to worst ratio={bcetratio}
number of cores = {corenom}
'''.format(folder_name=folder_name,SchedulerFolder=SchedulerFolder,corenom=corenom,samplenom=samplenom,tasknom=tasknom,release_probability=release_probability,numjobs=numjobs,timeout = timeout,Cmin = Cmin, Cmax = Cmax,Prmin=Prmin, Prmax=Prmax, Preemption=Preemption,MinChunk=MinChunk, MaxChunk=MaxChunk ,UtilMinGranularity = UtilMinGranularity, UtilMaxGranularity = UtilMaxGranularity, bcetratio=bcetratio)

for i in range(corenom):
    notes+="AET core "+str(i)+": min =" + str(minaet[i])+ ", max ="+ str(maxaet[i])+"\n"
if(AETdist=='normal'):
    for i in range(corenom):
        notes+="noraml core "+str(i)+": miu =" + str(AET_mius[i])+ ", sigma ="+ str(AET_Sigmas[i])+"\n"
writeNote(SchedulerFolder+"/"+folder_name+"/Specs.txt",notes)


# Creating dataset
u=UVs[0]
s=0
try:
    os.mkdir(SchedulerFolder+"/"+folder_name+"/U"+str(u))
except:
    print("could not make the folder")
    pass
while (s<samplenom):
    try:
        os.mkdir(SchedulerFolder+"/"+folder_name+"/U"+str(u)+"/"+"S"+str(s))
        subfolder="/U"+str(u)+"/"+"S"+str(s)
    except:
        print("could not make the folder")
        pass
    TS=TaskSet()
    TS.generateTasksFromFile(tasknom,u,"./ExecutionTimes",priorities='RM',Cmin=Cmin,Cmax=Cmax,Prmin=Prmin,Prmax=Prmax,Preemption=Preemption,MinChunk=MinChunk,MaxChunk=MaxChunk,bcetratio=bcetratio,adjustperiods=True,regulator=1,UtilMinGranularity = UtilMinGranularity, UtilMaxGranularity = UtilMaxGranularity)
    TS.getAllAPIs()
    TS.getAllAPIsEDF()
    Sh=Schedulability(TS)
    if(Sh.checkSchedulabilityAminEDF() and Sh.checkSchedulabilityAminRM()):
        print("sample ",s)
        Ev=EventGenerator(TS.tasks,cnum=corenom)
        # release_period=max(task.period for task in TS.tasks)*minnumjobs
        # Ev.generateAllRandomJobs(0,release_period,[release_probability]*tasknom,mius=AET_mius,sigmas=AET_Sigmas)#with bcet
        # Ev.generateAllRandomJobsbyNumber(number=numjobs,probabilities=1,AETdist='normal',mius=AET_mius,sigmas=AET_Sigmas,minaet=minaet,maxaet=maxaet)
        Ev.generateAllRandomJobsbyNumber(number=numjobs,probabilities=1,AETdist='random',minaet=minaet,maxaet=maxaet)
        TS.printToFile(SchedulerFolder+"/"+folder_name+subfolder+"/tasks")
        Ev.printToFile(SchedulerFolder+"/"+folder_name+subfolder+"/jobs")
        
        #RUN IT
        command_run = subprocess.call(['./Scheduler', '0', folder_name+subfolder+"/",folder_name+subfolder+"/tasks.csv",folder_name+subfolder+"/jobs.csv",str(timeout)],cwd='./'+SchedulerFolder)
        #res = subprocess.Popen(['xls','-al','/home'],stdout=subprocess.PIPE);
        if command_run != 0:
            print ("There was a problem!")
            exit()
        s+=1
from asyncio import tasks
import subprocess
from tracemalloc import start
from Analysis import Analysis
import csv
import matplotlib.pyplot as plt
from matplotlib.patches import Rectangle
import numpy as np
import seaborn as sns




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
UVs=[0.9]
corenom=3
samplenom=10000
tasknom=10
numjobs=100000
release_probability=1
prmincmaxratio=2
prmaxcmaxratio=200
AET_mius=[0,0.4,1] # 0 is bcet 1 is wcet
AET_Sigmas=[0,0.3,0] #0 is narrow 1 is wide

Tmin=100
Tmax=1000
Tstep=100
bcetratio=0.2


SchedulerFolder="Scheduler_release"
now = datetime.now()
folder_name = now.strftime("R%d%m%Y-%H%M%S")
try:
    os.mkdir(SchedulerFolder+"/"+folder_name)
except:
    print("could not make the folder")
    pass




notes = '''
Scheduler = {SchedulerFolder}
number of samples = {samplenom}
number of tasks = {tasknom}
release problability = {release_probability}
least num of jobs = {numjobs}
Tmin = {Tmin}
Tmax = {Tmax}
prmincmaxratio = {prmincmaxratio}
prmaxcmaxratio = {prmaxcmaxratio}
best to worst ratio={bcetratio}
number of cores = {corenom}
'''.format(SchedulerFolder=SchedulerFolder,corenom=corenom,samplenom=samplenom,tasknom=tasknom,release_probability=release_probability,numjobs=numjobs,Tmin = Tmin, Tmax = Tmax,prmincmaxratio=prmincmaxratio, prmaxcmaxratio=prmaxcmaxratio, bcetratio=bcetratio )

writeNote(SchedulerFolder+"/"+folder_name+"/Specs.txt",notes)


# Creating dataset

data=[]
counts=[]
titles=['amin','aminattack']
filenames=['AminTimeline','AminAttackTimeline','AminEDFTimeline','AminAttackEDFTimeline']
resultsnames=['AminResponseTimes','AminAttackResponseTimes','AminEDFResponseTimes','AminAttackEDFResponseTimes']

DM=False
for u in UVs:
    resdata=[[] for x in range(len(filenames))]
    s=0
    try:
        os.mkdir(SchedulerFolder+"/"+folder_name+"/U"+str(u))
    except:
        # print("could not make the folder")
        pass
    while (s<samplenom and DM==False):
        try:
            os.mkdir(SchedulerFolder+"/"+folder_name+"/U"+str(u)+"/"+"S"+str(s))
            subfolder="/U"+str(u)+"/"+"S"+str(s)
        except:
            # print("could not make the folder")
            pass
        TS=TaskSet()
        TS.generateTasks(tasknom,u,priorities='RM',Tmin=Tmin,Tmax=Tmax,Tstep=Tstep)
        if(TS.tasks==[]):
            continue
        Sh=Schedulability(TS)
        if(Sh.checkSchedulabilityAminEDF() and Sh.checkSchedulabilityAminRM()):
            print("sample ",s)
            print("U=",TS.U)
            Ev=EventGenerator(TS.tasks,cnum=corenom)
            # release_period=max(task.period for task in TS.tasks)*minnumjobs
            # Ev.generateAllRandomJobs(0,release_period,[release_probability]*tasknom,mius=AET_mius,sigmas=AET_Sigmas)#with bcet
            Ev.generateAllRandomJobsbyNumber(number=numjobs,probabilities=1,mius=AET_mius,sigmas=AET_Sigmas)
            TS.printToFile(SchedulerFolder+"/"+folder_name+subfolder+"/tasks.csv")
            Ev.printToFile(SchedulerFolder+"/"+folder_name+subfolder+"/jobs.csv")
            
            #RUN IT
            command_run = subprocess.call(['./Scheduler', '0', folder_name+"/",folder_name+subfolder+"/tasks.csv",folder_name+subfolder+"/jobs.csv"],cwd='./'+SchedulerFolder)
            #res = subprocess.Popen(['xls','-al','/home'],stdout=subprocess.PIPE);
            if command_run != 0:
                print ("There was a problem!")
                # continue
            analysis=[]

            for i in range(len(filenames)):
                analysis.append(Analysis(TS=TS,jobs=Ev.jobs))
                analysis[i].get_responsetime_timeline(SchedulerFolder+"/"+folder_name+"/"+filenames[i])

            s+=1
        
            #finding the deadline miss

            start_t=0
            end_t=0

            flag = 0
            line_x=[]
            line_x_title=[]
            for m in range(len(filenames)):#detect deadline misses in Amin and AminAttack
                for k in range(corenom):
                    for i in range(tasknom):
                        for j in range(len(analysis[m].response_times[k][i])):
                            if(analysis[m].response_times[k][i][j]>analysis[m].TS.tasks[i].deadline):
                                DM=True
                                print('tid: '+str(i)+', jid: '+str(j))
                                print(analysis[m].response_times[k][i][j])
                                for ts in analysis[m].timelines[k]:
                                    if(int(ts[0])==analysis[m].jobs[i][j].releasetime and ts[4]=='t'):
                                        t_last=int(ts[5])
                                        print("t_last is ",t_last)
                                start_t=t_last
                                end_t = analysis[m].jobs[i][j].releasetime+analysis[m].response_times[k][i][j]
                                line_x_title.append("start_t")
                                line_x.append(start_t)
                                line_x.append(analysis[m].jobs[i][j].deadline)
                                print('deadline: ', analysis[m].jobs[i][j].deadline)
                                line_x_title.append("D")
                                line_x.append(analysis[m].jobs[i][j].releasetime+analysis[m].response_times[k][i][j])
                                print('responsetime: ', analysis[m].jobs[i][j].releasetime+analysis[m].response_times[k][i][j])
                                line_x_title.append("R")
                                print(analysis[m].jobs[i][j])
                                print("start_t: ", start_t, "---","end_t: ",end_t)
                                flag = 1
                                break

                    if(flag==1):
                        break
                if(flag==1):
                    break

            if(end_t>0):
                analysis[m].sketch(SchedulerFolder+"/"+folder_name+"/"+filenames[m],start_t,end_t,lines_x=line_x,lines_x_titles=line_x_title)
                plt.show()
from datetime import datetime
from EventGenerator import EventGenerator
from Schedulability import Schedulability
import subprocess
from TaskSet import *
from excel import *

# UVs=[0.1,0.2,0.3,0.4,0.5,0.6,0.7,0.8,0.9]
AETdist='random' #or 'Normal'

corenom=3
samplenom=100
tasknom=100
numjobs=100000
release_probability=1
prmincmaxratio=2
prmaxcmaxratio=2000
minaet=[0.2,0.2,0.2]
maxaet=[1,1,1]
# AET_mius=[0.3,0.3,0.3] # 0 is minaet*wcet 1 is maxaet*wcet
# AET_Sigmas=[0.5,0.5,0.5] #0 is narrow 1 is wide
AET_mius=None
AET_Sigmas=None

Cmin=1000
Cmax=1000000
bcetratio=0


SchedulerFolder="Scheduler_release_efficient"
now = datetime.now()
folder_name = now.strftime("R%d%m%Y-%H%M%S")
try:
    os.mkdir(SchedulerFolder+"/"+folder_name)
except:
    print("could not make the folder")
    pass


# command_run = subprocess.call('./overhead',cwd='./Communication_overhead')
# print("communication finished")
notes = '''
Sorted = ReleaseTime/Period
Type = Synthetic WCET
ExperimentFolder={folder_name}
Scheduler = {SchedulerFolder}
number of samples = {samplenom}
number of tasks = {tasknom}
release problability = {release_probability}
least num of jobs = {numjobs}
Cmin = {Cmin}
Cmax = {Cmax}
prmincmaxratio = {prmincmaxratio}
prmaxcmaxratio = {prmaxcmaxratio}
best to worst ratio={bcetratio}
number of cores = {corenom}
'''.format(folder_name=folder_name,SchedulerFolder=SchedulerFolder,corenom=corenom,samplenom=samplenom,tasknom=tasknom,release_probability=release_probability,numjobs=numjobs,Cmin = Cmin, Cmax = Cmax,prmincmaxratio=prmincmaxratio, prmaxcmaxratio=prmaxcmaxratio, bcetratio=bcetratio)

for i in range(corenom):
    notes+="AET core "+str(i)+": min =" + str(minaet[i])+ ", max ="+ str(maxaet[i])+"\n"
if(AETdist=='normal'):
    for i in range(corenom):
        notes+="noraml core "+str(i)+": miu =" + str(AET_mius[i])+ ", sigma ="+ str(AET_Sigmas[i])+"\n"
writeNote(SchedulerFolder+"/"+folder_name+"/Specs.txt",notes)


# Creating dataset
u=0.9
s=0
while (s<samplenom):
    try:
        os.mkdir(SchedulerFolder+"/"+folder_name+"/"+"S"+str(s))
        subfolder="/S"+str(s)
    except:
        print("could not make the folder")
        pass
    TS=TaskSet()
    TS.generateSyntheticTasksByWcet(tasknom,u,priorities='RM',Cmin=Cmin,Cmax=Cmax,bcetratio=bcetratio,adjustperiods=True,Regulator=1,prmincmaxratio=prmincmaxratio,prmaxcmaxratio=prmaxcmaxratio)
    Sh=Schedulability(TS)
    if(Sh.checkSchedulabilityAminEDF() and Sh.checkSchedulabilityAminRM()):
        print("sample ",s)
        Ev=EventGenerator(TS.tasks,cnum=corenom)
        # release_period=max(task.period for task in TS.tasks)*minnumjobs
        # Ev.generateAllRandomJobs(0,release_period,[release_probability]*tasknom,mius=AET_mius,sigmas=AET_Sigmas)#with bcet
        # Ev.generateAllRandomJobsbyNumber(number=numjobs,probabilities=1,AETdist='normal',mius=AET_mius,sigmas=AET_Sigmas,minaet=minaet,maxaet=maxaet)
        Ev.generateAllRandomJobsbyNumber(number=numjobs,probabilities=1,AETdist='random',minaet=minaet,maxaet=maxaet)
        TS.printToFile(SchedulerFolder+"/"+folder_name+subfolder+"/tasks.csv")
        Ev.printToFile(SchedulerFolder+"/"+folder_name+subfolder+"/jobs.csv")
        
        #RUN IT
        command_run = subprocess.call(['./Scheduler', '0', folder_name+subfolder+"/",folder_name+subfolder+"/tasks.csv",folder_name+subfolder+"/jobs.csv"],cwd='./'+SchedulerFolder)
        #res = subprocess.Popen(['xls','-al','/home'],stdout=subprocess.PIPE);
        if command_run != 0:
            print ("There was a problem!")
            # continue

        s+=1
from EventGenerator import EventGenerator
from Schedulability import Schedulability
from TaskSet import *

corenom=3
tasknom=100
NRT=np.arange(0.0,2.01,0.01)
minnumjobs=10
release_probability=1
prmincmaxratio=2
prmaxcmaxratio=10
Cmin=100
Cmax=1000000
bcetratio=0.2

u=0.9

AET_mius=[0,1,1] # 0 is bcet 1 is wcet
AET_Sigmas=[0,0,0] #0 is narrow 1 is wide
while(1):
    TS=TaskSet()
    TS.generateTasksFromFile(tasknom,u,"./ExecutionTimes.csv",priorities='RM',Cmin=Cmin,Cmax=Cmax,bcetratio=bcetratio,normalizewcets=True,Regulator=10,prmincmaxratio=prmincmaxratio,prmaxcmaxratio=prmaxcmaxratio)
    if(len(TS.tasks)==0):
        continue
    Sh=Schedulability(TS)
    if(Sh.checkSchedulabilityAminRM()):
        Ev=EventGenerator(TS.tasks,cnum=corenom)
        # tasks=TS.tasks
        # Ev.jobs.append(Ev.makeJob(tasks[0],9))
        # Ev.jobs.append(Ev.makeJob(tasks[1],8))
        # Ev.jobs.append(Ev.makeJob(tasks[2],7))
        # Ev.jobs.append(Ev.makeJob(tasks[3],6))
        # Ev.jobs.append(Ev.makeJob(tasks[4],5))
        # Ev.jobs.append(Ev.makeJob(tasks[5],4))
        # Ev.jobs.append(Ev.makeJob(tasks[6],3))
        # Ev.jobs.append(Ev.makeJob(tasks[7],2))
        # Ev.jobs.append(Ev.makeJob(tasks[8],1))
        # Ev.jobs.append(Ev.makeJob(tasks[9],0))
        # Ev.jobs.append(Ev.makeJob(tasks[0],1010))

        release_period=max(task.period for task in TS.tasks)*minnumjobs
        Ev.generateAllRandomJobs(0,release_period,[release_probability]*tasknom,mius=AET_mius,sigmas=AET_Sigmas)#with bcet
        # print(TS)
        # print(Ev)
        TS.printToFile("Scheduler_attack/tasks.csv")
        Ev.printToFile("Scheduler_attack/jobs.csv")
        print("Jobs are created")
        break;
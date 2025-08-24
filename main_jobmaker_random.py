from EventGenerator import EventGenerator
from Schedulability import Schedulability
from TaskSet import *

minnumjobs=100
release_probability=1
tasknom=10
corenom=3
AET_mius=[0,0,1] # 0 is bcet 1 is wcet
AET_Sigmas=[0,0,0] #0 is narrow 1 is wide
while(1):
    TS=TaskSet()
    TS.generateTasks(n=tasknom,Ubound=0.9,priorities='RM',Tmin=10,Tmax=1000)
    Sh=Schedulability(TS)
    if(Sh.checkSchedulabilityAminRM() and Sh.checkSchedulabilityAminEDF()):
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
        print(TS)
        print(Ev)
        TS.printToFile("Scheduler_release/tasks.csv")
        Ev.printToFile("Scheduler_release/jobs.csv")
        print("Jobs are created")
        break;
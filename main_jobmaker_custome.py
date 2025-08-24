from EventGenerator import EventGenerator
from Schedulability import Schedulability
from TaskSet import *


# TS.generateTasks(n=3,Ubound=0.7,priorities='RM',Tmin=10,Tmax=100)
tasks=[]
# tasks.append(Task(0,20,7,0,1))
# tasks.append(Task(1,60,12,1,1))
# tasks.append(Task(2,70,8,2,1))
tasks.append(Task(0,60,20,[[10,10],[10,10],[10,10]],0,2))
tasks.append(Task(1,120,30,[[5,10,15],[5,10,15],[5,10,15]],1,2))
tasks.append(Task(2,120,20,[[5,5,5,5],[5,5,5,5],[5,5,5,5]],2,2))
tasks.append(Task(3,240,10,[[5,5],[5,5],[5,5]],3,2))
tasks.append(Task(4,240,10,[[3,3,4],[3,3,4],[3,3,4]],4,2))
TS=TaskSet(tasks)
Sh=Schedulability(TS)
if(Sh.checkSchedulabilityAminRM() and Sh.checkSchedulabilityAminEDF()):
    Ev=EventGenerator(TS.tasks,cnum=3)
    jobs=[[] for i in range(len(TS.tasks))]
    minaet=[0.8,0.8,0.8]
    maxaet=[1,1,1]
    jobs[0].append(Ev.makeJob(tasks[0],5,minaet=minaet,maxaet=maxaet))
    jobs[1].append(Ev.makeJob(tasks[1],0,minaet=minaet,maxaet=maxaet))
    jobs[2].append(Ev.makeJob(tasks[2],50,minaet=minaet,maxaet=maxaet))
    jobs[3].append(Ev.makeJob(tasks[3],0,minaet=minaet,maxaet=maxaet))
    jobs[4].append(Ev.makeJob(tasks[4],0,minaet=minaet,maxaet=maxaet))
    jobs[0].append(Ev.makeJob(tasks[0],80,minaet=minaet,maxaet=maxaet))
    Ev.jobs=jobs

    # Ev.jobs.append(Ev.makeJob(tasks[3],6,mius=[0,0.4,1],sigmas=[0,0.4,0]))
    # Ev.jobs.append(Ev.makeJob(tasks[4],5,mius=[0,0.4,1],sigmas=[0,0.4,0]))
    # Ev.jobs.append(Ev.makeJob(tasks[5],4,mius=[0,0.4,1],sigmas=[0,0.4,0]))
    # Ev.jobs.append(Ev.makeJob(tasks[6],3,mius=[0,0.4,1],sigmas=[0,0.4,0]))
    # Ev.jobs.append(Ev.makeJob(tasks[7],2,mius=[0,0.4,1],sigmas=[0,0.4,0]))
    # Ev.jobs.append(Ev.makeJob(tasks[8],1,mius=[0,0.4,1],sigmas=[0,0.4,0]))
    # Ev.jobs.append(Ev.makeJob(tasks[9],0,mius=[0,0.4,1],sigmas=[0,0.4,0]))
    # Ev.jobs.append(Ev.makeJob(tasks[0],1010,mius=[0,0.4,1],sigmas=[0,0.4,0]))

    # Ev.generateAllRandomJobs(0,10,[1]*100,mius=[0,0.4,1],sigmas=[0,0.4,0])#with bcet
    print(TS)
    print(Ev)
    TS.printToFile("Scheduler_idle_communicate/tasks")
    Ev.printToFile("Scheduler_idle_communicate/jobs")
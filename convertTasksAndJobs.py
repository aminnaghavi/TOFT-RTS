from Task import *
from Job import *
from TaskSet import *
from NPTask import *
from NPJob import *
from NPTaskSet import *
from NPAnalysis import *
from EventGenerator import *

def convertTask(nptask: NPTask) -> Task:
    return Task(nptask.id,nptask.period,nptask.wcet,[[nptask.wcet]]*cnum,nptask.priority,nptask.bcet,nptask.deadline)
def convertJob(npjob: NPJob) -> Job:
    chunks=[[aet] for aet in npjob.AETs]
    return Job(convertTask(npjob.task),
               npjob.releasetime,
               chunks,
               npjob.jobID,
               npjob.priority)

at=Analysis()
Foldername="Scheduler_idle_communicate"
nptaskfile="nptasks"
npjobfile="npjobs"
taskfile="tasks"
jobfile="jobs"
cnum=3
nptaskset = at.get_tasks(Foldername+"/"+nptaskfile)
npjobs = at.get_jobs(Foldername+"/"+npjobfile)
taskset=TaskSet(cnum=cnum)

for nptask in nptaskset.tasks:
    taskset.tasks.append(convertTask(nptask))

taskset.apis=nptaskset.apis
taskset.apisEDF=nptaskset.apisEDF
eventset=EventGenerator(taskset.tasks)
eventset.cnum=cnum

for nptask in nptaskset.tasks:
    for npjob in npjobs[nptask.id]:
        eventset.jobs[nptask.id].append(convertJob(npjob))

taskset.printToFile(Foldername+"/"+taskfile)
eventset.printToFile(Foldername+"/"+jobfile)

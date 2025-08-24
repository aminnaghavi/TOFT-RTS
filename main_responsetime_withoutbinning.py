from random import sample
from EventGenerator import EventGenerator
from Schedulability import Schedulability
import subprocess
from Analysis import Analysis
from TaskSet import *
import mysconfig
from excel import *


# UVs=[0.1, 0.2, 0.3, 0.4, 0.5 , 0.6 , 0.7 ,0.8]
UVs=[0.7,0.8,0.9]
corenom=3
tasknom=100
release_period=1000
release_probability=1
AET_mius=[0,0.4,0.9] # 0 is bcet 1 is wcet
AET_Sigmas=[0,0.2,0.1] #0 is narrow 1 is wide
values=[]
for ui in range(len(UVs)):
    u=UVs[ui]
    print("utilization: "+str(u))
    s=0
    data=[]
    # while (s<samplenom):
    print("sample nom: "+str(s))
    TS=TaskSet()
    TS.generateTasks(tasknom,u,priorities='RM',Tmin=10,Tmax=100)
    Sh=Schedulability(TS)
    if(Sh.checkSchedulabilityAminEDF() and Sh.checkSchedulabilityAminRM()):
        
        Ev=EventGenerator(TS.tasks,cnum=corenom)
        Ev.generateAllRandomJobs(0,release_period,[release_probability]*tasknom,mius=AET_mius,sigmas=AET_Sigmas)#with bcet
        TS.printToFile("Scheduler/tasks.csv")
        Ev.printToFile("Scheduler/jobs.csv")
        
        #RUN IT
        process = subprocess.Popen('.\\Scheduler\\Scheduler',cwd='.\\Scheduler')
        process.wait()
        Amin = Analysis(TS=TS,jobs=Ev.jobs)
        Rodriguez = Analysis(TS=TS,jobs=Ev.jobs)
        Wcet = Analysis(TS=TS,jobs=Ev.jobs)
        AminEDF= Analysis(TS=TS,jobs=Ev.jobs)
        RodriguezEDF= Analysis(TS=TS,jobs=Ev.jobs)
        WcetEDF= Analysis(TS=TS,jobs=Ev.jobs)

        Amin.get_responsetime(".\\Scheduler\\timelineAmin")
        Rodriguez.get_responsetime(".\\Scheduler\\timelineRodriguez")
        Wcet.get_responsetime(".\\Scheduler\\timelineWorstCase")

        AminEDF.get_responsetime(".\\Scheduler\\timelineAminEDF")
        RodriguezEDF.get_responsetime(".\\Scheduler\\timelineRodriguezEDF")
        WcetEDF.get_responsetime(".\\Scheduler\\timelineWorstCaseEDF")
        
        for i in range(tasknom):
            for j in range(len(Ev.jobs[i])):
                for c in range(corenom):
                    values.append([u,i,j,Ev.jobs[i][j].releasetime,Ev.jobs[i][j].deadline,c,Amin.response_times[c][i][j],Rodriguez.response_times[c][i][j],Wcet.response_times[c][i][j],AminEDF.response_times[c][i][j],RodriguezEDF.response_times[c][i][j],WcetEDF.response_times[c][i][j]])

        # Amin.normalizeByWCRT(Wcet.response_times)
        # Rodriguez.normalizeByWCRT(Wcet.response_times)

        # AminEDF.normalizeByWCRT(WcetEDF.response_times)
        # RodriguezEDF.normalizeByWCRT(WcetEDF.response_times)
        
        # Amin.normalizeByDeadline()
        # Rodriguez.normalizeByDeadline()
        # Wcet.normalizeByDeadline()
        # AminEDF.normalizeByDeadline()
        # RodriguezEDF.normalizeByDeadline()
        # WcetEDF.normalizeByDeadline()



        # print("Amin")
        # print(Amin.response_times[2])
        # print("Rodriguez")
        # print(Rodriguez.response_times[2])
        # print("Wcet")
        # print(Wcet.response_times[2])
        # print("AminEDF")
        # print(AminEDF.response_times[2])
        # print("RodriguezEDF")
        # print(RodriguezEDF.response_times[2])
        # print("WcetEDF")
        # print(WcetEDF.response_times[2])


titles=['Ubound','task','job','release','rdeadline','core', 'Critix response', 'Roriguez response','Simple response', 'CritixEDF response', 'RoriguezEDF response','SimpleEDF response']
writeExelbyRow("RawData.xlsx",titles,values)
            

            
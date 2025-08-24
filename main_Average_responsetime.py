from random import sample

from numpy import Infinity
from EventGenerator import EventGenerator
from Schedulability import Schedulability
import subprocess
from Analysis import Analysis
from TaskSet import *
import mysconfig
from excel import *
import sys

# UVs=[0.1, 0.2 , 0.3 , 0.4 ,0.5 ,0.6 ,0.7 , 0.8, 0.9]
UVs=[0.7 , 0.8, 0.9]
corenom=3
samplenom=3
tasknom=100
NRT=[x*0.1 for x in range(21)]
release_period=10000
release_probability=1
AET_mius=[0,0.2,1] # 0 is bcet 1 is wcet
AET_Sigmas=[0,0.3,0] #0 is narrow 1 is wide
count=[[[0 for x in range(tasknom)] for y in range(len(UVs))] for z in range(8)]
for ui in range(len(UVs)):
    u=UVs[ui]
    print("utilization: "+str(u))
    s=0
    while (s<samplenom):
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
            command_run = subprocess.call('.\\Scheduler\\Scheduler',cwd='.\\Scheduler')
            #res = subprocess.Popen(['xls','-al','/home'],stdout=subprocess.PIPE);
            if command_run != 0:
                print ("There was a problem!")
                continue



            
            
            Amin = Analysis(TS=TS,jobs=Ev.jobs)
            Rodriguez = Analysis(TS=TS,jobs=Ev.jobs)
            Wang = Analysis(TS=TS,jobs=Ev.jobs)
            Wcet = Analysis(TS=TS,jobs=Ev.jobs)
            
            AminEDF= Analysis(TS=TS,jobs=Ev.jobs)
            RodriguezEDF= Analysis(TS=TS,jobs=Ev.jobs)
            WangEDF= Analysis(TS=TS,jobs=Ev.jobs)
            WcetEDF= Analysis(TS=TS,jobs=Ev.jobs)

            Amin.get_responsetime("Scheduler/timelineAmin")
            Rodriguez.get_responsetime("Scheduler/timelineRodriguez")
            Wang.get_responsetime("Scheduler/timelineWang")
            Wcet.get_responsetime("Scheduler/timelineWorstCase")

            AminEDF.get_responsetime("Scheduler/timelineAminEDF")
            RodriguezEDF.get_responsetime("Scheduler/timelineRodriguezEDF")
            WangEDF.get_responsetime("Scheduler/timelineWangEDF")
            WcetEDF.get_responsetime("Scheduler/timelineWorstCaseEDF")
            
            # Amin.normalizeByWCRT(Wcet.response_times)
            # Rodriguez.normalizeByWCRT(Wcet.response_times)

            # AminEDF.normalizeByWCRT(WcetEDF.response_times)
            # RodriguezEDF.normalizeByWCRT(WcetEDF.response_times)
            
            Amin.normalizeByDeadline()
            Rodriguez.normalizeByDeadline()
            Wang.normalizeByDeadline()
            Wcet.normalizeByDeadline()

            AminEDF.normalizeByDeadline()
            RodriguezEDF.normalizeByDeadline()
            WangEDF.normalizeByDeadline()
            WcetEDF.normalizeByDeadline()


            Amin.get_averageresponsetime()
            Rodriguez.get_averageresponsetime()
            Wang.get_averageresponsetime()
            Wcet.get_averageresponsetime()
            
            AminEDF.get_averageresponsetime()
            RodriguezEDF.get_averageresponsetime()
            WangEDF.get_averageresponsetime()
            WcetEDF.get_averageresponsetime()

            for ti in range(tasknom):
                
                count[0][ui][ti]+=sum(Amin.averageresponse_times[ti])/(samplenom*len(Amin.averageresponse_times[ti]))
                count[1][ui][ti]+=sum(Rodriguez.averageresponse_times[ti])/(samplenom*len(Rodriguez.averageresponse_times[ti]))
                count[2][ui][ti]+=sum(Wang.averageresponse_times[ti])/(samplenom*len(Wang.averageresponse_times[ti]))
                count[3][ui][ti]+=sum(Wcet.averageresponse_times[ti])/(samplenom*len(Wcet.averageresponse_times[ti]))

                count[4][ui][ti]+=sum(AminEDF.averageresponse_times[ti])/(samplenom*len(AminEDF.averageresponse_times[ti]))
                count[5][ui][ti]+=sum(RodriguezEDF.averageresponse_times[ti])/(samplenom*len(RodriguezEDF.averageresponse_times[ti]))
                count[6][ui][ti]+=sum(WangEDF.averageresponse_times[ti])/(samplenom*len(WangEDF.averageresponse_times[ti]))
                count[7][ui][ti]+=sum(WcetEDF.averageresponse_times[ti])/(samplenom*len(WcetEDF.averageresponse_times[ti]))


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

            s+=1
    writeExel2DVertical("ResponseplotAverageRes"+str(u)+".xlsx",range(tasknom),UVs,['Critix','Rodriguez','Wang','Simple','CritixEDF','RodriguezEDF','WangEDF','SimpleEDF'],count)
    # print(count)

# titles=['Ubound','Rmin', 'Critix jobs nom', 'Roriguez jobs nom','Simple jobs nom', 'CritixEDF jobs nom', 'RoriguezEDF jobs nom','SimpleEDF jobs nom']
# values=[]
# for ui in range(len(UVs)):
#     for ri in range(len(NRT)):
#         values.append([UVs[ui],NRT[ri],count[0][ui][ri],count[1][ui][ri],count[2][ui][ri],count[3][ui][ri],count[4][ui][ri],count[5][ui][ri]])

# writeExelbyRow("Responseplot.xlsx",titles,values)

writeExel2DVertical("ResponseplotAverageRes.xlsx",range(tasknom),UVs,['Critix','Rodriguez','Wang','Simple','CritixEDF','RodriguezEDF','WangEDF','SimpleEDF'],count)
            

            
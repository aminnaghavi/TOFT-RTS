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

UVs=[0.1,0.2,0.3,0.4,0.5,0.6,0.7, 0.8, 0.9]
# UVs=[0.9]
corenom=3
samplenom=100
tasknom=100
NRT=np.arange(0.0,2.01,0.01)
minnumjobs=10
release_probability=1
prmincmaxratio=2

AET_mius=[0,0,0,0,0.4,0.4,0.4,0.4,1] # 0 is bcet 1 is wcet
AET_Sigmas=[0,0,0,0,0.3,0.3,0.3,0.3,0] #0 is narrow 1 is wide

Cmin=100
Cmax=1000000
bcetratio=0.2

notes = '''
BUG FIXED
number of samples = {samplenom}
number of tasks = {tasknom}
release problability = {release_probability}
least num of jobs = {minnumjobs}
Cmin = {Cmin}
Cmax = {Cmax}
prmincmaxratio = {prmincmaxratio}
best to worst ratio={bcetratio}
number of cores = {corenom}
'''.format(corenom=corenom,samplenom=samplenom,tasknom=tasknom,release_probability=release_probability,minnumjobs=minnumjobs,Cmin = Cmin, Cmax = Cmax,prmincmaxratio=prmincmaxratio, bcetratio=bcetratio )

for i in range(corenom):
    notes+="AET core "+str(i)+": miu =" + str(AET_mius[i])+ ", sigma ="+ str(AET_Sigmas[i])+"\n"

print(notes)

count=[[[0 for x in range(len(NRT))] for y in range(len(UVs))] for z in range(8)]

now = datetime.now()
# dd/mm/YY H:M:S
folder_name = now.strftime("R%d%m%Y-%H%M%S")
os.mkdir("Scheduler/"+folder_name)

for ui in range(len(UVs)):
    u=UVs[ui]
    print("utilization: "+str(u))
    s=0
    while (s<samplenom):
        print("sample nom: "+str(s))
        TS=TaskSet()
        TS.generateTasksFromFile(tasknom,u,"./ExecutionTimes.csv",priorities='RM',Cmin=Cmin,Cmax=Cmax,bcetratio=bcetratio,normalizewcets=True,Regulator=10,prmincmaxratio=prmincmaxratio)
        Sh=Schedulability(TS)
        if(Sh.checkSchedulabilityAminEDF() and Sh.checkSchedulabilityAminRM()):

            Ev=EventGenerator(TS.tasks,cnum=corenom)
            release_period=max(task.period for task in TS.tasks)*minnumjobs
            Ev.generateAllRandomJobs(0,release_period,[release_probability]*tasknom,mius=AET_mius,sigmas=AET_Sigmas)#with bcet
            TS.printToFile("Scheduler/"+folder_name+"/tasks.csv")
            Ev.printToFile("Scheduler/"+folder_name+"/jobs.csv")
            
            #RUN IT
            command_run = subprocess.call(['./Scheduler', '0', folder_name+"/"],cwd='./Scheduler')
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

            Amin.get_responsetime("Scheduler/"+folder_name+"/timelineAmin")
            Rodriguez.get_responsetime("Scheduler/"+folder_name+"/timelineRodriguez")
            Wang.get_responsetime("Scheduler/"+folder_name+"/timelineWang")
            Wcet.get_responsetime("Scheduler/"+folder_name+"/timelineWorstCase")

            AminEDF.get_responsetime("Scheduler/"+folder_name+"/timelineAminEDF")
            RodriguezEDF.get_responsetime("Scheduler/"+folder_name+"/timelineRodriguezEDF")
            WangEDF.get_responsetime("Scheduler/"+folder_name+"/timelineWangEDF")
            WcetEDF.get_responsetime("Scheduler/"+folder_name+"/timelineWorstCaseEDF")
            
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


            for ri in range(len(NRT)):
                Rmin=NRT[ri]
                if(ri+1<len(NRT)):
                    Rmax=NRT[ri+1]
                else:
                    Rmax=Infinity

                count[0][ui][ri]+=Amin.countRtBetween(Rmin,Rmax)/(samplenom*Amin.alljobnum)
                count[1][ui][ri]+=Rodriguez.countRtBetween(Rmin,Rmax)/(samplenom*Rodriguez.alljobnum)
                count[2][ui][ri]+=Wang.countRtBetween(Rmin,Rmax)/(samplenom*Wang.alljobnum)
                count[3][ui][ri]+=Wcet.countRtBetween(Rmin,Rmax)/(samplenom*Wcet.alljobnum)

                count[4][ui][ri]+=AminEDF.countRtBetween(Rmin,Rmax)/(samplenom*AminEDF.alljobnum)
                count[5][ui][ri]+=RodriguezEDF.countRtBetween(Rmin,Rmax)/(samplenom*RodriguezEDF.alljobnum)
                count[6][ui][ri]+=WangEDF.countRtBetween(Rmin,Rmax)/(samplenom*WangEDF.alljobnum)
                count[7][ui][ri]+=WcetEDF.countRtBetween(Rmin,Rmax)/(samplenom*WcetEDF.alljobnum)

                if(Rmin>=1 and (count[0][ui][ri]>0)):
                    for i in range(tasknom):
                        for j in range(len(AminEDF.worstresponse_times[i])):
                            if(Amin.worstresponse_times[i][j]>1):
                                print("ERRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRROR")
                                print('tid: '+str(i)+', jid: '+str(j))
                                print(Amin.worstresponse_times[i][j])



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
    
    # datetime object containing current date and time
    now = datetime.now()
    # dd/mm/YY H:M:S
    dt_string = now.strftime("%d-%m-%Y %H-%M-%S")
    print("date and time =", dt_string)	
    writeExel2DVertical("Scheduler/"+folder_name+"/ResponseAllPlotEpoch"+str(u)+" "+dt_string,NRT,UVs,['Critix','Rodriguez','Wang','Simple','CritixEDF','RodriguezEDF','WangEDF','SimpleEDF'],count,notes)
    # print(count)

# titles=['Ubound','Rmin', 'Critix jobs nom', 'Roriguez jobs nom','Simple jobs nom', 'CritixEDF jobs nom', 'RoriguezEDF jobs nom','SimpleEDF jobs nom']
# values=[]
# for ui in range(len(UVs)):
#     for ri in range(len(NRT)):
#         values.append([UVs[ui],NRT[ri],count[0][ui][ri],count[1][ui][ri],count[2][ui][ri],count[3][ui][ri],count[4][ui][ri],count[5][ui][ri]])

# writeExelbyRow("Responseplot.xlsx",titles,values)
dt_string = now.strftime("%d-%m-%Y %H-%M-%S")
print("date and time =", dt_string)	
writeExel2DVertical("Scheduler/"+folder_name+"/ResponseAllPlot"+dt_string,NRT,UVs,['Critix','Rodriguez','Wang','Simple','CritixEDF','RodriguezEDF','WangEDF','SimpleEDF'],count,notes)
            

            
from EventGenerator import EventGenerator
from Schedulability import Schedulability
from TaskSet import *
from drs import *
from excel import *
from datetime import datetime

taskset_nom=1000 #number of task sets
# taskset_nom=5
tasknom=100 #number of tasks per task set
Ubounds=np.arange(0,1.01,0.01) #the utilization bounds for which the acceptance ratio is measured\
# Ubounds=np.arange(0.9,1.01,0.01)
uwritetofile=0.01 #the difference between two utilization that are written in a file
nextuwrite=Ubounds[0]+uwritetofile

if(Ubounds[0]==0):
    SingleCore=[1]+[0]*(len(Ubounds)-1)
    Amin=[1]+[0]*(len(Ubounds)-1)
    AminNP=[1]+[0]*(len(Ubounds)-1)
    Rodriguez=[1]+[0]*(len(Ubounds)-1)
    RodriguezNP=[1]+[0]*(len(Ubounds)-1)
    Wang=[1]+[0]*(len(Ubounds)-1)
    WangNP=[1]+[0]*(len(Ubounds)-1)

    SingleCoreEDF=[1]+[0]*(len(Ubounds)-1)
    AminEDF=[1]+[0]*(len(Ubounds)-1)
    AminNPEDF=[1]+[0]*(len(Ubounds)-1)
    RodriguezEDF=[1]+[0]*(len(Ubounds)-1)
    RodriguezNPEDF=[1]+[0]*(len(Ubounds)-1)
    WangEDF=[1]+[0]*(len(Ubounds)-1)
    WangNPEDF=[1]+[0]*(len(Ubounds)-1)

    ui=1
else:
    SingleCore=[0]*len(Ubounds)
    Amin=[0]*len(Ubounds)
    AminNP=[0]*len(Ubounds)
    Rodriguez=[0]*len(Ubounds)
    RodriguezNP=[0]*len(Ubounds)
    Wang=[0]*len(Ubounds)
    WangNP=[0]*len(Ubounds)

    SingleCoreEDF=[0]*len(Ubounds)
    AminEDF=[0]*len(Ubounds)
    AminNPEDF=[0]*len(Ubounds)
    RodriguezEDF=[0]*len(Ubounds)
    RodriguezNPEDF=[0]*len(Ubounds)
    WangEDF=[0]*len(Ubounds)
    WangNPEDF=[0]*len(Ubounds)

    ui=0

AETdist='random' #or 'Normal'

Cmin=100 #the minimum WCET
Cmax=100000 #the maximum WCET
Prmin=Cmin #The minimum period
Prmax=np.inf #The maximum period
Preemption=True #it set to True to consider preemption\
MinChunk=100 #the WCET of the smallest chunk
MaxChunk=120 #the WCET of the biggest chunk
UtilMinGranularity=10 #The ratio of the minimum task utiliztion to total_utilization/num_of_tasks
UtilMaxGranularity=10 #The ratio of the maximum task utiliztion to total_utilization/num_of_tasks\
bcetratio=0.2 #the ratio of BCET to WCET\

LPIInsertionOverheadfile="LPIagreementoverhead"
t,overheadwcets=WCET.getWCETs(path=LPIInsertionOverheadfile,scalemult=0.001)
insertionoverheadwcet_us=max(overheadwcets)

notes = '''
Benchmark
number of samples = {taskset_nom}
number of tasks = {tasknom}
Cmin = {Cmin}
Cmax = {Cmax}
Prmin = {Prmin}
Prmax = {Prmax}
Preemption = {Preemption}
MinChunk = {MinChunk}
MaxChunk = {MaxChunk}
InsertionOverhead={insertionoverheadwcet_us}
UtilMinGranularity = {UtilMinGranularity}
UtilMaxGranularity = {UtilMaxGranularity}
best to worst ratio={bcetratio}
'''.format(taskset_nom=taskset_nom,tasknom=tasknom,Cmin = Cmin, Cmax = Cmax,Prmin=Prmin, Prmax=Prmax, Preemption=Preemption,MinChunk=MinChunk, MaxChunk=MaxChunk, insertionoverheadwcet_us=insertionoverheadwcet_us, UtilMinGranularity = UtilMinGranularity, UtilMaxGranularity = UtilMaxGranularity, bcetratio=bcetratio)


titles=["Ubounds","SingleCore","Amin","AminNP", "Rodriguez","RodriguezNP", "Wang","WangNP","SingleCoreEDF","AminEDF","AminNPEDF", "RodriguezEDF","RodriguezNPEDF", "WangEDF","WangNPEDF"]


ResultFolder="AcceptanceRatio/"
now = datetime.now()
folder_name = now.strftime("A%d%m%Y-%H%M%S/")
try:
    os.mkdir(ResultFolder)
except:
    pass

try:
    os.mkdir(ResultFolder+folder_name)
except:
    print("could not make the folder")
    pass

for u in Ubounds:
    if(u<=0):
        continue
    for iter in range(0,taskset_nom):
        print("sample: ",iter)
        TS=TaskSet()
        TS.generateTasksFromFile(tasknom,u,"./ExecutionTimes",priorities='RM',Cmin=Cmin,Cmax=Cmax,Prmin=Prmin,Prmax=Prmax,Preemption=Preemption,MinChunk=MinChunk,MaxChunk=MaxChunk,bcetratio=bcetratio,adjustperiods=False,regulator=1,UtilMinGranularity = UtilMinGranularity, UtilMaxGranularity = UtilMaxGranularity)

        # print(TS)
        # print("length ===== ", str(len(TS.tasks)))
        Sch=Schedulability(TS)
        Sch.taskset.getAllAPIs()
        if (Sch.checkSchedulabilityRM()):
            SingleCore[ui]+=1/taskset_nom
        if (Sch.checkSchedulabilityRodriguezRM()):
            Rodriguez[ui]+=1/taskset_nom
        if (Sch.checkSchedulabilityRodriguezNPRM()):
            RodriguezNP[ui]+=1/taskset_nom
        if (Sch.checkSchedulabilityWangRM(chwcetbcetratio=bcetratio)):
            Wang[ui]+=1/taskset_nom
        if (Sch.checkSchedulabilityWangNPRM()):
            WangNP[ui]+=1/taskset_nom
        Sch.taskset.getAllAPIsOverhead(overhead=insertionoverheadwcet_us)
        if (Sch.checkSchedulabilityAminRM()):
            Amin[ui]+=1/taskset_nom
        if (Sch.checkSchedulabilityAminNPRM()):
            AminNP[ui]+=1/taskset_nom

        Sch.taskset.getAllAPIsEDF()
        if (Sch.checkSchedulabilityEDF()):
            SingleCoreEDF[ui]+=1/taskset_nom
        if (Sch.checkSchedulabilityRodriguezEDF()):
            RodriguezEDF[ui]+=1/taskset_nom
        if (Sch.checkSchedulabilityRodriguezNPEDF()):
            RodriguezNPEDF[ui]+=1/taskset_nom
        if (Sch.checkSchedulabilityWangEDF(chwcetbcetratio=bcetratio)):
            WangEDF[ui]+=1/taskset_nom
        if (Sch.checkSchedulabilityWangNPEDF()):
            WangNPEDF[ui]+=1/taskset_nom
        Sch.taskset.getAllAPIsEDFOverhead(overhead=insertionoverheadwcet_us)
        if (Sch.checkSchedulabilityAminEDF()):
            AminEDF[ui]+=1/taskset_nom
        if (Sch.checkSchedulabilityAminNPEDF()):
            AminNPEDF[ui]+=1/taskset_nom
        # print(Sch.checkSchedulabilityRodriguez())
        # print(Sch.checkSchedulabilityWang())


    print("************ Utilization="+str(u)+" ***************")
    print("SingleCore",SingleCore[ui])
    print("Amin",Amin[ui])
    print("AminNP",AminNP[ui])
    print("Rodriguez",Rodriguez[ui])
    print("RodriguezNP",Rodriguez[ui])
    print("Wang",Wang[ui])
    print("WangNP",Wang[ui])

    print("SingleCoreEDF",SingleCoreEDF[ui])
    print("AminEDF",AminEDF[ui])
    print("AminNPEDF",AminNPEDF[ui])
    print("RodriguezEDF",RodriguezEDF[ui])
    print("RodriguezNPEDF",RodriguezEDF[ui])
    print("WangEDF",WangEDF[ui])
    print("WangNPEDF",WangEDF[ui])

    if(u>nextuwrite): #it should be > not >=
        nextuwrite=nextuwrite+uwritetofile
        now = datetime.now()
        writeExelByCol(ResultFolder+folder_name+"AcceptanceRatio"+str(u),titles,[Ubounds,SingleCore,Amin,AminNP,Rodriguez,RodriguezNP,Wang,WangNP,SingleCoreEDF,AminEDF,AminNPEDF,RodriguezEDF,RodriguezNPEDF,WangEDF,WangNPEDF],notes=notes)

    ui+=1

now = datetime.now()
dt_string = now.strftime("%d-%m-%Y %H-%M-%S")
print("date and time =", dt_string)	
writeExelByCol(ResultFolder+folder_name+"AcceptanceRatio",titles,[Ubounds,SingleCore,Amin,AminNP,Rodriguez,RodriguezNP,Wang,WangNP,SingleCoreEDF,AminEDF,AminNPEDF,RodriguezEDF,RodriguezNPEDF,WangEDF,WangNPEDF],notes=notes)



# E=EventGenerator(TS.tasks)
# jobs=E.generateAllRandomJobs(0,1000)
# print(jobs)
# J=E.makeJob(TS.tasks[1],10)
# print(J)
